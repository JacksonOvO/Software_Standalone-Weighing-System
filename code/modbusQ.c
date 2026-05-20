#include "modbusQ.h"
#include "blb.h"
#include "uart.h"
#include "main.h"
#include "common.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "centerWeight.h"

volatile mbsInfoQ_t mbsInfoQt;

void modbus_reqFun03(u8 id,u16 sAddr,u16 sNum);
void modbus_setFun10(u8 id,u16 sAddr,u16 sNum,s32 val);
void modbus_send(struct tmpModbusQ_item_t *info);
void modbus_AddReqList(void);

void check_Alarm(s32 alarmVal){
	
}

void clearMbs_MessageQ(void){
	mbsInfoQt.qfront=0;
	mbsInfoQt.qrear=0;
	mbsInfoQt.qMaxLen=MDOBUSQ_MAX;
}

void setMbs_MessageQ(struct tmpModbusQ_item_t *info){
	if(mbsInfoQt.qfront==((mbsInfoQt.qrear+1)%mbsInfoQt.qMaxLen)){
		mbsInfoQt.qfront=((mbsInfoQt.qfront+1)%mbsInfoQt.qMaxLen);
	}
	//---
	mbsInfoQt.qList[mbsInfoQt.qrear].id=info->id;
	mbsInfoQt.qList[mbsInfoQt.qrear].cmd=info->cmd;
	mbsInfoQt.qList[mbsInfoQt.qrear].regAddr=info->regAddr;
	mbsInfoQt.qList[mbsInfoQt.qrear].regNum=info->regNum;
	mbsInfoQt.qrear=((mbsInfoQt.qrear+1)%mbsInfoQt.qMaxLen);
}

///10ms一次
void getMbs_MessageQ(void){
	if(mSystem.flag.t10ms==0)return;
	mSystem.flag.t10ms=0;
	///
	if((mbsInfoQt.flag.busy==0)&&(mbsInfoQt.flag.mbsStop==0)){
		if(mbsInfoQt.qfront!=mbsInfoQt.qrear){
			///处理数据
			mbsInfoQt.flag.busy=1;
			mbsInfoQt.busyTnum=30;//超时1s
			///
			modbus_send((struct tmpModbusQ_item_t *)&mbsInfoQt.qList[mbsInfoQt.qfront]);
			mbsInfoQt.qfront=((mbsInfoQt.qfront+1)%mbsInfoQt.qMaxLen);
		}
		else{
			///添加指令
			mbsInfoQt.reqTnum++;
			if(mbsInfoQt.reqTnum>=50){
				mbsInfoQt.reqTnum=0;
				calc_SystemWeight();
				modbus_AddReqList();
			}
		}
	}
	else{
		if(mbsInfoQt.busyTnum>0){	//时间到 准备发下一个
			mbsInfoQt.busyTnum--;
		}
		else{
			mbsInfoQt.flag.busy=0;
		}
	}
}

////

void modbus_reqFun03(u8 id,u16 sAddr,u16 sNum){
	u8 *p=0;
	u16 crc=0;
	p=(u8*)mUART.sensor.txBuf;
	*p++=id;
	*p++=0x03;
	*p++=sAddr>>8;
	*p++=sAddr;
	*p++=sNum>>8;
	*p++=sNum;
	crc=do_crc16((u8*)mUART.sensor.txBuf,6);
	*p++=crc;
	*p++=crc>>8;
	UART1_SendNdata(8,(u8*)mUART.sensor.txBuf);
}

void modbus_setFun10(u8 id,u16 sAddr,u16 sNum,s32 val){
	u8 *p=0,xlen=0;
	u16 crc=0;
	p=(u8*)mUART.sensor.txBuf;
	*p++=id;
	*p++=0x10;
	*p++=sAddr>>8;
	*p++=sAddr;
	*p++=sNum>>8;
	*p++=sNum;
	*p++=sNum<<1;
	///
	*p++=val>>24;
	*p++=val>>16;
	*p++=val>>8;
	*p++=val;
	*p++=0x00;
	*p++=0x02;//2位小数
	xlen=7+(sNum<<1);
	crc=do_crc16((u8*)mUART.sensor.txBuf,xlen);
	*p++=crc;
	*p++=crc>>8;
	xlen+=2;
	UART1_SendNdata(xlen,(u8*)mUART.sensor.txBuf);
}

void modbus_setFun10_RTU(u8 id,u16 sAddr,u16 sNum,u8 *rtu){
	u8 *p=0,xlen=0;
	u16 crc=0;
	p=(u8*)mUART.sensor.txBuf;
	*p++=id;
	*p++=0x10;
	*p++=sAddr>>8;
	*p++=sAddr;
	*p++=sNum>>8;
	*p++=sNum;
	*p++=sNum<<1;
	///
	*p++=rtu[0];
	*p++=rtu[1];
	*p++=rtu[2];
	*p++=rtu[3];
	xlen=7+(sNum<<1);
	crc=do_crc16((u8*)mUART.sensor.txBuf,xlen);
	*p++=crc;
	*p++=crc>>8;
	xlen+=2;
	UART1_SendNdata(xlen,(u8*)mUART.sensor.txBuf);
}

void modbus_send(struct tmpModbusQ_item_t *info){
	u8 tmpId=0;
	s32 tmpval=0;
	u8 strbuf[5];
	switch(info->cmd){
		case 0x03:{
			mbsInfoQt.nItem.id=info->id;
			mbsInfoQt.nItem.cmd=info->cmd;
			mbsInfoQt.nItem.regAddr=info->regAddr;
			mbsInfoQt.nItem.regNum=info->regNum;
			modbus_reqFun03(info->id,info->regAddr,info->regNum);
			if((mbsInfoQt.nItem.id>0)&&(mbsInfoQt.nItem.id<=defSYS_SENSORMAX)){
				tmpId=mbsInfoQt.nItem.id-1;
			}
			mSystem.sensor[tmpId].connNum++;
			if(mSystem.sensor[tmpId].connNum>=3){
				mSystem.sensor[tmpId].connNum=3;
				mSystem.sensor[tmpId].connErr=1;
			}
		}break;
		case 0x10:{
			mbsInfoQt.nItem.id=info->id;
			mbsInfoQt.nItem.cmd=info->cmd;
			mbsInfoQt.nItem.regAddr=info->regAddr;
			mbsInfoQt.nItem.regNum=info->regNum;
			///
			if(mbsInfoQt.nItem.regAddr==0x0000){
				if(dbFlasht.update.flag.status){
					tmpval=dbFlasht.update.nowpkt;
				}
				modbus_setFun10(info->id,info->regAddr,info->regNum,tmpval);
			}
			else if(mbsInfoQt.nItem.regAddr==0x000B){
				///
				mbsInfoQt.nItem.regNum=2;//固定2 regNum用来传递errcode
				snprintf((char*)strbuf,5,"E-%02u",info->regNum);
				modbus_setFun10_RTU(info->id,info->regAddr,2,strbuf);
			}
			mbsInfoQt.lcdErrNum++;
			
		}break;
		default:break;
	}
}

void modbus_AddReqList(void){
	u8 i=0,sensorNum=0;
	struct tmpModbusQ_item_t info;
	switch(FlashCfgt.msg.axleNum){
		case defAXLE_2:{
			sensorNum=4;
		}break;
		case defAXLE_4:{
			sensorNum=8;
		}break;
		case defAXLE_6A:{
			sensorNum=10;
		}break;
		case defAXLE_6B:{
			sensorNum=12;
		}break;
		default:{
			sensorNum=6;
		}break;
	}
	for(i=0;i<sensorNum;i++){
		info.id=i+1;
		///角度 + 温度
		info.cmd=0x03;
		info.regAddr=0x003d;
		info.regNum=0x0004;
		setMbs_MessageQ(&info);
//		///
//		info.cmd=0x03;
//		info.regAddr=0x0034;
//		info.regNum=0x0004;
//		setMbs_MessageQ(&info);
	}
}

void calcZaxleAngle(u8 devId){
	switch(FlashCfgt.msg.axleNum){
		case defAXLE_2:{
			if(devId<=2){
				getZAxleValue(mSystem.gvwWeight,mSystem.sensor[0].Yaw);
			}
		}break;
		case defAXLE_4:{
			if(devId<=4){
				getZAxleValue(mSystem.gvwWeight,mSystem.sensor[0].Yaw);
			}
		}break;
		case defAXLE_6A:{
			if(devId<=4){
				getZAxleValue(mSystem.gvwWeight,mSystem.sensor[0].Yaw);
			}
		}break;
		case defAXLE_6B:{
			if(devId<=4){
				getZAxleValue(mSystem.gvwWeight,mSystem.sensor[0].Yaw);
			}
		}break;
		default:{
			if(devId<=2){
				getZAxleValue(mSystem.gvwWeight,mSystem.sensor[0].Yaw);
			}
		}break;
	}
}

void modbus_RxProc(u8 len,u8 *buf){
	u8 tmpId=0;
  u16 crc=0;
	float fval=0.0f;
  if((buf[0]==mbsInfoQt.nItem.id)&&(mbsInfoQt.nItem.id>0)){
    crc=do_crc16((u8*)buf,len-2);
    if(crc==((buf[len-2])+(buf[len-1]<<8))){
			mbsInfoQt.busyTnum=5;//延时50ms
			tmpId=buf[0]-1;
      switch(buf[1]){
        case 3:{
					mbsInfoQt.connErrNum=0;
					if(tmpId<defSYS_SENSORMAX){
						mSystem.sensor[tmpId].connNum=0;
						mSystem.sensor[tmpId].connErr=0;
						if((mbsInfoQt.nItem.regAddr==0x003d)&&(mbsInfoQt.nItem.regNum==4)){	///角度 + 温度
							mSystem.sensor[tmpId].Roll=BUILD_UINT16(buf[4],buf[3]);
							mSystem.sensor[tmpId].Pitch=BUILD_UINT16(buf[6],buf[5]);
							mSystem.sensor[tmpId].Yaw=BUILD_UINT16(buf[8],buf[7]);
							mSystem.sensor[tmpId].temp=BUILD_UINT16(buf[10],buf[9]);
							fval=5.49316f*mSystem.sensor[tmpId].Roll;
							mSystem.sensor[tmpId].fRoll=fval;
							mSystem.sensor[tmpId].fRoll_Calibrate=mSystem.sensor[tmpId].fRoll-FlashCfgt.msg.sensorZero[tmpId];
							mSystem.sensor[tmpId].fRoll_Calibrate=-mSystem.sensor[tmpId].fRoll_Calibrate;
							connErrSet_SensorValue(buf[0]);//传感器错误得时候 要重新赋值
							///
							calcZaxleAngle(buf[0]);
						}
						else if((mbsInfoQt.nItem.regAddr==0x0034)&&(mbsInfoQt.nItem.regNum==4)){	//
							mSystem.sensor[tmpId].AX=BUILD_UINT16(buf[4],buf[3]);//加速度Ax
							mSystem.sensor[tmpId].GX=BUILD_UINT16(buf[10],buf[9]);//角速度Gx
						}
					}
				}break;
				case 16:{
					mbsInfoQt.lcdErrNum=0;
				}break;
				default:break;
			}
		}
	}
}

void connErrSet_SensorValue(u8 id){
	u8 i=0,tmpId=0;
	if((id>0)&&(id<=12)){
		tmpId=id-1;
		i=tmpId/2;//算出来只会有0-5
		i=(i<<1);
		if((mSystem.sensor[i].connErr)&&(mSystem.sensor[i+1].connErr)){
			mSystem.sensor[i].Roll=0;
			mSystem.sensor[i].Pitch=0;
			mSystem.sensor[i].Yaw=0;
			mSystem.sensor[i].temp=0;
		}
		else if(mSystem.sensor[i].connErr){
			mSystem.sensor[i].Roll=mSystem.sensor[i+1].Roll;
			mSystem.sensor[i].Pitch=mSystem.sensor[i+1].Pitch;
			mSystem.sensor[i].Yaw=mSystem.sensor[i+1].Yaw;
			mSystem.sensor[i].temp=mSystem.sensor[i+1].temp;
			mSystem.sensor[i].fRoll=mSystem.sensor[i+1].fRoll;
			mSystem.sensor[i].fRoll_Calibrate=mSystem.sensor[i+1].fRoll_Calibrate;
		}
		else if(mSystem.sensor[i+1].connErr){
			mSystem.sensor[i+1].Roll=mSystem.sensor[i].Roll;
			mSystem.sensor[i+1].Pitch=mSystem.sensor[i].Pitch;
			mSystem.sensor[i+1].Yaw=mSystem.sensor[i].Yaw;
			mSystem.sensor[i+1].temp=mSystem.sensor[i].temp;
			mSystem.sensor[i+1].fRoll=mSystem.sensor[i].fRoll;
			mSystem.sensor[i+1].fRoll_Calibrate=mSystem.sensor[i].fRoll_Calibrate;
		}
	}
}

u8 getSensorErrorInfo(void){
	u8 i=0,errcode=0;
	for(i=0;i<defSYS_SENSORMAX;i++){
		if(mSystem.sensor[i].connErr){
			errcode=i+1;
			break;
		}
	}
	return errcode;
}



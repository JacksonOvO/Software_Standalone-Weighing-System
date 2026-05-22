#include "ebyte.h"
#include "blb.h"
#include "uart.h"
#include "main.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"
#include "db_update.h"

volatile ebyteInfo_t ebyteInfot;


////////////

uint16_t crc16_ccitt_false(uint8_t *data, uint16_t length){
	uint8_t i;
	uint16_t crc = 0xffff;        //Initial value
	while(length--){
		crc^=(uint16_t)(*data++)<<8; // crc ^= (uint6_t)(*data)<<8; data++;
		for(i=0;i<8;++i){
			if(crc&0x8000)
				crc=(crc<<1)^0x1021;
			else
				crc<<=1;
		}
	}
	return crc;
}

u16 ebyte_cloudFrame(u8 len,u8 cmd){
	u8 *p=0,i=0,xlen=0;
	u16 crc=0;
	p=(u8*)mUART.ebyte.txBuf;
	xlen=len+19;
	*p++=0xAA;
	*p++=0x55;
	*p++=xlen;
	for(i=0;i<15;i++){
		*p++=mSystem.imei[i];
	}
	*p++=cmd;
	p+=len;
	crc=do_crc16((u8*)mUART.ebyte.txBuf,xlen);
	*p++=crc>>8;
	*p++=crc;
	return xlen+2;
}

u16 ebyte_cfgSocket(u8 id,u8 *ip,u16 port){
	u8 *p=0;
	u16 xlen=0;
	p=(u8*)mUART.ebyte.txBuf;
	xlen=snprintf((char*)p,512,"{\"type\":\"setSocket\",\"socketID\":%u,\"sw\":1,\"proc\":0,\"socket_type\":1,\"short_link\":0,\"addr\":\"%s\",\"desPort\":%u\r\n}",id,ip,port);
	return xlen;
}

u16 ebyte_softReset(void){
	u8 *p=0;
	u16 xlen=0;
	p=(u8*)mUART.ebyte.txBuf;
	xlen=snprintf((char*)p,512,"{\"type\":\"reload\"}\r\n");
	return xlen;
}

void ebyte_cloudRxProc(u16 len,u8 *buf){
	u8 xlen=0,updatelen=0,*p=0,mOffset=0,xflag=0;
	u16 i=0,crc=0,tmpPara[2];
	u32 tmpTimeStampe=0;
	mFloat_u fval[4];
	if((buf[0]==0xAA)&&(buf[1]==0x55)){
		xlen=buf[2];
		updatelen=buf[2];
		crc=do_crc16(buf,xlen);
		if(crc==BUILD_UINT16(buf[xlen+1],buf[xlen])){
			ebyteInfot.flag.busy=0;
			ebyteInfot.busyTnum=0;
			xlen=0;
			switch(buf[ebyte_cmdOffset]){
				case 0xc8:{	//设备请求系数时 平台的应答
					
				}break;
				case 0xc9:
				case 0xca:{	//平台下发系数
					
				}break;
				case 0xcb:{	//切换工作模式
					if(buf[ebyte_appDataOffset]==0x63){	//调试模式
						ebyteInfot.heartBaseTime=500;//10ms计数 5s对应500
					}
					else if(buf[ebyte_appDataOffset]==0x64){	//本地模式
						ebyteInfot.heartBaseTime=6000;//10ms计数 60s对应6000
					}
					mOffset=ebyte_appDataOffset+1;
					tmpTimeStampe=BUILD_UINT32(buf[mOffset+3],buf[mOffset+2],buf[mOffset+1],buf[mOffset]);
					///ack
					p=(u8*)&mUART.ebyte.txBuf[ebyte_appDataOffset];
					*p++=buf[ebyte_appDataOffset];
					*p++=tmpTimeStampe>>24;
					*p++=tmpTimeStampe>>16;
					*p++=tmpTimeStampe>>8;
					*p++=tmpTimeStampe;
					mSystem.timeStamp=tmpTimeStampe;
					xlen=ebyte_cloudFrame(5,0xcb);
				}break;
				case 0xcc:{	//设备上报传感器数据时 平台的应答
					mSystem.timeStamp=BUILD_UINT32(buf[ebyte_appDataOffset+7],buf[ebyte_appDataOffset+6],buf[ebyte_appDataOffset+5],buf[ebyte_appDataOffset+4]);
				}break;
				case 0xE0:{	//平台下发升级请求
					xflag=0;
					if((dbFlasht.update.flag.status==0)&&(mSystem.flag.flashReady)){
						if(buf[ebyte_appDataOffset+8]==mHARDFLAG){
							dbFlasht.update.flag.status=1;
							dbFlasht.update.flag.result=0;
							dbFlasht.update.nowpkt=0;
							dbFlasht.update.getpkt=0;
							dbFlasht.update.rxoffset=0;
							dbFlasht.update.tolbytes=BUILD_UINT32(buf[ebyte_appDataOffset+3],buf[ebyte_appDataOffset+2],buf[ebyte_appDataOffset+1],buf[ebyte_appDataOffset]);
							dbFlasht.update.tolpkt=BUILD_UINT16(buf[ebyte_appDataOffset+5],buf[ebyte_appDataOffset+4]);
							dbFlasht.update.rxcrc=BUILD_UINT16(buf[ebyte_appDataOffset+7],buf[ebyte_appDataOffset+6]);
							///
							if(dbFlasht.update.tolbytes<=(FLASH_APP_END_ADDR-FLASH_APP_START_ADDR)){
								//可以升级
								xflag=0;
							}
							else{	//其他错误
								xflag=2;
							}
						}
						else{
							//不可以升级 版本异常
							xflag=1;
						}
					}
					else{	//其他错误
						xflag=3;//当前已经升级中
					}
					///ack
					p=(u8*)&mUART.ebyte.txBuf[ebyte_appDataOffset];
					*p++=xflag;
					xlen=ebyte_cloudFrame(1,0xE0);
				}break;
				case 0xE1:{	//平台应答升级包内容
					if((dbFlasht.update.flag.status)&&(updatelen>25)){
						dbFlasht.update.nowpkt=BUILD_UINT16(buf[ebyte_appDataOffset+1],buf[ebyte_appDataOffset]);
						if(dbFlasht.update.getpkt==dbFlasht.update.nowpkt){
							dbFlasht.update.getpkt++;
						}
						dbFlasht.update.busyTnum=10;//100ms
						////
						if(dbFlasht.update.nowpkt%32==0){	//每4k的第一个包
							for(i=0;i<4096;i++){
								dbFlasht.commbuf[i]=0xff;
							}
							dbFlasht.update.rxoffset=0;
							dbFlasht.update.lastpkt=0xff;
						}
						updatelen-=25;//19+2+4  4byte是时间戳 这里不用
						for(i=0;i<updatelen;i++){
							dbFlasht.commbuf[i+dbFlasht.update.rxoffset]=buf[i+ebyte_appDataOffset+2];
						}
						if(dbFlasht.update.lastpkt!=dbFlasht.update.nowpkt){
							dbFlasht.update.lastpkt=dbFlasht.update.nowpkt;
							dbFlasht.update.rxoffset+=updatelen;
						}
						if((dbFlasht.update.rxoffset>=4096)||((dbFlasht.update.nowpkt+1)==dbFlasht.update.tolpkt)){
							dbFlasht.update.rxoffset=0;
							tmpTimeStampe=dbIFS_mainCode_sADDR+(dbFlasht.update.nowpkt<<7);
							tmpTimeStampe=getSPIFlashFirstAddr(tmpTimeStampe);
							if(tmpTimeStampe<=dbIFS_mainCode_eADDR){
								db_Update_write(tmpTimeStampe,(u8*)dbFlasht.commbuf,4096);
							}
						}
						///
						if((dbFlasht.update.nowpkt+1)==dbFlasht.update.tolpkt){	///升级完成
							dbFlasht.update.flag.status=0;//停止获取
							if(isMainUpdateSuccess()){	//升级完成 等待设备重启
								dbFlasht.update.flag.result=1;//升级成功
							}
							else{	//升级失败
								///清除升级标志
								clearUpdataFlag();
							}
							///上报升级结果
							ebyteInfot.dsc.up_updateResult=1;
							ebyteInfot.reUp_UpdateOverTnum=0;
							ebyteInfot.reUp_UpdateNum=0;
						}
					}
				}break;
				case 0xE2:{	//平台应答升级结果指令
					if(buf[ebyte_appDataOffset]==0x55){
						ebyteInfot.tmpdsc.up_updateResult=0;//clear
						ebyteInfot.reUp_UpdateNum=0;
						ebyteInfot.reUp_UpdateOverTnum=0;
						///准备重启设备
						mSystem.flag.reset=1;
						mSystem.resetNum=10;//上报升级结果后 设备立马重启
					}
				}break;
				default:break;
			}
			///ack
			if(xlen>0){
				UART2_SendNdata(xlen,(u8*)mUART.ebyte.txBuf);
				xlen=0;
			}
		}
	}
}

void ebyte_cfgRxProc(u16 len,u8 *buf){
	char *p=0,*q=0;
	u8 i=0,ucount=0,uflag=0;
	u16 desport=0;
	p=strstr((char*)buf,"\"type\":\t\"getSocketRes\"");
	if(p){
		ebyteInfot.flag.busy=0;
		ebyteInfot.busyTnum=0;
		q=strstr(p,"\"status\":");
		if(q){
			q+=9;
			ucount=strtol(q,0,10);
			if(ucount==2){	///网络连接成功
				ebyteInfot.flag.connOk=1;
			}
			else{
				ebyteInfot.flag.connOk=0;
			}
		}
		///addr
		uflag=0;
		q=strstr(p,"\"addr\":");
		if(q){
			q+=7;
			q=strchr(q,'"');
			if(q){
				q++;
				ucount=strlen((char*)FlashCfgt.msg.ip);
				if(strncmp(q,(char*)FlashCfgt.msg.ip,ucount)==0){
					uflag|=0x01;
				}
			}
		}
		q=strstr(p,"\"desPort\":");
		if(q){
			q+=10;
			desport=strtol(q,0,10);
			if(desport==FlashCfgt.msg.port){
				uflag|=0x02;
			}
		}
		if(uflag==0x03){	//ip和端口正确
			mSystem.ipcheckNum=0;
		}
		else{
			mSystem.ipcheckNum++;
			if(mSystem.ipcheckNum>=3){
				mSystem.ipcheckNum=0;
				///ip校验失败  重新设置模块的ip
				ebyteInfot.flag.setConfig=1;
			}
		}
	}
	////
	p=strstr((char*)buf,"\"type\":\t\"getStatusRes\"");
	if(p){
		ebyteInfot.flag.busy=0;
		ebyteInfot.busyTnum=0;
		q=strstr(p,"\"imei\":\t\"");
		if(q){
			q+=9;
			ucount=0;
			for(i=0;i<15;i++){
				if((*q>=0x30)&&(*q<=0x39)){
					mSystem.imei[ucount]=(*q-0x30);
					q++;
					ucount++;
				}
			}
			if(ucount==15){
				ebyteInfot.flag.imeiOk=1;
			}
		}
		///
		q=strstr(p,"\"iccid\":\t\"");
		if(q){
			q+=10;
			ucount=0;
			for(i=0;i<20;i++){
				if(((*q>=0x30)&&(*q<=0x39))||(((*q>=65)&&(*q<=90)))||((*q>=97)&&(*q<=122))){
					mSystem.iccid[ucount]=*q;
					q++;
					ucount++;
				}
			}
		}
	}
}

///10ms
void ebyte_cloudSendProc(void){
	u8 *p=0,i=0;
	u16 xlen=0;
	if(mSystem.flag.t10ms2==0)return ;
	mSystem.flag.t10ms2=0;
	////
	if(ebyteInfot.flag.busy==0){
		if(ebyteInfot.flag.setReload){
			ebyteInfot.flag.setReload=0;
			xlen=ebyte_softReset();
		}
		else if(ebyteInfot.dsc.devReqCoeff){
			ebyteInfot.tmpdsc.devReqCoeff=ebyteInfot.dsc.devReqCoeff;
			ebyteInfot.dsc.devReqCoeff=0;
			///
			p=(u8*)&mUART.ebyte.txBuf[19];
			*p++=0x64;
			xlen=ebyte_cloudFrame(1,0xc8);
		}
		else if(ebyteInfot.dsc.heart){
			ebyteInfot.dsc.heart=0;
			p=(u8*)&mUART.ebyte.txBuf[19];
			///
			*p++=ebyteInfot.serialNum>>8;
			*p++=ebyteInfot.serialNum;
			*p++=mSystem.timeStamp>>24;
			*p++=mSystem.timeStamp>>16;
			*p++=mSystem.timeStamp>>8;
			*p++=mSystem.timeStamp;
			*p++=FlashCfgt.msg.sensorNum;
			for(i=0;i<FlashCfgt.msg.sensorNum;i++){
				*p++=i+0x01;
				*p++=mSystem.sensor[i].Roll>>8;
				*p++=mSystem.sensor[i].Roll;
				*p++=mSystem.sensor[i].Pitch>>8;
				*p++=mSystem.sensor[i].Pitch;
				*p++=mSystem.sensor[i].Yaw>>8;
				*p++=mSystem.sensor[i].Yaw;
				*p++=mSystem.sensor[i].temp>>8;
				*p++=mSystem.sensor[i].temp;
				*p++=mSystem.sensor[i].GX>>8;
				*p++=mSystem.sensor[i].GX;
				*p++=mSystem.sensor[i].AX>>8;
				*p++=mSystem.sensor[i].AX;
			}
			ebyteInfot.serialNum++;
			xlen=ebyte_cloudFrame(13*FlashCfgt.msg.sensorNum+7,0xcc);
		}
		else if(ebyteInfot.dsc.up_updateResult){
			ebyteInfot.tmpdsc.up_updateResult=ebyteInfot.dsc.up_updateResult;
			ebyteInfot.dsc.up_updateResult=0;
			///
			p=(u8*)&mUART.ebyte.txBuf[19];
			if(dbFlasht.update.flag.result){
				*p++=0x00;//升级成功
			}
			else{
				*p++=0x01;//升级失败
			}
			xlen=ebyte_cloudFrame(1,0xE2);
		}
		else{
			//获取升级包
			xlen=get_cloud_dbUpdate();
		}
		///
		if(xlen>0){
			ebyteInfot.flag.busy=1;
			ebyteInfot.busyTnum=0;
			UART2_SendNdata(xlen,(u8*)mUART.ebyte.txBuf);
			xlen=0;
		}
	}
	else{
		ebyteInfot.busyTnum++;
		if(ebyteInfot.busyTnum>1000){	//10s
			ebyteInfot.busyTnum=0;
			ebyteInfot.flag.busy=0;
		}
	}
	///
	if((ebyteInfot.flag.connOk)&&(ebyteInfot.flag.imeiOk)){
		//联网后60s获取一次状态
		ebyteInfot.getEbyteStatusTnum++;
		if(ebyteInfot.getEbyteStatusTnum>6000){	
			ebyteInfot.getEbyteStatusTnum=0;
			if(dbFlasht.update.flag.status==0){
				ebyteInfot.flag.getSocket=1;
			}
		}
		///心跳
		if(ebyteInfot.heartBaseTime<500){	//5s
			ebyteInfot.heartBaseTime=500;
		}
		else if(ebyteInfot.heartBaseTime>=30000){	//5分
			ebyteInfot.heartBaseTime=30000;
		}
		ebyteInfot.heartTnum++;
		if(ebyteInfot.heartTnum>=ebyteInfot.heartBaseTime){
			ebyteInfot.heartTnum=0;
			ebyteInfot.dsc.heart=1;
		}
	}
	else{
		ebyteInfot.getEbyteStatusTnum++;
		if(ebyteInfot.getEbyteStatusTnum>500){
			ebyteInfot.getEbyteStatusTnum=0;
			ebyteInfot.flag.getStauts=1;
			ebyteInfot.flag.getSocket=1;
		}
	}
	////升级相关 获取升级包时稍微延时一下
	if(dbFlasht.update.flag.busy){
		if(dbFlasht.update.busyTnum>0){
			dbFlasht.update.busyTnum--;
		}
		else{
			dbFlasht.update.flag.busy=0;
		}
	}
	////数据重发判断
	if(ebyteInfot.tmpdsc.devReqCoeff){	//请求系数 30s重发 最多请求5次
		ebyteInfot.reReqOverTnum++;
		if(ebyteInfot.reReqOverTnum>=3000){
			ebyteInfot.reReqOverTnum=0;
			ebyteInfot.tmpdsc.devReqCoeff=0;
			if(ebyteInfot.reReqCoeffNum<5){
				ebyteInfot.reReqCoeffNum++;
				ebyteInfot.dsc.devReqCoeff=1;
			}
			else{
				ebyteInfot.reReqCoeffNum=0;
			}
		}
	}
	if(ebyteInfot.tmpdsc.up_updateResult){
		ebyteInfot.reUp_UpdateOverTnum++;
		if(ebyteInfot.reUp_UpdateOverTnum>=30){	//3s
			ebyteInfot.reUp_UpdateOverTnum=0;
			ebyteInfot.tmpdsc.up_updateResult=0;
			if(ebyteInfot.reUp_UpdateNum<5){
				ebyteInfot.reUp_UpdateNum++;
				ebyteInfot.dsc.up_updateResult=1;
			}
			else{
				ebyteInfot.reUp_UpdateNum=0;
			}
		}
	}
}

void checkEbyteOverTime(void){	//1s
	ebyteInfot.noDataTnum++;
	if(ebyteInfot.noDataTnum>=600){	//10Min 连不上 重启设备
		ebyteInfot.noDataTnum=0;
		ebyteInfot.flag.connOk=0;
	}
}


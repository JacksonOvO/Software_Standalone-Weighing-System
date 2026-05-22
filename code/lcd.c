#include "lcd.h"
#include "blb.h"
#include "uart.h"
#include "main.h"
#include "common.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "db_update.h"
#include "centerWeight.h"


void lcd_setPage(u16 page)
{
	lcdInfot.pageIdx=page;
	UART4_SendChar(0xA5);
	UART4_SendChar(0x5A);
	UART4_SendChar(0x04);
	UART4_SendChar(0x80);
	UART4_SendChar(0x03);
	UART4_SendChar(page>>8);
	UART4_SendChar(page);
}

void lcd_setInputPage(u8 keyValue)
{
	UART4_SendChar(0xA5);
	UART4_SendChar(0x5A);
	UART4_SendChar(0x03);
	UART4_SendChar(0x80);
	UART4_SendChar(0x4f);
	UART4_SendChar(keyValue);
}

void lcd_setString(u16 regAddr,u16 len){
	lcdInfot.txbuf[0]=0xA5;
	lcdInfot.txbuf[1]=0x5A;
	lcdInfot.txbuf[2]=len+3;
	lcdInfot.txbuf[3]=0x82;
	lcdInfot.txbuf[4]=regAddr>>8;
	lcdInfot.txbuf[5]=regAddr;
	UART4_SendNdata(len+6,(u8*)lcdInfot.txbuf);
}

void lcd_setVarValue(u16 regAddr,u8 regNum){
	u8 xlen=0;
	xlen=(regNum<<1);
	lcdInfot.txbuf[0]=0xA5;
	lcdInfot.txbuf[1]=0x5A;
	lcdInfot.txbuf[2]=xlen+3;
	lcdInfot.txbuf[3]=0x82;
	lcdInfot.txbuf[4]=regAddr>>8;
	lcdInfot.txbuf[5]=regAddr;
	UART4_SendNdata(xlen+6,(u8*)lcdInfot.txbuf);
}

///用描述指针的地址
void lcd_setVarColor(u16 regAddr,u8 regNum){
	u8 xlen=0;
	u16 tmpAddr=regAddr+3;
	xlen=(regNum<<1);
	lcdInfot.txbuf[0]=0xA5;
	lcdInfot.txbuf[1]=0x5A;
	lcdInfot.txbuf[2]=xlen+3;
	lcdInfot.txbuf[3]=0x82;
	lcdInfot.txbuf[4]=tmpAddr>>8;
	lcdInfot.txbuf[5]=tmpAddr;
	UART4_SendNdata(xlen+6,(u8*)lcdInfot.txbuf);
}

void lcd_showStatusIcon(void){
	u8 *p=0,i=0;
	p=(u8*)&lcdInfot.txbuf[6];
	switch(FlashCfgt.msg.axleNum){
		case defAXLE_2:{	//12  34
			if(mSystem.sensor[0].connErr){
				*p++=0x00;
				*p++=13;
			}
			else{
				*p++=0x00;
				*p++=1;
			}
			if(mSystem.sensor[1].connErr){
				*p++=0x00;
				*p++=14;
			}
			else{
				*p++=0x00;
				*p++=2;
			}
			if(mSystem.sensor[2].connErr){
				*p++=0x00;
				*p++=15;
			}
			else{
				*p++=0x00;
				*p++=3;
			}
			if(mSystem.sensor[3].connErr){
				*p++=0x00;
				*p++=16;
			}
			else{
				*p++=0x00;
				*p++=4;
			}
			for(i=0;i<8;i++){
				*p++=0x00;
				*p++=0x00;
			}
		}break;
		case defAXLE_4:{	//1234    5678
			if(mSystem.sensor[0].connErr){
				*p++=0x00;
				*p++=13;
			}
			else{
				*p++=0x00;
				*p++=1;
			}
			if(mSystem.sensor[1].connErr){
				*p++=0x00;
				*p++=14;
			}
			else{
				*p++=0x00;
				*p++=2;
			}
			if(mSystem.sensor[2].connErr){
				*p++=0x00;
				*p++=15;
			}
			else{
				*p++=0x00;
				*p++=3;
			}
			if(mSystem.sensor[3].connErr){
				*p++=0x00;
				*p++=16;
			}
			else{
				*p++=0x00;
				*p++=4;
			}
			if(mSystem.sensor[4].connErr){
				*p++=0x00;
				*p++=17;
			}
			else{
				*p++=0x00;
				*p++=5;
			}
			if(mSystem.sensor[5].connErr){
				*p++=0x00;
				*p++=18;
			}
			else{
				*p++=0x00;
				*p++=6;
			}
			if(mSystem.sensor[6].connErr){
				*p++=0x00;
				*p++=19;
			}
			else{
				*p++=0x00;
				*p++=7;
			}
			if(mSystem.sensor[7].connErr){
				*p++=0x00;
				*p++=20;
			}
			else{
				*p++=0x00;
				*p++=8;
			}
			for(i=0;i<4;i++){
				*p++=0x00;
				*p++=0x00;
			}
		}break;
		case defAXLE_6A:{	//前1234      后5 6 7 8 9 10
			if(mSystem.sensor[0].connErr){
				*p++=0x00;
				*p++=13;
			}
			else{
				*p++=0x00;
				*p++=1;
			}
			if(mSystem.sensor[1].connErr){
				*p++=0x00;
				*p++=14;
			}
			else{
				*p++=0x00;
				*p++=2;
			}
			if(mSystem.sensor[2].connErr){
				*p++=0x00;
				*p++=15;
			}
			else{
				*p++=0x00;
				*p++=3;
			}
			if(mSystem.sensor[3].connErr){
				*p++=0x00;
				*p++=16;
			}
			else{
				*p++=0x00;
				*p++=4;
			}
			if(mSystem.sensor[4].connErr){
				*p++=0x00;
				*p++=17;
			}
			else{
				*p++=0x00;
				*p++=5;
			}
			if(mSystem.sensor[5].connErr){
				*p++=0x00;
				*p++=18;
			}
			else{
				*p++=0x00;
				*p++=6;
			}
			if(mSystem.sensor[6].connErr){
				*p++=0x00;
				*p++=19;
			}
			else{
				*p++=0x00;
				*p++=7;
			}
			if(mSystem.sensor[7].connErr){
				*p++=0x00;
				*p++=20;
			}
			else{
				*p++=0x00;
				*p++=8;
			}
			if(mSystem.sensor[8].connErr){
				*p++=0x00;
				*p++=21;
			}
			else{
				*p++=0x00;
				*p++=9;
			}
			if(mSystem.sensor[9].connErr){
				*p++=0x00;
				*p++=22;
			}
			else{
				*p++=0x00;
				*p++=10;
			}
			for(i=0;i<2;i++){
				*p++=0x00;
				*p++=0x00;
			}
		}break;
		case defAXLE_6B:{	//前
			if(mSystem.sensor[0].connErr){
				*p++=0x00;
				*p++=13;
			}
			else{
				*p++=0x00;
				*p++=1;
			}
			if(mSystem.sensor[1].connErr){
				*p++=0x00;
				*p++=14;
			}
			else{
				*p++=0x00;
				*p++=2;
			}
			if(mSystem.sensor[2].connErr){
				*p++=0x00;
				*p++=15;
			}
			else{
				*p++=0x00;
				*p++=3;
			}
			if(mSystem.sensor[3].connErr){
				*p++=0x00;
				*p++=16;
			}
			else{
				*p++=0x00;
				*p++=4;
			}
			if(mSystem.sensor[4].connErr){
				*p++=0x00;
				*p++=17;
			}
			else{
				*p++=0x00;
				*p++=5;
			}
			if(mSystem.sensor[5].connErr){
				*p++=0x00;
				*p++=18;
			}
			else{
				*p++=0x00;
				*p++=6;
			}
			if(mSystem.sensor[6].connErr){
				*p++=0x00;
				*p++=19;
			}
			else{
				*p++=0x00;
				*p++=7;
			}
			if(mSystem.sensor[7].connErr){
				*p++=0x00;
				*p++=20;
			}
			else{
				*p++=0x00;
				*p++=8;
			}
			if(mSystem.sensor[8].connErr){
				*p++=0x00;
				*p++=21;
			}
			else{
				*p++=0x00;
				*p++=9;
			}
			if(mSystem.sensor[9].connErr){
				*p++=0x00;
				*p++=22;
			}
			else{
				*p++=0x00;
				*p++=10;
			}
			if(mSystem.sensor[10].connErr){
				*p++=0x00;
				*p++=23;
			}
			else{
				*p++=0x00;
				*p++=11;
			}
			if(mSystem.sensor[11].connErr){
				*p++=0x00;
				*p++=24;
			}
			else{
				*p++=0x00;
				*p++=12;
			}
		}break;
		default:{	//默认3轴   12     3456
			if(mSystem.sensor[0].connErr){
				*p++=0x00;
				*p++=13;
			}
			else{
				*p++=0x00;
				*p++=1;
			}
			if(mSystem.sensor[1].connErr){
				*p++=0x00;
				*p++=14;
			}
			else{
				*p++=0x00;
				*p++=2;
			}
			if(mSystem.sensor[2].connErr){
				*p++=0x00;
				*p++=15;
			}
			else{
				*p++=0x00;
				*p++=3;
			}
			if(mSystem.sensor[3].connErr){
				*p++=0x00;
				*p++=16;
			}
			else{
				*p++=0x00;
				*p++=4;
			}
			if(mSystem.sensor[4].connErr){
				*p++=0x00;
				*p++=17;
			}
			else{
				*p++=0x00;
				*p++=5;
			}
			if(mSystem.sensor[5].connErr){
				*p++=0x00;
				*p++=18;
			}
			else{
				*p++=0x00;
				*p++=6;
			}
			for(i=0;i<6;i++){
				*p++=0x00;
				*p++=0x00;
			}
		}break;
	}
	///喇叭
	if(mSystem.flag.alarmLed==1){	//红
		*p++=0x00;
		*p++=26;
	}
	else if(mSystem.flag.alarmLed==2){	//黄
		*p++=0x00;
		*p++=27;
	}
	else{
		*p++=0x00;
		*p++=28;
	}
	lcd_setVarValue(0x0508,13);
}

void lcd_showSystemTime(void){
	//A5 5A 0A 80 1F 5A 25 11 15 06 16 42 07
	u8 ubuf[7];
	lcdInfot.txbuf[0]=0xA5;
	lcdInfot.txbuf[1]=0x5A;
	lcdInfot.txbuf[2]=0x0A;
	lcdInfot.txbuf[3]=0x82;
	lcdInfot.txbuf[4]=0x00;
	lcdInfot.txbuf[5]=0x80;
	///
	getNowTime(mSystem.timeStamp,ubuf);
	lcdInfot.txbuf[6]=((ubuf[0]/10)<<4)+(ubuf[0]%10);
	lcdInfot.txbuf[7]=((ubuf[1]/10)<<4)+(ubuf[1]%10);
	lcdInfot.txbuf[8]=((ubuf[2]/10)<<4)+(ubuf[2]%10);
	lcdInfot.txbuf[9]=ubuf[6];
	lcdInfot.txbuf[10]=((ubuf[3]/10)<<4)+(ubuf[3]%10);
	lcdInfot.txbuf[11]=((ubuf[4]/10)<<4)+(ubuf[4]%10);
	lcdInfot.txbuf[12]=((ubuf[5]/10)<<4)+(ubuf[5]%10);
	UART4_SendNdata(13,(u8*)lcdInfot.txbuf);
}

void lcd_showSetWork(void){
	u8 *p=0;
	u16 color=0;
	p=(u8*)&lcdInfot.txbuf[6];
	///净重
	*p++=mSystem.loadWeight>>24;
	*p++=mSystem.loadWeight>>16;
	*p++=mSystem.loadWeight>>8;
	*p++=mSystem.loadWeight;
	///前桥
	*p++=mSystem.forntAxleWeight>>24;
	*p++=mSystem.forntAxleWeight>>16;
	*p++=mSystem.forntAxleWeight>>8;
	*p++=mSystem.forntAxleWeight;
	///后桥
	*p++=mSystem.rearAxleWeight>>24;
	*p++=mSystem.rearAxleWeight>>16;
	*p++=mSystem.rearAxleWeight>>8;
	*p++=mSystem.rearAxleWeight;
	///总重
	*p++=mSystem.gvwWeight>>24;
	*p++=mSystem.gvwWeight>>16;
	*p++=mSystem.gvwWeight>>8;
	*p++=mSystem.gvwWeight;
	lcd_setVarValue(0x0500,8);
	//总重字体颜色
	p=(u8*)&lcdInfot.txbuf[6];
	if(mSystem.flag.alarmLed==1){	//红
		color=0xf800;
		*p++=color>>8;
		*p++=color;
	}
	else if(mSystem.flag.alarmLed==2){	//黄
		color=0xffe0;
		*p++=color>>8;
		*p++=color;
	}
	else{	//正常
		color=0xffff;
		*p++=color>>8;
		*p++=color;
	}
	lcd_setVarColor(0x1030,1);
	//前轴重字体颜色
	p=(u8*)&lcdInfot.txbuf[6];
	if(mSystem.flag.alarmFront){
		color=0xf800;
		*p++=color>>8;
		*p++=color;
	}
	else{
		color=0xffff;
		*p++=color>>8;
		*p++=color;
	}
	lcd_setVarColor(0x1010,1);
	//后轴重字体颜色
	p=(u8*)&lcdInfot.txbuf[6];
	if(mSystem.flag.alarmRear){
		color=0xf800;
		*p++=color>>8;
		*p++=color;
	}
	else{
		color=0xffff;
		*p++=color>>8;
		*p++=color;
	}
	lcd_setVarColor(0x1020,1);
}

void lcd_showSetVehicle(void){
	u8 *p=0;
	p=(u8*)&lcdInfot.txbuf[6];
	///
	*p++=FlashCfgt.msg.tareWeight>>24;
	*p++=FlashCfgt.msg.tareWeight>>16;
	*p++=FlashCfgt.msg.tareWeight>>8;
	*p++=FlashCfgt.msg.tareWeight;
	///
	*p++=FlashCfgt.msg.ratedLoadWeight>>24;
	*p++=FlashCfgt.msg.ratedLoadWeight>>16;
	*p++=FlashCfgt.msg.ratedLoadWeight>>8;
	*p++=FlashCfgt.msg.ratedLoadWeight;
	///
	*p++=0x00;
	*p++=0x00;
	*p++=FlashCfgt.msg.carXs>>8;
	*p++=FlashCfgt.msg.carXs;
	///
	*p++=FlashCfgt.msg.loadSet1>>24;
	*p++=FlashCfgt.msg.loadSet1>>16;
	*p++=FlashCfgt.msg.loadSet1>>8;
	*p++=FlashCfgt.msg.loadSet1;
	///
	*p++=FlashCfgt.msg.loadSet2>>24;
	*p++=FlashCfgt.msg.loadSet2>>16;
	*p++=FlashCfgt.msg.loadSet2>>8;
	*p++=FlashCfgt.msg.loadSet2;
	///
	*p++=FlashCfgt.msg.loadSet3>>24;
	*p++=FlashCfgt.msg.loadSet3>>16;
	*p++=FlashCfgt.msg.loadSet3>>8;
	*p++=FlashCfgt.msg.loadSet3;
	///
	*p++=0x00;
	*p++=0x00;
	*p++=0x00;
	*p++=FlashCfgt.msg.alarmLevel1;
	///
	*p++=0x00;
	*p++=0x00;
	*p++=0x00;
	*p++=FlashCfgt.msg.alarmLevel2;
	///
	*p++=0x00;
	*p++=FlashCfgt.msg.lockEn;
	///
	*p++=FlashCfgt.msg.lockWeight>>24;
	*p++=FlashCfgt.msg.lockWeight>>16;
	*p++=FlashCfgt.msg.lockWeight>>8;
	*p++=FlashCfgt.msg.lockWeight;
	///
	*p++=FlashCfgt.msg.lockTareWeight>>24;
	*p++=FlashCfgt.msg.lockTareWeight>>16;
	*p++=FlashCfgt.msg.lockTareWeight>>8;
	*p++=FlashCfgt.msg.lockTareWeight;
	///
	*p++=FlashCfgt.msg.lockTareAxle1>>24;
	*p++=FlashCfgt.msg.lockTareAxle1>>16;
	*p++=FlashCfgt.msg.lockTareAxle1>>8;
	*p++=FlashCfgt.msg.lockTareAxle1;
	///
	*p++=FlashCfgt.msg.lockTareAxle2>>24;
	*p++=FlashCfgt.msg.lockTareAxle2>>16;
	*p++=FlashCfgt.msg.lockTareAxle2>>8;
	*p++=FlashCfgt.msg.lockTareAxle2;
	///
	*p++=FlashCfgt.msg.lockTareAxle3>>24;
	*p++=FlashCfgt.msg.lockTareAxle3>>16;
	*p++=FlashCfgt.msg.lockTareAxle3>>8;
	*p++=FlashCfgt.msg.lockTareAxle3;
	lcd_setVarValue(0x0601,27);
}

void lcd_showSetSensor(void){
	u8 *p=0,i=0;
	p=(u8*)&lcdInfot.txbuf[6];
	for(i=0;i<12;i++){
		*p++=mSystem.sensor[i].fRoll_Calibrate>>24;
		*p++=mSystem.sensor[i].fRoll_Calibrate>>16;
		*p++=mSystem.sensor[i].fRoll_Calibrate>>8;
		*p++=mSystem.sensor[i].fRoll_Calibrate;
	}
	lcd_setVarValue(0x0720,24);
	//计算系数
	p=(u8*)&lcdInfot.txbuf[6];
	*p++=FlashCfgt.msg.calcXs1>>8;
	*p++=FlashCfgt.msg.calcXs1;
	*p++=FlashCfgt.msg.calcXs2>>8;
	*p++=FlashCfgt.msg.calcXs2;
	*p++=FlashCfgt.msg.calcXs3>>8;
	*p++=FlashCfgt.msg.calcXs3;
	*p++=FlashCfgt.msg.calcXs4>>8;
	*p++=FlashCfgt.msg.calcXs4;
	*p++=FlashCfgt.msg.calcXs5>>8;
	*p++=FlashCfgt.msg.calcXs5;
	*p++=FlashCfgt.msg.calcXs6>>8;
	*p++=FlashCfgt.msg.calcXs6;
	//轴数
	*p++=0x00;
	*p++=FlashCfgt.msg.axleNum;
	lcd_setVarValue(0x0710,7);
}

void lcd_showSetOther(void){
	u8 *p=0;
	u16 version=0;
	p=(u8*)&lcdInfot.txbuf[6];
	version=defSoftVersion;
	*p++=version>>8;
	*p++=version;
	lcd_setVarValue(0x0620,1);
}

void lcd_SetPageInit(u16 pageId){
	switch(lcdInfot.pageIdx){
		case LCD_PAGE_WORK:{
			lcd_showStatusIcon();
		}break;
		case LCD_PAGE_SET_Vehicle:{
			lcd_showSetVehicle();
		}break;
		case LCD_PAGE_SET_Sensor:{
			lcd_showSetSensor();
		}break;
		case LCD_PAGE_SET_Other:{
			lcd_showSetOther();
		}break;
		default:break;
	}
}

void lcd_SetPagePeriod(u16 pageId){
	switch(lcdInfot.pageIdx){
		case LCD_PAGE_WORK:{
			lcd_showStatusIcon();
			lcd_showSetWork();
		}break;
		case LCD_PAGE_SET_Vehicle:{
			
		}break;
		case LCD_PAGE_SET_Sensor:{
			lcd_showSetSensor();
		}break;
		case LCD_PAGE_SET_Other:{
			lcd_showSetOther();
		}break;
		default:break;
	}
}

void lcd_SendProc(void){
	if(dbFlasht.update.flag.status)return;
	///有变化 发送一次
	if(lcdInfot.pagelastIdx!=lcdInfot.pageIdx){
		lcdInfot.pagelastIdx=lcdInfot.pageIdx;
		lcd_SetPageInit(lcdInfot.pageIdx);
	}
	///计时
	lcdInfot.timeNum++;
	if(lcdInfot.timeNum>=10){	//1s
		lcdInfot.timeNum=0;
		lcd_SetPagePeriod(lcdInfot.pageIdx);
	}
}

void lcd_rxParse(u16 len,u8 *buf){
	u8 xlen=0,regNum=0;
	u16 sRegAddr=0,uRegValue=0;
	u32 u32Value=0;
	if((buf[0]==0xA5)&&(buf[1]==0x5A)&&(buf[3]==0x83)){
		xlen=buf[2];
		sRegAddr=BUILD_UINT16(buf[5],buf[4]);
		regNum=buf[6];
		switch(sRegAddr){
			case 0x0580:{	//输入密码
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(u32Value==134139){
						lcd_setPage(LCD_PAGE_SET_Vehicle);
					}
				}
			}break;
			case 0x0582:{	//菜单长按
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(uRegValue==3){	
						lcd_setInputPage(100);//100是显示屏上定义的按键码值   弹出输入密码的对话框
					}
				}
			}break;
			case 0x0600:{	//按键
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(uRegValue==0x0001){	//设置-车辆参数
						lcdInfot.pageIdx=LCD_PAGE_SET_Vehicle;
					}
					else if(uRegValue==0x0002){	//设置-传感器
						lcdInfot.pageIdx=LCD_PAGE_SET_Sensor;
					}
					else if(uRegValue==0x0003){	//设置-其他
						lcdInfot.pageIdx=LCD_PAGE_SET_Other;
					}
					else if(uRegValue==0x0004){	//返回
						lcd_setPage(LCD_PAGE_WORK);
					}
					else if(uRegValue==0x0005){	//红灯
						mSystem.manuLed=1;
					}
					else if(uRegValue==0x0006){	//黄灯
						mSystem.manuLed=2;
					}
					else if(uRegValue==0x0007){	//喇叭
						mSystem.manuLed=3;
					}
					else if(uRegValue==0x0008){	//全关
						mSystem.manuLed=0;
						sysAlarmBeepOFF;
						sysAlarmRledOFF;
						sysAlarmYledOFF;
					}
					else if(uRegValue==0x0009){	//空车置零
						FlashCfgt.msg.sensorZero[0]=mSystem.sensor[0].fRoll;
						FlashCfgt.msg.sensorZero[1]=mSystem.sensor[1].fRoll;
						FlashCfgt.msg.sensorZero[2]=mSystem.sensor[2].fRoll;
						FlashCfgt.msg.sensorZero[3]=mSystem.sensor[3].fRoll;
						FlashCfgt.msg.sensorZero[4]=mSystem.sensor[4].fRoll;
						FlashCfgt.msg.sensorZero[5]=mSystem.sensor[5].fRoll;
						FlashCfgt.msg.sensorZero[6]=mSystem.sensor[6].fRoll;
						FlashCfgt.msg.sensorZero[7]=mSystem.sensor[7].fRoll;
						FlashCfgt.msg.sensorZero[8]=mSystem.sensor[8].fRoll;
						FlashCfgt.msg.sensorZero[9]=mSystem.sensor[9].fRoll;
						FlashCfgt.msg.sensorZero[10]=mSystem.sensor[10].fRoll;
						FlashCfgt.msg.sensorZero[11]=mSystem.sensor[11].fRoll;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=0x00;//立即存储
					}
					else if(uRegValue==0x000A){	//标定
						selfCalibateFun(mSystem.inputLadenValue);
						lcd_setPage(LCD_PAGE_WORK);
					}
					else if(uRegValue==0x000B){	//确认
						FlashCfgt.msg.sensorZero[0]=mSystem.sensor[0].fRoll;
						FlashCfgt.msg.sensorZero[1]=mSystem.sensor[1].fRoll;
						FlashCfgt.msg.sensorZero[2]=mSystem.sensor[2].fRoll;
						FlashCfgt.msg.sensorZero[3]=mSystem.sensor[3].fRoll;
						FlashCfgt.msg.sensorZero[4]=mSystem.sensor[4].fRoll;
						FlashCfgt.msg.sensorZero[5]=mSystem.sensor[5].fRoll;
						FlashCfgt.msg.sensorZero[6]=mSystem.sensor[6].fRoll;
						FlashCfgt.msg.sensorZero[7]=mSystem.sensor[7].fRoll;
						FlashCfgt.msg.sensorZero[8]=mSystem.sensor[8].fRoll;
						FlashCfgt.msg.sensorZero[9]=mSystem.sensor[9].fRoll;
						FlashCfgt.msg.sensorZero[10]=mSystem.sensor[10].fRoll;
						FlashCfgt.msg.sensorZero[11]=mSystem.sensor[11].fRoll;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=0x00;//立即存储
						lcd_setPage(LCD_PAGE_WORK);
					}
				}
			}break;
			case 0x0601:{	//车皮重量
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.tareWeight!=u32Value){
						FlashCfgt.msg.tareWeight=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0603:{	//额定载重
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.ratedLoadWeight!=u32Value){
						FlashCfgt.msg.ratedLoadWeight=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0605:{	//动车系数
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.carXs!=u32Value){
						FlashCfgt.msg.carXs=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0607:{	//轴荷设定1
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.loadSet1!=u32Value){
						FlashCfgt.msg.loadSet1=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0609:{	//轴荷设定2
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.loadSet2!=u32Value){
						FlashCfgt.msg.loadSet2=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x060B:{	//轴荷设定3
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.loadSet3!=u32Value){
						FlashCfgt.msg.loadSet3=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x060D:{	//报警比例1
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.alarmLevel1!=uRegValue){
						FlashCfgt.msg.alarmLevel1=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x060F:{	//报警比例2
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.alarmLevel2!=uRegValue){
						FlashCfgt.msg.alarmLevel2=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0611:{	//空车锁定
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.lockEn!=uRegValue){
						FlashCfgt.msg.lockEn=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0612:{	//空车锁定阈值
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.lockWeight!=u32Value){
						FlashCfgt.msg.lockWeight=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0614:{	//锁定车皮重量
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.lockTareWeight!=u32Value){
						FlashCfgt.msg.lockTareWeight=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0616:{	//锁定车皮轴1
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.lockTareAxle1!=u32Value){
						FlashCfgt.msg.lockTareAxle1=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0618:{	//锁定车皮轴2
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.lockTareAxle2!=u32Value){
						FlashCfgt.msg.lockTareAxle2=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x061A:{	//锁定车皮轴3
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					if(FlashCfgt.msg.lockTareAxle3!=u32Value){
						FlashCfgt.msg.lockTareAxle3=u32Value;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x061C:{	//弹出菜单
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(uRegValue==1){	//空车置零
						lcd_setPage(LCD_PAGE_SET_VehicleInit);
					}
					else if(uRegValue==2){	//校标功能
						lcd_setPage(LCD_PAGE_SET_Bd);
					}
					else if(uRegValue==3){	//语言
						lcd_setPage(LCD_PAGE_SET_Language);
					}
					else if(uRegValue==4){	//返回
						//do nothing
					}
				}
			}break;
			case 0x061D:{
				if(regNum==2){
					u32Value=BUILD_UINT32(buf[10],buf[9],buf[8],buf[7]);
					mSystem.inputLadenValue=u32Value;
				}
			}break;
			case 0x0710:{	//计算系数1
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.calcXs1!=uRegValue){
						FlashCfgt.msg.calcXs1=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0711:{	//计算系数2
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.calcXs2!=uRegValue){
						FlashCfgt.msg.calcXs2=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0712:{	//计算系数3
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.calcXs3!=uRegValue){
						FlashCfgt.msg.calcXs3=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0713:{	//计算系数4
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.calcXs4!=uRegValue){
						FlashCfgt.msg.calcXs4=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0714:{	//计算系数5
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.calcXs5!=uRegValue){
						FlashCfgt.msg.calcXs5=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0715:{	//计算系数6
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.calcXs6!=uRegValue){
						FlashCfgt.msg.calcXs6=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			case 0x0716:{	//轴数
				if(regNum==1){
					uRegValue=BUILD_UINT16(buf[8],buf[7]);
					if(FlashCfgt.msg.axleNum!=uRegValue){
						FlashCfgt.msg.axleNum=uRegValue;
						mSystem.flag.save=1;
						mSystem.saveDelayTnum=50;
					}
				}
			}break;
			default:break;
		}
	}
	else if((buf[0]==0xAA)&&(buf[1]==0x55)){	//升级协议
		uart_UpdateProc(len,buf);
	}
}



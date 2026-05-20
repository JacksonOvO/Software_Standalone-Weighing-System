#include "common.h"
#include "blb.h"
#include "lcd.h"
#include "main.h"
#include "time.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "ComProc.h"
#include "db_update.h"

void Init_IO(void){
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO|RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOC|RCC_APB2Periph_GPIOD, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	
	sysRunOFF;
	UART1_EN_RX;
	UART3_EN_RX;
	sysAlarmBeepOFF;
	sysAlarmRledOFF;
	sysAlarmYledOFF;
	///
	GPIO_InitStructure.GPIO_Pin = UART1_EN|sysRunled;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = sysAlarmBeep|UART3_EN|sysAlarmYled;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = sysAlarmRled;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOC, &GPIO_InitStructure);
	Delayms(1);
}

void Delayus(u16 i){
	u8 a;
	while(i--){
		for(a=7;a>0;a--);
	}
}

void Delayms(u16 i){
	u16 a;
	while(i--){
		for(a=7199;a>0;a--);
	}
}

void SoftReset(void){
	if(mSystem.flag.reset){
		if(mSystem.resetNum>0){
			mSystem.resetNum--;
		}
		else{
			__set_FAULTMASK(1);
			NVIC_SystemReset();
		}
	}
}

void systemLed(void){
	mSystem.lednum++;
	if(mSystem.lednum>=10){
		mSystem.lednum=0;
		checkUpdataOtime();
	}
	else if(mSystem.lednum>2){
		sysRunOFF;
	}
	else{
		sysRunON;
	}
}

void systemTimeEvent(void){
	if(mSystem.flag.t100ms){
		mSystem.flag.t100ms=0;
		system_savePara();
		lcd_SendProc();
	}
	if(mSystem.flag.t100ms1){
		mSystem.flag.t100ms1=0;
		systemLed();
		SoftReset();
	}
	if(mSystem.flag.t10ms1){
		mSystem.flag.t10ms1=0;

	}
	if(mSystem.flag.t10ms3){
		mSystem.flag.t10ms3=0;
		
	}
}

void Init_Flash(void){
	u16 i=0;
  u32 uAddress=0;
  uAddress=SYSPAR_ADD;
	for(i=0;i<FLASH_PARAMAX;i++){
		FlashCfgt.u32buf[i]=(*(u32*)uAddress);
		uAddress+=4;
	}
	if(FlashCfgt.msg.initflag==SYSPAR_InitFlag){
		
	}
	else{
		for(i=0;i<64;i++){
			FlashCfgt.msg.ip[i]=0;
		}
		FlashCfgt.msg.initflag=SYSPAR_InitFlag;
		///
		FlashCfgt.msg.sensorNum=0x06;
		FlashCfgt.msg.axleNum=defAXLE_3;
		FlashCfgt.msg.gpsEn=0;
		FlashCfgt.msg.tcpEn=1;
		FlashCfgt.msg.canEn=0;
		FlashCfgt.msg.lockEn=1;
		strcpy((char*)FlashCfgt.msg.ip,"81.69.170.146");
		FlashCfgt.msg.port=8816;
		FlashCfgt.msg.zAxleAngle=5;
		FlashCfgt.msg.alarmLevel1=90;
		FlashCfgt.msg.alarmLevel2=100;
		FlashCfgt.msg.carXs=130;//1位小数  就是1.3
		FlashCfgt.msg.tareWeight=15600;
		FlashCfgt.msg.ratedLoadWeight=35000;
		FlashCfgt.msg.loadSet1=9000;
		FlashCfgt.msg.loadSet2=26000;
		FlashCfgt.msg.loadSet3=0;//暂时不适用
		FlashCfgt.msg.calcXs1=0;
		FlashCfgt.msg.calcXs2=0;
		FlashCfgt.msg.calcXs3=0;
		FlashCfgt.msg.calcXs4=0;
		FlashCfgt.msg.calcXs5=0;
		FlashCfgt.msg.calcXs6=0;
		FlashCfgt.msg.lockWeight=15960;
		FlashCfgt.msg.lockTareWeight=15960;
		FlashCfgt.msg.lockTareAxle1=5700;
		FlashCfgt.msg.lockTareAxle2=9280;
		FlashCfgt.msg.lockTareAxle3=0;
		for(i=0;i<12;i++){
			FlashCfgt.msg.sensorZero[i]=0;
		}
		//
		WriteFlashData(SYSPAR_ADD,(u32 *)FlashCfgt.u32buf,FLASH_PARAMAX);
	}
}

void WriteFlashData(u32 uadd,u32 *write,u16 len){
	u16 i=0;
	u32 uAddress=0;
	uAddress=uadd;
	FLASH_Unlock();
	__set_FAULTMASK(1);//
	FLASH_ErasePage(uAddress);
	for(i=0;i<len;i++)
	{
		FLASH_ProgramWord(uAddress,write[i]);
		uAddress+=4;
	}
	FLASH_Lock();
	__set_FAULTMASK(0);//
}

void system_savePara(void){
	if(mSystem.flag.save){
		if(mSystem.saveDelayTnum>0){
			mSystem.saveDelayTnum--;
		}
		else{
			mSystem.flag.save=0;
			WriteFlashData(SYSPAR_ADD,(u32 *)FlashCfgt.u32buf,FLASH_PARAMAX);
		}
	}
}

u16 do_crc16(u8 *Array, u16 Len){
  u16 i,j,uCRC;
  uCRC=0xFFFF;
  if(Len<=0){
    uCRC = 0;
  }
  else{
    Len--;
    for(i=0;i<=Len;i++){
      uCRC=uCRC^(u16)(Array[i]);
      for(j=0;j<=7;j++){
        if((uCRC&1)!=0){
					uCRC=(uCRC>>1)^0xA001;
        }
        else{
          uCRC=uCRC>>1;
        }
      }
    }
  }
  return uCRC;
}


u32 getTimeStamp(u8 *ndextime){
	struct tm tb={0};
	s16 year=ndextime[0]+2000;
	tb.tm_year  = year-1900;  
	tb.tm_mon   = ndextime[1]-1;
	tb.tm_mday  = ndextime[2];
	tb.tm_hour  = ndextime[3]-8;
	tb.tm_min   = ndextime[4];
	tb.tm_sec   = ndextime[5];
	tb.tm_isdst = 1;
	return (mktime(&tb));
}

void getNowTime(u32 utime,u8 *buf){
	u32 tmptime;
	struct tm *p;
	tmptime=utime+28800;
	p=localtime(&tmptime);
	buf[0]=(p->tm_year-100);
	buf[1]=p->tm_mon+1;
	buf[2]=p->tm_mday;
	buf[3]=p->tm_hour;
	buf[4]=p->tm_min;
	buf[5]=p->tm_sec;
}



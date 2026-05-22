#include "db_update.h"
#include "w25qxx.h"
#include "blb.h"
#include "common.h"
#include "main.h"
#include "ebyte.h"
#include "uart.h"

u16 do_fileCrc16(u16 initValue,u8 *Array, u16 Len){
  u16 i,j,uCRC;
  uCRC=initValue;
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

void db_Update_write(u32 addr,u8 *buf,u16 len){
	if((addr&0xfff)==0){
		SPI_FLASH_SectorErase(addr);
	}
	SPI_FLASH_BufferWrite(addr,buf,len);
	dbFlasht.update.otime=0;
}

u8 isMainUpdateSuccess(void){
	u8 ret=0,uReadPktNum=0;
	u16 i=0,ucrc=0xffff;
	u32 ureadCount=0,uAddr=0,tmpcount=0;
	uReadPktNum=dbFlasht.update.tolbytes/4096;
	if(dbFlasht.update.tolbytes%4096){
		uReadPktNum++;
	}
	uAddr=dbIFS_mainCode_sADDR;
	ureadCount=dbFlasht.update.tolbytes;
	for(i=0;i<uReadPktNum;i++){
		if(ureadCount>=4096){
			ureadCount-=4096;
			tmpcount=4096;
		}
		else{
			tmpcount=ureadCount;
		}
		SPI_FLASH_BufferRead(uAddr,(u8*)dbFlasht.commbuf,tmpcount);
		ucrc=do_fileCrc16(ucrc,(u8*)dbFlasht.commbuf,tmpcount);
		if(tmpcount==ureadCount){	//最好一包
			if(ucrc==dbFlasht.update.rxcrc){
				ret=1;
				/// 标志写入到flash
				dbFlasht.update.para.msg.appbytes=dbFlasht.update.tolbytes;
				dbFlasht.update.para.msg.crc=dbFlasht.update.rxcrc;
				dbFlasht.update.para.msg.enterApp=FLASH_PARA_ENTERCOPY;
				WriteFlashData(FLASH_PARA_ADDR,(u32*)dbFlasht.update.para.buf32,8);
				///准备重启设备
				mSystem.flag.reset=1;
				mSystem.resetNum=30;//3s后
			}
		}
		uAddr+=4096;
	}
	return ret;
}

void checkUpdataOtime(void){	//1s
	if(dbFlasht.update.flag.status==1){	//升级主程序
		dbFlasht.update.otime++;
		if(dbFlasht.update.otime>=600){	//10分钟
			dbFlasht.update.otime=0;
			dbFlasht.update.flag.status=0;
			clearUpdataFlag();
			///准备重启设备
			mSystem.flag.reset=1;
			mSystem.resetNum=30;
		}
	}
}

void clearUpdataFlag(void){
	dbFlasht.update.flag.status=0;
	dbFlasht.update.flag.result=0;
	dbFlasht.update.otime=0;
	dbFlasht.update.tolbytes=0;
	dbFlasht.update.nowpkt=0;
	dbFlasht.update.getpkt=0;
	dbFlasht.update.rxcrc=0;
	dbFlasht.update.tolpkt=0;
}

u32 getSPIFlashFirstAddr(u32 addr){
	return ((addr&0xfff)==0) ? (addr) : (addr-(addr&0xfff));
}

//////////////////

void uart_UpdateFrame(u8 cmd,u16 len){
	u8 uSum=0;
	u16 i=0,xlen=0;
	mUART.LCD.txBuf[0]=0xAA;
	mUART.LCD.txBuf[1]=0x55;
	mUART.LCD.txBuf[2]=defUPDATEVersion;
	mUART.LCD.txBuf[3]=cmd;
	mUART.LCD.txBuf[4]=len>>8;
	mUART.LCD.txBuf[5]=len;
	xlen=len+6;
	for(i=2;i<xlen;i++){
		uSum+=mUART.LCD.txBuf[i];
	}
	mUART.LCD.txBuf[xlen]=uSum;
	UART4_SendNdata(xlen+1,(u8*)mUART.LCD.txBuf);
}

void uart_UpdateProc(u16 len,u8 *buf){
	u8 uSum=0,xflag=0,ackCmd=0,*p=0;
	u16 i=0,xlen=0,ackLen=0;
	u32 tmpAddr=0;
	xlen=BUILD_UINT16(buf[5],buf[4]);
	xlen+=6;
	for(i=2;i<xlen;i++){
		uSum+=buf[i];
	}
	if((uSum==buf[xlen])&&(buf[2]==defUPDATEVersion)){
		p=(u8*)&mUART.LCD.txBuf[6];
		switch(buf[3]){
			case 0xE0:{
				if((dbFlasht.update.flag.status==0)&&(mSystem.flag.flashReady)){
					if(buf[defUPDATEOffset+8]==mHARDFLAG){
						dbFlasht.update.flag.status=1;
						dbFlasht.update.flag.result=0;
						dbFlasht.update.nowpkt=0;
						dbFlasht.update.getpkt=0;
						dbFlasht.update.rxoffset=0;
						dbFlasht.update.tolbytes=BUILD_UINT32(buf[defUPDATEOffset+3],buf[defUPDATEOffset+2],buf[defUPDATEOffset+1],buf[defUPDATEOffset]);
						dbFlasht.update.tolpkt=BUILD_UINT16(buf[defUPDATEOffset+5],buf[defUPDATEOffset+4]);
						dbFlasht.update.rxcrc=BUILD_UINT16(buf[defUPDATEOffset+7],buf[defUPDATEOffset+6]);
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
				///
				*p++=xflag;
				ackLen=1;
				ackCmd=0xE0;
			}break;
			case 0xE1:{
				if(dbFlasht.update.flag.status){
					xlen=BUILD_UINT16(buf[5],buf[4]);
					dbFlasht.update.nowpkt=BUILD_UINT16(buf[7],buf[6]);
					if(xlen>2){
						xlen-=2;
						tmpAddr=dbIFS_mainCode_sADDR+(dbFlasht.update.nowpkt<<9);
						db_Update_write(tmpAddr,&buf[8],xlen);
						if((dbFlasht.update.nowpkt+1)>=dbFlasht.update.tolpkt){	///升级完成
							dbFlasht.update.flag.status=0;//停止获取
							if(isMainUpdateSuccess()){	//升级完成 等待设备重启
								*p++=0x02;
								*p++=dbFlasht.update.nowpkt>>8;
								*p++=dbFlasht.update.nowpkt;
							}
							else{	//升级失败
								///清除升级标志
								clearUpdataFlag();
								*p++=0x03;
								*p++=0x00;
								*p++=0x00;
							}
						}
						else{	//正在升级
							*p++=0x01;
							*p++=dbFlasht.update.nowpkt>>8;
							*p++=dbFlasht.update.nowpkt;
						}
					}
					else{
						///
						*p++=0x01;
						*p++=dbFlasht.update.nowpkt>>8;
						*p++=dbFlasht.update.nowpkt;	
					}
				}
				else{
					///
					*p++=0x03;
					*p++=dbFlasht.update.nowpkt>>8;
					*p++=dbFlasht.update.nowpkt;
				}
				ackLen=3;
				ackCmd=0xE1;
			}break;
			default:ackCmd=0;break;
		}
		///
		if(ackCmd>0){
			uart_UpdateFrame(ackCmd,ackLen);
			ackCmd=0;
		}
	}
}


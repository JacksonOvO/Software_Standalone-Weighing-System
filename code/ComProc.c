#include "ComProc.h"
#include "blb.h"
#include "lcd.h"
#include "uart.h"
#include "common.h"
#include "main.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "modbusQ.h"

void uart_RxProcessing(void){
	if(mUART.PRT.flag.rxstop){
    mUART.PRT.flag.rxstop=0;
    if(mUART.PRT.len>2){
			if(strncmp((char*)mUART.PRT.rxBuf,"AT+TEST",7)==0){
				UART5_SendNdata(8,"PRT OK\r\n");
			}
      mUART.PRT.rxBuf[0]=0;
      mUART.PRT.rxBuf[1]=0;
			mUART.PRT.rxBuf[2]=0;
			mUART.PRT.rxBuf[3]=0;
    }
  }
	
	if(mUART.sensor.flag.rxstop){
		mUART.sensor.flag.rxstop=0;
		if(strncmp((char*)mUART.sensor.rxBuf,"AT+TEST",7)==0){
			UART1_SendNdata(11,"Sensor OK\r\n");
		}
		modbus_RxProc(mUART.sensor.len,(u8*)mUART.sensor.rxBuf);
		mUART.sensor.rxBuf[0]=0;
		mUART.sensor.rxBuf[1]=0;
		mUART.sensor.rxBuf[2]=0;
	}
	if(mUART.rs485.flag.rxstop){
		mUART.rs485.flag.rxstop=0;
		if(strncmp((char*)mUART.rs485.rxBuf,"AT+TEST",7)==0){
			UART3_SendNdata(10,"RS485 OK\r\n");
		}
		mUART.rs485.rxBuf[0]=0;
		mUART.rs485.rxBuf[1]=0;
		mUART.rs485.rxBuf[2]=0;
	}
	if(mUART.LCD.flag.rxstop){
		mUART.LCD.flag.rxstop=0;
		lcd_rxParse(mUART.LCD.len,(u8*)mUART.LCD.rxBuf);
		mUART.LCD.rxBuf[0]=0;
		mUART.LCD.rxBuf[1]=0;
		mUART.LCD.rxBuf[2]=0;
	}
}




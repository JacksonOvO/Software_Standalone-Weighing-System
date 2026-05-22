
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C"{
#endif

#include "stm32f10x.h"

#define FlashLockEN 	0
#define defW25QXXEnable		1


#define defSoftVersion		101

//---- 升级相关 ----
#define defUPDATEVersion	1
#define defUPDATEOffset		6

#define dbIFS_mainCode_sADDR		0x40000	//flash 256K的位置保存程序文件
#define dbIFS_mainCode_eADDR		0x80000	//结束地址没有按照实际的来  实际最大只有46K
#define mHARDFLAG		3 //硬件标识

#define FLASH_PARA_ADDR 0x0803F000
#define FLASH_APP_ADDR  0x08008000	//46K

#define FLASH_APP_START_ADDR 	FLASH_APP_ADDR
#define FLASH_APP_END_ADDR 	 (0x0803F000-1)

#define FLASH_PARA_ENTERAPP		0x55AA55AA
#define FLASH_PARA_ENTERCOPY	0x47575566


#define SYSPAR_ADD	0x803FC00
#define SYSPAR_InitFlag	0x3A44


#define defAXLE_2		0
#define defAXLE_3		1
#define defAXLE_4		2
#define defAXLE_6A	3
#define defAXLE_6B	4
		
#define UART1_BaudRate	9600
#define UART2_BaudRate	115200
#define UART3_BaudRate	115200
#define UART4_BaudRate	115200
#define UART5_BaudRate	115200
		
#define UART1_EN		GPIO_Pin_8	//A
#define UART1_EN_TX	GPIOA->BSRR=UART1_EN
#define UART1_EN_RX	GPIOA->BRR=UART1_EN

#define UART3_EN		GPIO_Pin_2	//B
#define UART3_EN_TX	GPIOB->BSRR=UART3_EN
#define UART3_EN_RX	GPIOB->BRR=UART3_EN

#define sysAlarmBeep		GPIO_Pin_1	//B
#define sysAlarmRled		GPIO_Pin_5	//C
#define sysAlarmYled		GPIO_Pin_0	//B
#define sysAlarmBeepON		GPIOB->BRR=sysAlarmBeep
#define sysAlarmBeepOFF		GPIOB->BSRR=sysAlarmBeep
#define sysAlarmRledON		GPIOC->BRR=sysAlarmRled
#define sysAlarmRledOFF		GPIOC->BSRR=sysAlarmRled
#define sysAlarmYledON		GPIOB->BRR=sysAlarmYled
#define sysAlarmYledOFF		GPIOB->BSRR=sysAlarmYled

#define sysRunled		GPIO_Pin_6	//A
#define sysRunON		GPIOA->BRR=sysRunled
#define sysRunOFF		GPIOA->BSRR=sysRunled


////////////////

#define BREAK_UINT32( var, ByteNum ) \
          (u8)((u32)(((var) >>((ByteNum) * 8)) & 0x00FF))

#define BUILD_UINT32(Byte0, Byte1, Byte2, Byte3) \
          ((u32)((u32)((Byte0) & 0x00FF) \
          + ((u32)((Byte1) & 0x00FF) << 8) \
          + ((u32)((Byte2) & 0x00FF) << 16) \
          + ((u32)((Byte3) & 0x00FF) << 24)))

#define BUILD_UINT16(loByte, hiByte) \
          ((u16)(((loByte) & 0x00FF) + (((hiByte) & 0x00FF) << 8)))

#define HI_UINT16(a) (((a) >> 8) & 0xFF)
#define LO_UINT16(a) ((a) & 0xFF)

#define BUILD_UINT8(hiByte, loByte) \
          ((u8)(((loByte) & 0x0F) + (((hiByte) & 0x0F) << 4)))

#define HI_UINT8(a) (((a) >> 4) & 0x0F)
#define LO_UINT8(a) ((a) & 0x0F)

#ifdef __cplusplus
}
#endif

#endif

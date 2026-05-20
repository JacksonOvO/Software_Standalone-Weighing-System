#ifndef UART_H
#define UART_H

#include "stm32f10x.h"

void Init_UART1(void);
void UART1_SendChar(u8 ui);
void UART1_SendNdata(u16 len,u8 *buf);

void Init_UART2(void);
void UART2_SendChar(u8 ui);
void UART2_SendNdata(u16 len,u8 *buf);
void UART2_SendRtuFrame(u8 uSerialNum,u16 uIndex,u16 len,u8 *buf,u8 *id);
void UART2_SendFrame(u8 funcode,u16 len,u8 *buf);

void Init_UART3(void);
void UART3_SendChar(u8 ui);
void UART3_SendNdata(u16 len,u8 *buf);

void Init_UART4(void);
void UART4_SendChar(u8 ui);
void UART4_SendNdata(u16 len,u8 *buf);
void UART4_DMASendData(u16 uLen);

void Init_UART5(void);
void UART5_SendChar(u8 ui);
void UART5_SendNdata(u16 len,u8 *buf);


#endif


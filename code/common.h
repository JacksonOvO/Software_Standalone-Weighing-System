#ifndef COMMON_H
#define COMMON_H

#include "stm32f10x.h"

void Init_IO(void);
void Delayus(u16 i);
void Delayms(u16 i);
void systemTimeEvent(void);


void Init_Flash(void);
void system_savePara(void);
void WriteFlashData(u32 uadd,u32 *write,u16 len);
u16 do_crc16(u8 *Array, u16 Len);
u32 getTimeStamp(u8 *ndextime);
void getNowTime(u32 utime,u8 *buf);

#endif



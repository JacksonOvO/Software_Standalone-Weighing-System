#ifndef __CAN_H_
#define __CAN_H_

#include "stm32f10x.h"

void Init_CAN(void);
void CAN1_SdData(u32 id,u8 len,u8 *buf);
void CANRxProcessing(void);
void CAN_SendFrame(void);
void can_Task(void);
//void addTxmsgToQ(struct tmpCANINFO_Q *msg);

#endif 

#ifndef modbusQ_h
#define modbusQ_h

#include "stm32f10x.h"

#define MDOBUSQ_MAX		50

__packed struct tmpModbusQ_item_t{
	u8 id;
	u8 cmd;
	u16 regAddr;
	u16 regNum;
};

__packed struct tmpMbsQ_Flag_t{
	u16 mbsStop:1;
	u16 busy:1;
};

typedef __packed struct{
	struct tmpMbsQ_Flag_t flag;
	struct tmpModbusQ_item_t qList[MDOBUSQ_MAX];
	struct tmpModbusQ_item_t nItem;
	u16 qfront;
	u16 qrear;
	u16 qMaxLen;
	///
	u8 connErrNum;
	u8 lcdErrNum;
	u16 reqTnum;
	u16 busyTnum;
}mbsInfoQ_t;

extern volatile mbsInfoQ_t mbsInfoQt;

void clearMbs_MessageQ(void);
void setMbs_MessageQ(struct tmpModbusQ_item_t *info);
void getMbs_MessageQ(void);

void modbus_RxProc(u8 len,u8 *buf);
void connErrSet_SensorValue(u8 id);
u8 getSensorErrorInfo(void);

#endif

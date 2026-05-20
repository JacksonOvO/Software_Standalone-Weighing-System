#ifndef EBYTE_H
#define EBYTE_H

#include "stm32f10x.h"

#define ebyte_cmdOffset	18
#define ebyte_appDataOffset	19

__packed struct tmpEbyte_Flag_t{
	u16 busy:1;
	u16 getStauts:1;
	u16 getSocket:1;
	u16 setConfig:1;
	u16 setReload:1;
	u16 imeiOk:1;
	u16 connOk:1;
};

__packed struct tmpEbyteDsc_Flag_t{
	u16 heart:1;
	u16 devReqCoeff:1;
	u16 up_updateResult:1;
};

typedef __packed struct{
	struct tmpEbyte_Flag_t flag;
	struct tmpEbyteDsc_Flag_t dsc;
	struct tmpEbyteDsc_Flag_t tmpdsc;
	///
	u8 reReqCoeffNum;
	u8 reUp_UpdateNum;
	u8 reUp_UpdateOverTnum;
	u16 serialNum;
	u16 busyTnum;
	u16 heartTnum;
	u16 heartBaseTime;
	u16 getEbyteStatusTnum;
	u16 reReqOverTnum;
	u16 noDataTnum;
}ebyteInfo_t;

extern volatile ebyteInfo_t ebyteInfot;

u16 ebyte_cloudFrame(u8 len,u8 cmd);
void ebyte_cloudSendProc(void);
void checkEbyteOverTime(void);

#endif

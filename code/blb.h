#ifndef BLB_H
#define BLB_H

#include "stm32f10x.h"

extern u16 T2_Time10msNum1;
extern u16 T2_Time10msNum2;
extern u16 T2_Time10msNum3;
extern u16 T2_Time10msNum4;
extern u16 T2_Time10msNum5;

#define defSYS_SENSORMAX	12

__packed struct tmpSysFlag_t
{
	u16 t1ms:1;
	u16 t10ms:1;
	u16 t10ms1:1;
	u16 t10ms2:1;
	u16 t10ms3:1;
	u16 t10ms4:1;
	u16 t10ms5:1;
	u16 t10ms6:1;
	u16 t10ms7:1;
	u16 t10ms8:1;
	u16 t10ms9:1;
	u16 t100ms:1;
	u16 t100ms1:1;
	u16 save:1;
	u16 gsmdebug:1;
	u16 debugen:1;
	u16 reset:1;
	u16 flashReady:1;
	u16 alarmLed:2;		//用来控制显示屏总重的字体颜色
	u16 alarmFront:1;	//用来控制前轴字体颜色
	u16 alarmRear:1;	//用来控制后轴字体颜色
};

__packed struct tmpSensor_t{
	s16 Roll;		//滚转角	val/32768*180
	s16 Pitch;	//俯仰角	val/32768*180
	s16 Yaw;		//航向角	val/32768*180
	s16 temp;		//温度    val/100
	s16 GX;
	s16 AX;
	s32 fRoll;
	s32 fRoll_Calibrate;//这个是加上zero后的值
	u8 connErr;
	u8 connNum;
};

typedef __packed struct{
	struct tmpSysFlag_t flag;
	struct tmpSensor_t sensor[defSYS_SENSORMAX];//最大支持15个传感器接入
	float fhValue[6];
	u8 lednum;
	u8 t1sNum;
	u8 resetNum;
	u8 imei[16];
	u8 iccid[21];
	u16 saveDelayTnum;
	u32 timeStamp;
	u8 timebuf[6];
	u8 timebcd[6];
	u8 ipcheckNum;
	u8 alarmCheckNum;
	u8 alarms;
	u8 alarm1tnum;
	u8 alarm2tnum;
	u8 fAlarm1tnum;
	u8 fAlarm2tnum;
	u8 rAlarm1tnum;
	u8 rAlarm2tnum;
	u8 manuLed;
	u8 zAngleNum;
	s32 inputLadenValue;
	s32 lastZangle;
	s32 initZangle;
	s32 loadWeight;//净重
	s32 loadForntWeight;//前轴重
	s32 loadRearWeight;//后轴重
	s32 forntAxleWeight;//前轴重
	s32 rearAxleWeight;//后轴重
	s32 gvwWeight;//总重
}mSystem_t;

extern volatile mSystem_t mSystem;


typedef __packed struct{
  __packed struct{
		__packed struct{
			u16 rxstart:1;
			u16 rxstop:1;
			u16 ledtx:1;
			u16 ledrx:1;
    }flag;
    u8 data;
    u8 len;
    u8 rxotime;
		u8 txBuf[200];
    u8 rxBuf[200];
    u8 delayTnum;
  }sensor;
	__packed struct{
		__packed struct{
			u16 rxstart:1;
			u16 rxstop:1;
			u16 ledtx:1;
			u16 ledrx:1;
    }flag;
    u8 data;
    u8 len;
    u8 rxotime;
		u8 txBuf[200];
    u8 rxBuf[1024];
    u8 delayTnum;
  }rs485;
	__packed struct{
		__packed struct{
			u16 rxstart:1;
			u16 rxstop:1;
			u16 ledtx:1;
			u16 ledrx:1;
    }flag;
    u8 data;
		u16 len;
		u16 templen;
		u16 RevOffset;
		u16 ProcOffset;
		u8 RevBaseFlag;
		u8 ProcFlag;
		u8 rxotime;//接收超时
		u16 comerrtime;
		u8 txBuf[256];
    u8 rxBuf[1024];
  }LCD;//uart4
	__packed struct{
		__packed struct{
			u16 rxstart:1;
			u16 rxstop:1;
			u16 ledtx:1;
			u16 ledrx:1;
    }flag;
    u8 data;
		u16 len;
		u16 templen;
		u16 RevOffset;
		u16 ProcOffset;
		u8 RevBaseFlag;
		u8 ProcFlag;
		u8 rxotime;//接收超时
		u16 comerrtime;
		u8 txBuf[256];
    u8 rxBuf[1024];
  }PRT;//uart5
}mUART_t;

extern volatile mUART_t mUART;

typedef __packed union{
	float fval;
	u8 buf[4];
	u32 u32val;
}mFloat_u;

#define FLASH_PARAMAX		128

typedef __packed union{
  __packed struct{
    u16 initflag;
		u8 axleNum;//车辆轴数  2\3\4\6A\6B
    u8 sensorNum;//传感器数量
		u8 gpsEn;
		u8 tcpEn;
		u8 canEn;
		u8 lockEn;//锁定功能
		u8 ip[64];
		u16 port;
		u16 heartTime;
		u8 zAxleAngle;//动车补偿时 用到的z轴角度阈值
		u8 alarmLevel1;//百分比
		u8 alarmLevel2;//百分比
		s16 carXs;//动车系数
		s32 tareWeight;//皮重
		s32 ratedLoadWeight;//额定载重
		s32 loadSet1;
		s32 loadSet2;
		s32 loadSet3;
		s16 calcXs1;//前轴系数K1
		s16 calcXs2;//后轴系数K2
		s16 calcXs3;//后轴系数K2
		s16 calcXs4;//后轴系数K2
		s16 calcXs5;//后轴系数K2
		s16 calcXs6;//后轴系数K2
		s32 lockWeight;//锁定值  锁定功能开启后 超过这个值 就正常显示重量  如果不超过  就显示lockTareWeight值
		s32 lockTareWeight;//锁定 车皮重量
		s32 lockTareAxle1;
		s32 lockTareAxle2;
		s32 lockTareAxle3;
		s32 sensorZero[12];
  }msg;
  u8 buf[FLASH_PARAMAX<<2];
	u32 u32buf[FLASH_PARAMAX];
}FlashCfg_T;

extern volatile FlashCfg_T FlashCfgt;

////
__packed struct tmpDB_UpdateFlag_t{
	u16 status:2;           
	u16 result:2;
	u16 busy:1;
};

__packed union tmpDB_UpdatePara_u{
	__packed struct{
		u32 enterApp;
		u32 appbytes;
		u32 crc;
		u32 res;
	}msg;
	u32 buf32[8];
};


__packed struct tmpDB_Update_t{
	struct tmpDB_UpdateFlag_t flag;
	union tmpDB_UpdatePara_u para;
	u16 busyTnum;
	u16 otime;
	u16 tolpkt;
	u16 nowpkt;
	u16 getpkt;
	u16 lastpkt;
	u16 rxoffset;
	u32 tolbytes;
	u32 rxcrc;
};


typedef __packed struct{
	struct tmpDB_Update_t update;
	u8 commbuf[4096];
}dbFlash_t;

extern volatile dbFlash_t dbFlasht;

///lcd
__packed struct tmpLCDFlag_t{
	u16 update:1;
	u16 statusIcon:1;
};

typedef __packed struct{
	struct tmpLCDFlag_t flag;
	u8 txbuf[128];
	u8 t10msNum;
	u8 timeNum;
	///
	u8 keyPage;//当前页
	u8 keyTolPage;//总页数
	u16 pageIdx;
	u16 pagelastIdx;
}lcdInfo_t;

extern volatile lcdInfo_t lcdInfot;


#endif



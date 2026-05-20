#ifndef centerWeight_h
#define centerWeight_h

#include "stm32f10x.h"

s32 get_sysCenterWeight(void);
void calc_SystemWeight(void);
void getZAxleValue(s32 gvwWeight,s16 Zvalue);
void selfCalibateFun(s32 iValue);


#endif

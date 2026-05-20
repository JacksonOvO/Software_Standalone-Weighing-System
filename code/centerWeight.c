#include "centerWeight.h"
#include "blb.h"
#include "main.h"

u8 carSportXsFlag=0;

void getZAxleValue(s32 gvwWeight,s16 Zvalue){
	u8 Zflag=0;
	float fval=0.0f;
	s32 loadWeight=0;//额定净重
	s32 loadSetValue=0,Zangle=0,ZdifVlaue=0;
	///计算2次Z轴的角度
	fval=5.49316f*Zvalue;
	Zangle=fval;
	if(mSystem.lastZangle>Zangle){
		ZdifVlaue=mSystem.lastZangle-Zangle;
	}
	else{
		ZdifVlaue=Zangle-mSystem.lastZangle;
	}
	if(ZdifVlaue<500){	//连续多次小于0.5度 取一次初始值
		mSystem.zAngleNum++;
		if(mSystem.zAngleNum>=5){
			mSystem.zAngleNum=5;
			mSystem.initZangle=Zangle;
		}
	}
	else{
		mSystem.zAngleNum=0;
	}
	mSystem.lastZangle=Zangle;
	////
	if(mSystem.initZangle>Zangle){
		ZdifVlaue=mSystem.initZangle-Zangle;
	}
	else{
		ZdifVlaue=Zangle-mSystem.initZangle;
	}
	if(ZdifVlaue>=5000){	//大于5度
		Zflag=1;
	}
	///
	if(FlashCfgt.msg.ratedLoadWeight>FlashCfgt.msg.tareWeight){
		loadWeight=FlashCfgt.msg.ratedLoadWeight-FlashCfgt.msg.tareWeight;
		loadSetValue=30*loadWeight/100;
		if((gvwWeight>loadSetValue)&&(Zflag==1)){	//大于30% 并且Z轴角度变化大于5
			carSportXsFlag=2;
		}
	}
}

float getCarSportXs(float fval){
	float carxs=1.0f,loadSetValue=0.0f;
	s32 loadWeight=0;//额定净重
	if(FlashCfgt.msg.ratedLoadWeight>FlashCfgt.msg.tareWeight){
		loadWeight=FlashCfgt.msg.ratedLoadWeight-FlashCfgt.msg.tareWeight;
		loadSetValue=0.3f*loadWeight;
		if(fval<loadSetValue){	//低于30%启动补偿
			carSportXsFlag=1;
		}
	}
	if(carSportXsFlag==1){
		carxs=0.01*FlashCfgt.msg.carXs;
	}
	else{
		carxs=1.0f;
	}
	return carxs;
}

s32 get_sysCenterWeight(void){
	u8 i=0;
	float carXs=0.0f,tmpfWeight=0.0f;
	float fweight[6]={0.0f,0.0f,0.0f,0.0f,0.0f,0.0f};
	s32 tmpWeight=0,tmpHvalue=0;
	///
	//算出6轴对应的净重
	tmpHvalue=mSystem.sensor[0].fRoll_Calibrate+mSystem.sensor[1].fRoll_Calibrate;
	fweight[0]=0.001f*tmpHvalue;
	mSystem.fhValue[0]=fweight[0];
	fweight[0]*=FlashCfgt.msg.calcXs1;
	
	tmpHvalue=mSystem.sensor[2].fRoll_Calibrate+mSystem.sensor[3].fRoll_Calibrate;
	fweight[1]=0.001f*tmpHvalue;
	mSystem.fhValue[1]=fweight[1];
	fweight[1]*=FlashCfgt.msg.calcXs2;
	
	tmpHvalue=mSystem.sensor[4].fRoll_Calibrate+mSystem.sensor[5].fRoll_Calibrate;
	fweight[2]=0.001f*tmpHvalue;
	mSystem.fhValue[2]=fweight[2];
	fweight[2]*=FlashCfgt.msg.calcXs3;
	
	tmpHvalue=mSystem.sensor[6].fRoll_Calibrate+mSystem.sensor[7].fRoll_Calibrate;
	fweight[3]=0.001f*tmpHvalue;
	mSystem.fhValue[3]=fweight[3];
	fweight[3]*=FlashCfgt.msg.calcXs4;
	
	tmpHvalue=mSystem.sensor[8].fRoll_Calibrate+mSystem.sensor[9].fRoll_Calibrate;
	fweight[4]=0.001f*tmpHvalue;
	mSystem.fhValue[4]=fweight[4];
	fweight[4]*=FlashCfgt.msg.calcXs5;
	
	tmpHvalue=mSystem.sensor[10].fRoll_Calibrate+mSystem.sensor[11].fRoll_Calibrate;
	fweight[5]=0.001f*tmpHvalue;
	mSystem.fhValue[5]=fweight[5];
	fweight[5]*=FlashCfgt.msg.calcXs6;
	///
	switch(FlashCfgt.msg.axleNum){
		case defAXLE_2:{
			///净重
			tmpfWeight=0.0f;
			for(i=0;i<2;i++){
				tmpfWeight+=fweight[i];
			}
			///获取动车系数
			carXs=getCarSportXs(tmpfWeight);
			///算前轴净重
			tmpfWeight=fweight[0]*carXs;
			mSystem.loadForntWeight=tmpfWeight;
			///算后轴净重
			tmpfWeight=fweight[1]*carXs;
			mSystem.loadRearWeight=tmpfWeight;
		}break;
		case defAXLE_4:{
			///净重
			tmpfWeight=0.0f;
			for(i=0;i<4;i++){
				tmpfWeight+=fweight[i];
			}
			///获取动车系数
			carXs=getCarSportXs(tmpfWeight);
			///算前轴净重
			tmpfWeight=(fweight[0]+fweight[1])*carXs;
			mSystem.loadForntWeight=tmpfWeight;
			///算后轴净重
			tmpfWeight=(fweight[2]+fweight[3])*carXs;
			mSystem.loadRearWeight=tmpfWeight;
		}break;
		case defAXLE_6A:{
			///净重
			tmpfWeight=0.0f;
			for(i=0;i<5;i++){
				tmpfWeight+=fweight[i];
			}
			///获取动车系数
			carXs=getCarSportXs(tmpfWeight);
			///算前轴净重
			tmpfWeight=(fweight[0]+fweight[1])*carXs;
			mSystem.loadForntWeight=tmpfWeight;
			///算后轴净重
			tmpfWeight=(fweight[2]+fweight[3]+fweight[4])*carXs;
			mSystem.loadRearWeight=tmpfWeight;
		}break;
		case defAXLE_6B:{
			///净重
			tmpfWeight=0.0f;
			for(i=0;i<6;i++){
				tmpfWeight+=fweight[i];
			}
			///获取动车系数
			carXs=getCarSportXs(tmpfWeight);
			///算前轴净重
			tmpfWeight=(fweight[0]+fweight[1])*carXs;
			mSystem.loadForntWeight=tmpfWeight;
			///算后轴净重
			tmpfWeight=(fweight[2]+fweight[3]+fweight[4]+fweight[5])*carXs;
			mSystem.loadRearWeight=tmpfWeight;
		}break;
		default:{	//默认3轴
			///净重
			tmpfWeight=0.0f;
			for(i=0;i<3;i++){
				tmpfWeight+=fweight[i];
			}
			///获取动车系数
			carXs=getCarSportXs(tmpfWeight);
			///算前轴净重
			tmpfWeight=fweight[0]*carXs;
			mSystem.loadForntWeight=tmpfWeight;
			///算后轴净重
			tmpfWeight=(fweight[1]+fweight[2])*carXs;
			mSystem.loadRearWeight=tmpfWeight;
		}break;
	}
	///计算结束 返回净重
	///算总净重
	tmpWeight=mSystem.loadForntWeight+mSystem.loadRearWeight;
	return tmpWeight;
}

void calc_SystemWeight(void){
	s32 tmpval=0;
	s32 setAlarmValue1=0,setAlarmValue2=0,setAlarmHalfValue=0;
	mSystem.loadWeight=get_sysCenterWeight();
	///净重很小时 直接显示0
	if(mSystem.loadWeight<50)mSystem.loadWeight=0;
	if(mSystem.loadForntWeight<50)mSystem.loadForntWeight=0;
	if(mSystem.loadRearWeight<50)mSystem.loadRearWeight=0;
	///
	mSystem.forntAxleWeight=mSystem.loadForntWeight+FlashCfgt.msg.lockTareAxle1;
	mSystem.rearAxleWeight=mSystem.loadRearWeight+FlashCfgt.msg.lockTareAxle2;
	///判断空车锁定功能
	if((FlashCfgt.msg.lockEn==0)&&(mSystem.gvwWeight<=FlashCfgt.msg.lockWeight)){
		mSystem.forntAxleWeight=FlashCfgt.msg.lockTareAxle1;
		mSystem.rearAxleWeight=FlashCfgt.msg.lockTareAxle2;
		mSystem.loadWeight=0;
	}
	else{	//实际皮重与锁定皮重的差值，实际计算时 补给后桥
		if(FlashCfgt.msg.tareWeight>FlashCfgt.msg.lockTareWeight){
			tmpval=FlashCfgt.msg.tareWeight-FlashCfgt.msg.lockTareWeight;
			mSystem.rearAxleWeight=mSystem.rearAxleWeight+tmpval;
		}
	}
	mSystem.gvwWeight=mSystem.forntAxleWeight+mSystem.rearAxleWeight;
	///报警判断
	setAlarmValue1=FlashCfgt.msg.alarmLevel1*FlashCfgt.msg.ratedLoadWeight/100;
	setAlarmValue2=FlashCfgt.msg.alarmLevel2*FlashCfgt.msg.ratedLoadWeight/100;
	setAlarmHalfValue=50*FlashCfgt.msg.ratedLoadWeight/100;
	//如果手动测试的话 先忽略报警
	if(mSystem.manuLed==1){
		sysAlarmRledON;
	}
	else if(mSystem.manuLed==2){
		sysAlarmYledON;
	}
	else if(mSystem.manuLed==3){
		sysAlarmBeepON;
	}
	else{	//没有手动测试
		switch(mSystem.alarms){
			case 0:{	//正常
				if(mSystem.gvwWeight>=setAlarmValue2){
					mSystem.alarm1tnum++;
					mSystem.alarm2tnum=0;
					if(mSystem.alarm1tnum>=10){
						mSystem.alarm1tnum=10;
						mSystem.alarms=2;
					}
				}
				else if(mSystem.gvwWeight>=setAlarmValue1){
					mSystem.alarm1tnum=0;
					mSystem.alarm2tnum++;
					if(mSystem.alarm2tnum>=10){
						mSystem.alarm2tnum=10;
						mSystem.alarms=1;
					}
				}
				else{
					mSystem.alarm1tnum=0;
					mSystem.alarm2tnum=0;
				}
				sysAlarmBeepOFF;
				sysAlarmRledOFF;
				sysAlarmYledOFF;
				mSystem.flag.alarmLed=0;
			}break;
			case 1:{	//黄灯
				if(carSportXsFlag==2){	//动车
					carSportXsFlag=0;
					mSystem.alarms=3;
				}
				if(mSystem.gvwWeight>=setAlarmValue2){	//如果继续装货 可能触发该条件
					mSystem.alarm1tnum++;
					mSystem.alarm2tnum=0;
					if(mSystem.alarm1tnum>=10){
						mSystem.alarm1tnum=10;
						mSystem.alarms=2;
					}
				}
				else{
					mSystem.alarm1tnum=0;
					mSystem.alarm2tnum=0;
				}
				sysAlarmBeepON;
				sysAlarmRledOFF;
				sysAlarmYledON;
				mSystem.flag.alarmLed=2;
			}break;
			case 2:{	//红灯
				if(mSystem.gvwWeight<=setAlarmHalfValue){
					mSystem.alarms=0;
				}
				sysAlarmBeepON;
				sysAlarmRledON;
				sysAlarmYledOFF;
				mSystem.flag.alarmLed=1;
			}break;
			case 3:{	//黄灯亮并且动车了 黄灯要灭 之后就是这个状态  等待卸货
				if(mSystem.gvwWeight<=setAlarmHalfValue){
					mSystem.alarms=0;
				}
				sysAlarmBeepOFF;
				sysAlarmRledOFF;
				sysAlarmYledOFF;
				mSystem.flag.alarmLed=0;
			}break;
			default:break;
		}
		///前轴
		if(mSystem.forntAxleWeight>FlashCfgt.msg.loadSet1){
			mSystem.fAlarm1tnum++;
			mSystem.fAlarm2tnum=0;
			if(mSystem.fAlarm1tnum>=10){
				mSystem.fAlarm1tnum=10;
				mSystem.flag.alarmFront=1;
			}
		}
		else{
			mSystem.fAlarm2tnum++;
			mSystem.fAlarm1tnum=0;
			if(mSystem.fAlarm2tnum>=10){
				mSystem.fAlarm2tnum=10;
				mSystem.flag.alarmFront=0;
			}
		}
		///后轴
		if(mSystem.rearAxleWeight>FlashCfgt.msg.loadSet2){
			mSystem.rAlarm1tnum++;
			mSystem.rAlarm2tnum=0;
			if(mSystem.rAlarm1tnum>=10){
				mSystem.rAlarm1tnum=10;
				mSystem.flag.alarmRear=1;
			}
		}
		else{
			mSystem.rAlarm2tnum++;
			mSystem.rAlarm1tnum=0;
			if(mSystem.rAlarm2tnum>=10){
				mSystem.rAlarm2tnum=10;
				mSystem.flag.alarmRear=0;
			}
		}
	}
}

void selfCalibateFun(s32 iValue){
	s32 tmpVlaue=0,frontLoadWeight=0,rearLoadWeight=0;
	float fFrontLoadWeight=0.0f,fRearHvalue=0.0f,ftmp=0.0f;
	if(iValue>=FlashCfgt.msg.tareWeight){
		tmpVlaue=iValue-FlashCfgt.msg.tareWeight;//等到的是净重
		switch(FlashCfgt.msg.axleNum){
			case defAXLE_2:{
				fFrontLoadWeight=mSystem.fhValue[0]*FlashCfgt.msg.calcXs1;
				frontLoadWeight=fFrontLoadWeight;
				if(tmpVlaue>frontLoadWeight){
					rearLoadWeight=tmpVlaue-frontLoadWeight;//后轴净重
					fRearHvalue=mSystem.fhValue[1];
					ftmp=(float)rearLoadWeight/fRearHvalue;
					FlashCfgt.msg.calcXs2=ftmp;
					FlashCfgt.msg.calcXs3=FlashCfgt.msg.calcXs2;
				}
			}break;
			case defAXLE_4:{
				fFrontLoadWeight=(mSystem.fhValue[0]*FlashCfgt.msg.calcXs1+mSystem.fhValue[1]*FlashCfgt.msg.calcXs2);
				frontLoadWeight=fFrontLoadWeight;
				if(tmpVlaue>frontLoadWeight){
					rearLoadWeight=tmpVlaue-frontLoadWeight;//后轴净重
					fRearHvalue=mSystem.fhValue[2]+mSystem.fhValue[3];
					ftmp=(float)rearLoadWeight/fRearHvalue;
					FlashCfgt.msg.calcXs3=ftmp;
					FlashCfgt.msg.calcXs4=FlashCfgt.msg.calcXs3;
				}
			}break;
			case defAXLE_6A:{
				
			}break;
			case defAXLE_6B:{
				
			}break;
			default:{	//默认3轴
				fFrontLoadWeight=mSystem.fhValue[0]*FlashCfgt.msg.calcXs1;
				frontLoadWeight=fFrontLoadWeight;
				if(tmpVlaue>frontLoadWeight){
					rearLoadWeight=tmpVlaue-frontLoadWeight;//后轴净重
					fRearHvalue=mSystem.fhValue[1]+mSystem.fhValue[2];
					ftmp=(float)rearLoadWeight/fRearHvalue;
					FlashCfgt.msg.calcXs2=ftmp;
					FlashCfgt.msg.calcXs3=FlashCfgt.msg.calcXs2;
				}
			}
		}
	}
}

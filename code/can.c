#include "can.h"
#include "blb.h"
#include "common.h"

void Init_CAN(void){
	GPIO_InitTypeDef GPIO_InitStructure;
	CAN_InitTypeDef CAN_InitStructure;
	NVIC_InitTypeDef   NVIC_InitStructure;
	CAN_FilterInitTypeDef CAN_FilterInitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1,ENABLE);		//使能APB1外设对应的CAN时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_AFIO,ENABLE);  //使能APB2外设对应的GPIOA时钟及复用
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12; 			   //配置CAN对应发送端
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; 
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11; 			   //配置CAN对应接收端
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; 
	GPIO_Init(GPIOA,&GPIO_InitStructure);

	NVIC_InitStructure.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	CAN_DeInit(CAN1);
	CAN_StructInit(&CAN_InitStructure);		
	CAN_InitStructure.CAN_TTCM = DISABLE; 	//时间触发通讯模式 失能
	CAN_InitStructure.CAN_ABOM = DISABLE; 	//自动离线管理 失能
	CAN_InitStructure.CAN_AWUM = DISABLE; 	//自动唤醒模式 失能
	CAN_InitStructure.CAN_NART = ENABLE; 	//启用自动重传功能
	CAN_InitStructure.CAN_RFLM = DISABLE; 	//接收FIFO锁定模式 失能
	CAN_InitStructure.CAN_TXFP = DISABLE; 	//发送FIFO优先级 失能
	CAN_InitStructure.CAN_Mode = CAN_Mode_Normal;	 //使用正常模式 CAN_Mode_LoopBack CAN_Mode_Normal
	/* Baudrate = ? 
		 BaudRate = APB1CLK/BRP*(1+BS1+BS2)
		 36M/(4*(1+9+8))=0.5  --->  500K
		 36M/(36*(1+6+1))=0.125  --->  125K
		 36M/(18*(1+6+1))=0.25  --->  250K
		 36M/(225*(1+6+1))=0.02  --->  20K
	*/
	CAN_InitStructure.CAN_Prescaler = 36;			 //一个时间单位的长度为1
	CAN_InitStructure.CAN_SJW  = CAN_SJW_1tq;	 //重新同步跳跃宽度1个时间单位
	CAN_InitStructure.CAN_BS1 = CAN_BS1_6tq; 	 //时间段1为4个时间单位
	CAN_InitStructure.CAN_BS2 = CAN_BS2_1tq; 	 //时间段2为3个时间单位
	CAN_Init(CAN1,&CAN_InitStructure);
	/* CAN filter init */
	CAN_FilterInitStructure.CAN_FilterNumber = 0;  			//选择过滤器0
	CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask; //标示符屏蔽模式
	CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit; //过滤器位宽为32
	CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000; 	 //	标示符高段位地址
	CAN_FilterInitStructure.CAN_FilterIdLow = 0x0000; 	  //过滤器标示符低段位地址
	CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000; //过滤器屏蔽标示符高段位地址
	CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x0000; 	//过滤器屏蔽标示符低段位地址
	CAN_FilterInitStructure.CAN_FilterFIFOAssignment = 0; //指向所选过滤器的过滤器为FIFO0
	CAN_FilterInitStructure.CAN_FilterActivation = ENABLE; 	//使能过滤器
	CAN_FilterInit(&CAN_FilterInitStructure);

	CAN_ITConfig(CAN1,CAN_IT_FMP0,ENABLE);
}

void CAN_SendFrame(void){
//	u16 i=0;
//	u8 mbox;
//	CanTxMsg TxMsg;
//	union tmpCANExID_u idf;
//	if(canINFOt.txfront!=canINFOt.txrear){
//		if(canINFOt.flag.busy==0){
//			canINFOt.flag.busy=1;
//			canINFOt.delayNum=0;
//			//---
//			TxMsg.IDE=CAN_ID_EXT;
//			TxMsg.RTR=CAN_RTR_DATA;
//			TxMsg.StdId=0;
//			TxMsg.ExtId=0x00;
//			
//			TxMsg.DLC=8;
//			for(i=0;i<TxMsg.DLC;i++){
//				TxMsg.Data[i]=i;
//			}
//			mbox=CAN_Transmit(CAN1,&TxMsg);
//			while((CAN_TransmitStatus(CAN1, mbox)==CAN_TxStatus_Failed)&&(i<0XFFF)){
//				i++;
//			}
//			if(i>=0XFFF){
//				
//			}
//			else{
//				
//			}
//		}
//		else{
//			
//		}
//	}
//	else{
//		
//	}
}

//将要发送的数据 添加到发送队列中去
//void addTxmsgToQ(struct tmpCANINFO_Q *msg){
//	u8 i=0;
//	if(canINFOt.txfront==((canINFOt.txrear+1)%CANMSG_TXQnumMAX)){
//		//队列满了  删除第一个
//		canINFOt.txfront=(canINFOt.txfront+1)%CANMSG_TXQnumMAX;
//	}
//	canINFOt.txQmsg[canINFOt.txrear].idf.ID=msg->idf.ID;
//	canINFOt.txQmsg[canINFOt.txrear].len=msg->len;
//	for(i=0;i<msg->len;i++){
//		canINFOt.txQmsg[canINFOt.txrear].dat[i]=msg->dat[i];
//	}
//	canINFOt.txrear=(canINFOt.txrear+1)%CANMSG_TXQnumMAX;
//}


//void canDatProc(union tmpCANExID_u idf,u8 len,u8 *buf){
//	
//}

void CANRxProcessing(void){
	
}

void USB_LP_CAN1_RX0_IRQHandler(void){
//  u8 i=0;
//	union tmpCANExID_u canExId;
	CanRxMsg uRxMsg;
	CAN_Receive(CAN1,CAN_FIFO0,&uRxMsg);
	CAN_FIFORelease(CAN1,CAN_FIFO0);
//	canExId.ID=uRxMsg.ExtId;
//	if(canINFOt.rxfront==((canINFOt.rxrear+1)%CANMSG_RXQnumMAX))
//	{	//队列满了  删除第一个
//		canINFOt.rxfront=(canINFOt.rxfront+1)%CANMSG_RXQnumMAX;
//	}
//	canINFOt.rxQmsg[canINFOt.rxrear].idf.ID=canExId.ID;
//	canINFOt.rxQmsg[canINFOt.rxrear].len=uRxMsg.DLC;
//	for(i=0;i<uRxMsg.DLC;i++){
//		canINFOt.rxQmsg[canINFOt.rxrear].dat[i]=uRxMsg.Data[i];
//	}
//	canINFOt.rxrear=(canINFOt.rxrear+1)%CANMSG_RXQnumMAX;
}

void canRxOtimeProc(void){	//1s
	
}

void can_Test(void){
	u8 i=0,mbox=0;
	u16 txOverTime=0;
	CanTxMsg TxMsg;
	TxMsg.IDE=CAN_ID_EXT;
	TxMsg.RTR=CAN_RTR_DATA;
	TxMsg.StdId=0;
	TxMsg.ExtId=0x01230567;
	
	TxMsg.DLC=8;
	for(i=0;i<TxMsg.DLC;i++){
		TxMsg.Data[i]=i;
	}
	mbox=CAN_Transmit(CAN1,&TxMsg);
	while((CAN_TransmitStatus(CAN1, mbox)==CAN_TxStatus_Failed)&&(txOverTime<0XFFF)){
		txOverTime++;
	}
}

u8 can_t10ms=0;

void can_Task(void){
	if(mSystem.flag.t10ms4==0)return;
	mSystem.flag.t10ms4=0;
	///
	can_t10ms++;
	if(can_t10ms>=100){
		can_t10ms=0;
		can_Test();
	}
}


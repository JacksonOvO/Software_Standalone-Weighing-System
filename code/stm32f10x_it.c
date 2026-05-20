
#include "stm32f10x_it.h"
#include "ComProc.h"
#include "blb.h"

u8 sysTick1msCount=0;

void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */


/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */

u8 system_t100mscount=0;
void system_10msEvent(void){
	T2_Time10msNum2++;
	if(T2_Time10msNum2>=10){
		T2_Time10msNum2=0;
		mSystem.flag.t100ms=1;
		system_t100mscount++;
		if(system_t100mscount>=10){
			system_t100mscount=0;
			mSystem.timeStamp++;
		}
	}
	T2_Time10msNum1++;
	if(T2_Time10msNum1>=10){
		T2_Time10msNum1=0;
		mSystem.flag.t100ms1=1;
	}
	///
	if(mUART.LCD.flag.rxstart){
		mUART.LCD.rxotime++;
		if(mUART.LCD.rxotime>=3){
			mUART.LCD.rxotime=0;
			mUART.LCD.flag.rxstart=0;
			mUART.LCD.flag.rxstop=1;
		}
	}
	if(mUART.rs485.flag.rxstart){
		mUART.rs485.rxotime++;
		if(mUART.rs485.rxotime>=3){
			mUART.rs485.rxotime=0;
			mUART.rs485.flag.rxstart=0;
			mUART.rs485.flag.rxstop=1;
		}
	}
	if(mUART.PRT.flag.rxstart){
		mUART.PRT.rxotime++;
		if(mUART.PRT.rxotime>=3){
			mUART.PRT.rxotime=0;
			mUART.PRT.flag.rxstart=0;
			mUART.PRT.flag.rxstop=1;
		}
	}
	if(mUART.sensor.flag.rxstart){
		mUART.sensor.rxotime++;
		if(mUART.sensor.rxotime>=3){
			mUART.sensor.rxotime=0;
			mUART.sensor.flag.rxstart=0;
			mUART.sensor.flag.rxstop=1;
		}
	}
}

void SysTick_Handler(void)
{
	sysTick1msCount++;
	if(sysTick1msCount==1)mSystem.flag.t10ms1=1;
	else if(sysTick1msCount==2)mSystem.flag.t10ms2=1;
	else if(sysTick1msCount==3)mSystem.flag.t10ms3=1;
	else if(sysTick1msCount==4)mSystem.flag.t10ms4=1;
	else if(sysTick1msCount==5)mSystem.flag.t10ms5=1;
	else if(sysTick1msCount==6)mSystem.flag.t10ms6=1;
	else if(sysTick1msCount==7)mSystem.flag.t10ms7=1;
	else if(sysTick1msCount==8)mSystem.flag.t10ms8=1;
	else if(sysTick1msCount==9)mSystem.flag.t10ms9=1;
	else if(sysTick1msCount>=10){
		sysTick1msCount=0;
		mSystem.flag.t10ms=1;
		system_10msEvent();
	}
}

void TIM2_IRQHandler(void){
	if(TIM_GetITStatus(TIM2,TIM_IT_Update != RESET)){
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
		
	}
}


void TIM5_IRQHandler(void)
{
	
}
void TIM6_IRQHandler(void)
{
}

void USART1_IRQHandler(void){
	if(USART_GetITStatus(USART1,USART_IT_RXNE)==SET){
		mUART.sensor.data=USART_ReceiveData(USART1);
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
		USART_ClearFlag(USART1,USART_FLAG_RXNE);
		mUART.sensor.rxotime=0;
		if(mUART.sensor.flag.rxstart==0){
			mUART.sensor.flag.rxstart=1;
			mUART.sensor.len=0;
		}
		if(mUART.sensor.flag.rxstart){
			mUART.sensor.rxBuf[mUART.sensor.len]=mUART.sensor.data;
			mUART.sensor.len++;
			if(mUART.sensor.len>=199)mUART.sensor.len=199;
		}
	}
	if(USART_GetITStatus(USART1,USART_IT_ERR)==SET){
		USART_ClearITPendingBit(USART1,USART_IT_ERR);
	}
}

void USART2_IRQHandler(void){
	if(USART_GetITStatus(USART2, USART_IT_RXNE)==SET){
		//mUART.sensor.data=USART_ReceiveData(USART2);
		USART_ClearITPendingBit(USART2,USART_IT_RXNE);
		USART_ClearFlag(USART2,USART_FLAG_RXNE);
		
	}
	if(USART_GetITStatus(USART2,USART_IT_ERR)==SET){
		USART_ClearITPendingBit(USART2,USART_IT_ERR);
	}
}

void USART3_IRQHandler(void){
	if(USART_GetITStatus(USART3, USART_IT_RXNE)==SET){
		mUART.rs485.data=USART_ReceiveData(USART3);
		USART_ClearITPendingBit(USART3,USART_IT_RXNE);
		USART_ClearFlag(USART3,USART_FLAG_RXNE);
		mUART.rs485.rxotime=0;
		if(mUART.rs485.flag.rxstart==0){
			mUART.rs485.flag.rxstart=1;
			mUART.rs485.len=0;
		}
		if(mUART.rs485.flag.rxstart){
			mUART.rs485.rxBuf[mUART.rs485.len]=mUART.rs485.data;
			mUART.rs485.len++;
			if(mUART.rs485.len>=199)mUART.rs485.len=199;
		}
	}
	if(USART_GetITStatus(USART3,USART_IT_ERR)==SET){
		USART_ClearITPendingBit(USART3,USART_IT_ERR);
	}
}

void UART4_IRQHandler(void)
{
	if(USART_GetITStatus(UART4, USART_IT_RXNE)==SET)
	{
		mUART.LCD.data=USART_ReceiveData(UART4);
		USART_ClearITPendingBit(UART4,USART_IT_RXNE);
		USART_ClearFlag(UART4,USART_FLAG_RXNE);
		mUART.LCD.rxotime=0;
		if(mUART.LCD.flag.rxstart==0){
			mUART.LCD.flag.rxstart=1;
			mUART.LCD.len=0;
		}
		if(mUART.LCD.flag.rxstart){
			mUART.LCD.rxBuf[mUART.LCD.len]=mUART.LCD.data;
			mUART.LCD.len++;
			if(mUART.LCD.len>=1023)mUART.LCD.len=1023;
		}
	} 
	if(USART_GetITStatus(UART4,USART_IT_ERR)==SET)
	{
		USART_ClearITPendingBit(UART4,USART_IT_ERR);
	} 
}

void UART5_IRQHandler(void){
	if(USART_GetITStatus(UART5, USART_IT_RXNE)==SET){
		mUART.PRT.data=USART_ReceiveData(UART5);
		USART_ClearITPendingBit(UART5,USART_IT_RXNE);
		USART_ClearFlag(UART5,USART_FLAG_RXNE);
		mUART.PRT.rxotime=0;
		if(mUART.PRT.flag.rxstart==0){
			mUART.PRT.flag.rxstart=1;
			mUART.PRT.len=0;
		}
		if(mUART.PRT.flag.rxstart){
			mUART.PRT.rxBuf[mUART.PRT.len]=mUART.PRT.data;
			mUART.PRT.len++;
			if(mUART.PRT.len>=199)mUART.PRT.len=199;
		}
	} 
	if(USART_GetITStatus(UART5,USART_IT_ERR)==SET){
		USART_ClearITPendingBit(UART5,USART_IT_ERR);
	} 
}


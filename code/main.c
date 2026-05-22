#include "main.h"
#include "common.h"
#include "ComProc.h"
#include "common.h"
#include "blb.h"
#include "lcd.h"
#include "can.h"
#include "uart.h"
#include "w25qxx.h"
#include "modbusQ.h"
#include "centerWeight.h"

ErrorStatus HSEStartUpStatus;

void RCC_Configuration(void);
void NVIC_Configuration(void);

#ifdef  DEBUG
/*******************************************************************************
* Function Name  : assert_failed
* Description    : Reports the name of the source file and the source line number
*                  where the assert error has occurred.
* Input          : - file: pointer to the source file name
*                  - line: assert error line source number
* Output         : None
* Return         : None
*******************************************************************************/
void assert_failed(u8* file, u32 line)
{ 
  /* User can add his own implementation to report the file name and line number */
  printf("\n\r Wrong parameter value detected on\r\n");
  printf("       file  %s\r\n", file);
  printf("       line  %d\r\n", line);
    
  /* Infinite loop */
  /* while (1)
  {
  } */
}
#endif

void RCC_Configuration(void)
{
  /* RCC system reset(for debug purpose) */
  RCC_DeInit();

  /* Enable HSE */
  RCC_HSEConfig(RCC_HSE_ON);

  /* Wait till HSE is ready */
  HSEStartUpStatus = RCC_WaitForHSEStartUp();

  if(HSEStartUpStatus == SUCCESS)
  {
    /* HCLK = SYSCLK */
    RCC_HCLKConfig(RCC_SYSCLK_Div1); 
  
    /* PCLK2 = HCLK */
    RCC_PCLK2Config(RCC_HCLK_Div1); 

    /* PCLK1 = HCLK/2 */
    RCC_PCLK1Config(RCC_HCLK_Div2);

    /* Flash 2 wait state */
    FLASH_SetLatency(FLASH_Latency_2);
    /* Enable Prefetch Buffer */
    FLASH_PrefetchBufferCmd(FLASH_PrefetchBuffer_Enable);

    /* PLLCLK = 8MHz * 9 = 72 MHz */
    RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9);

    /* Enable PLL */ 
    RCC_PLLCmd(ENABLE);

    /* Wait till PLL is ready */
    while(RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET)
    {
    }

    /* Select PLL as system clock source */
    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);

    /* Wait till PLL is used as system clock source */
    while(RCC_GetSYSCLKSource() != 0x08)
    {
    }
  }
}
/*******************************************************************************
* Function Name  : NVIC_Configuration
* Description    : Configures Vector Table base location.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void NVIC_Configuration(void)
{
#ifdef  VECT_TAB_RAM
  /* Set the Vector Table base location at 0x20000000 */ 
  NVIC_SetVectorTable(NVIC_VectTab_RAM, 0x0); 
#else  /* VECT_TAB_FLASH  */
  /* Set the Vector Table base location at 0x08000000 */ 
  NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0x8000);
#endif
}

void IWDG_Configuration(void)
{
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);//启动寄存器读写
	IWDG_SetPrescaler(IWDG_Prescaler_64);//40K时钟32分频
	IWDG_SetReload(0xfff);                 //计数器数值	 1.6 s
	IWDG_ReloadCounter();                //重启计数器
	IWDG_Enable();                       //启动看门狗
}

void FlashLock(void){
	if(FlashLockEN){
		FLASH_Unlock();
		FLASH_ReadOutProtection(ENABLE);
	}
}

void Init_Ram(void){
	clearMbs_MessageQ();
	lcdInfot.pageIdx=LCD_PAGE_WORK;
}

int main(void)
{
	RCC_Configuration();
	NVIC_Configuration();
	SysTick_Config(SystemCoreClock/1000);
	FlashLock();
	Init_IO();
	Init_UART1();//sensor
	Init_UART3();//4g rs485
	Init_UART4();//lcd
	Init_UART5();//prt
	Init_CAN();
	Init_W25qxx();
	Init_Flash();
	Init_Ram();
	__set_FAULTMASK(0);//打开所有中端
 	IWDG_Configuration();
	while(1){
		getMbs_MessageQ();
		uart_RxProcessing();
		systemTimeEvent();
		IWDG_ReloadCounter();
	}
}




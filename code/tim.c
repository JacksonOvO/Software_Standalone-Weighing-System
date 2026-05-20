#include "tim.h"

void Time2_NVIC_Config(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;	
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;//   该参数用以使能或者失能指定的IRQ通道。
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; //该参数设置了成员NVIC_IRQChannel中的先占优先级。
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;//该参数设置了成员NVIC_IRQChannel中的从优先级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//该参数指定了在成员NVIC_IRQChannel中定义的IRQ通道被使能还是失能
	NVIC_Init(&NVIC_InitStructure);	
}
void Time3_NVIC_Config(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;//   该参数用以使能或者失能指定的IRQ通道。
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; //该参数设置了成员NVIC_IRQChannel中的先占优先级。
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;//该参数设置了成员NVIC_IRQChannel中的从优先级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//该参数指定了在成员NVIC_IRQChannel中定义的IRQ通道被使能还是失能
	NVIC_Init(&NVIC_InitStructure);	
}
void Time4_NVIC_Config(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;//   该参数用以使能或者失能指定的IRQ通道。
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; //该参数设置了成员NVIC_IRQChannel中的先占优先级。
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;//该参数设置了成员NVIC_IRQChannel中的从优先级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//该参数指定了在成员NVIC_IRQChannel中定义的IRQ通道被使能还是失能
	NVIC_Init(&NVIC_InitStructure);	
}
void Time5_NVIC_Config(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM5_IRQn;//   该参数用以使能或者失能指定的IRQ通道。
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; //该参数设置了成员NVIC_IRQChannel中的先占优先级。
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;//该参数设置了成员NVIC_IRQChannel中的从优先级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//该参数指定了在成员NVIC_IRQChannel中定义的IRQ通道被使能还是失能
	NVIC_Init(&NVIC_InitStructure);	
}

void Time2_RCC_Config(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
}
void Time3_RCC_Config(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
}
void Time4_RCC_Config(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
}

void Time2_Init_Config(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure; //TIM_TimeBaseStructure 结构体变量 
	TIM_DeInit(TIM2);
	TIM_TimeBaseStructure.TIM_Period = 99; //设置初值
	TIM_TimeBaseStructure.TIM_Prescaler = 7199; //时钟频率 预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //时钟分割
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;//选择计数模式
	TIM_TimeBaseInit(TIM2, & TIM_TimeBaseStructure);
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);//清除溢出中断标志
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE );	// 打开TIM２中断
}

void Time3_Init_Config(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure; //TIM_TimeBaseStructure 结构体变量 
	TIM_DeInit(TIM3);
	TIM_TimeBaseStructure.TIM_Period = 499; //设置初值
	TIM_TimeBaseStructure.TIM_Prescaler = 7199; //时钟频率 预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //时钟分割
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;//选择计数模式
	TIM_TimeBaseInit(TIM3, & TIM_TimeBaseStructure);
	TIM_ClearFlag(TIM3, TIM_FLAG_Update);//清除溢出中断标志
	TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE );	// 打开TIM3中断	
}
void Time4_Init_Config(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure; //TIM_TimeBaseStructure 结构体变量 
	TIM_DeInit(TIM4);
	TIM_TimeBaseStructure.TIM_Period = 499; //设置初值
	TIM_TimeBaseStructure.TIM_Prescaler = 7199; //时钟频率 预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //时钟分割
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;//选择计数模式
	TIM_TimeBaseInit(TIM4, & TIM_TimeBaseStructure);
	TIM_ClearFlag(TIM4, TIM_FLAG_Update);//清除溢出中断标志
	TIM_ITConfig(TIM4, TIM_IT_Update, ENABLE );	// 打开TIM4中断	
}

void Time2_Init(void)
{
	Time2_RCC_Config();
	Time2_NVIC_Config();
	Time2_Init_Config();
	TIM_Cmd(TIM2, ENABLE);
}
void Time3_Init(void)
{
	Time3_RCC_Config();
	Time3_NVIC_Config();
	Time3_Init_Config();
	TIM_Cmd(TIM3, ENABLE);
}
void Time4_Init(void)
{
	Time4_RCC_Config();
	Time4_NVIC_Config();
	Time4_Init_Config();
	TIM_Cmd(TIM4, ENABLE);
}



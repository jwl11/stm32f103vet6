#include "stm32f10x.h"                  // Device header

#define TIMEBASE 750


#if TIMEBASE==500

//72M,分频后为10000hz，除周期为2hz，500ms一次

#define My_TIM_Prescaler 7200 - 1
#define My_TIM_Period  5000 - 1
uint16_t timebase=500;

#elif TIMEBASE==750

#define My_TIM_Prescaler 7200 - 1
#define My_TIM_Period  7500 - 1
uint16_t timebase=750;



#endif


void BASIC_TIM_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);

    // 72MHz
    // 分频：7200 → 10kHz
    // 自动重装载：5000 → 5000*0.1ms = 500ms
    TIM_TimeBaseStruct.TIM_Prescaler = My_TIM_Prescaler;
    TIM_TimeBaseStruct.TIM_Period =My_TIM_Period;
    TIM_TimeBaseStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up;

    TIM_TimeBaseInit(TIM6, &TIM_TimeBaseStruct);
	
	
	  TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE); // 开中断

    // NVIC 配置
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = TIM6_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
	
    TIM_Cmd(TIM6, ENABLE);
}

#include "stm32f10x.h"                  // Device header

void TIM_PWM_Init(void);
void TIM_GPIO_Init(void);
void TIM3_GPIO_Init(void);
void TIM3_PWM_Init(void);

//pa8输出 pa2输入
void TIM_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseS;
    TIM_ICInitTypeDef       TIM_ICInitS;
    NVIC_InitTypeDef        NVIC_InitS;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 定时器配置：72M / (71+1) = 1MHz → 1us 计数1次
    TIM_TimeBaseS.TIM_Prescaler     = 72-1;
    TIM_TimeBaseS.TIM_CounterMode   = TIM_CounterMode_Up;
    TIM_TimeBaseS.TIM_Period        = 0xFFFF;//65535
    TIM_TimeBaseS.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseS);

    // 输入捕获配置
    TIM_ICInitS.TIM_Channel     = TIM_Channel_1;
    TIM_ICInitS.TIM_ICPolarity  = TIM_ICPolarity_Rising;  // 先上升沿捕获
    TIM_ICInitS.TIM_ICSelection = TIM_ICSelection_DirectTI;
    TIM_ICInitS.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    TIM_ICInitS.TIM_ICFilter    = 0x00;
    TIM_ICInit(TIM2, &TIM_ICInitS);

    // 中断配置
    NVIC_InitS.NVIC_IRQChannel                   = TIM2_IRQn;
    NVIC_InitS.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitS.NVIC_IRQChannelSubPriority        = 2;
    NVIC_InitS.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitS);

    TIM_ITConfig(TIM2, TIM_IT_CC1, ENABLE);
    TIM_Cmd(TIM2, ENABLE);
	
	  TIM_GPIO_Init();  // 先初始化GPIO
    TIM_PWM_Init();   // 再初始化PWM
		
		TIM3_GPIO_Init();
		TIM3_PWM_Init();
	
}

// PWM初始化函数
void TIM_PWM_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;

    // 1. 开启时钟：TIM1时钟使能
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);

    // 2. 配置定时器基本参数  72MHz系统时钟
    // 周期 = (ARR+1)*(PSC+1)/72M
    // 这里配置：20kHz频率
    TIM_TimeBaseStructure.TIM_Period = 7199;      // 自动重装载值 ARR
    TIM_TimeBaseStructure.TIM_Prescaler = 0;     // 预分频器 PSC
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);

    // 3. 配置PWM输出模式
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;              // PWM模式1
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;  // 通道输出使能
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;      // 高电平有效
    TIM_OCInitStructure.TIM_Pulse = 3600;                          // 比较值 CCR (占空比50%)
    TIM_OC1Init(TIM1, &TIM_OCInitStructure);

    // 4. 使能通道1的预装载寄存器
    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);
    // 5. 使能自动重装载预装载
    TIM_ARRPreloadConfig(TIM1, ENABLE);
    // 6. 高级定时器TIM1必须开启主输出
    TIM_CtrlPWMOutputs(TIM1, ENABLE);

    // 7. 启动定时器
    TIM_Cmd(TIM1, ENABLE);
}

// GPIO初始化函数
void TIM_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 1. 开启时钟：GPIOA + AFIO时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);

    // 2. 配置PA8为复用推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;        // 复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

// PB0 --> TIM3_CH3  PWM输出
void TIM3_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 开时钟：GPIOB + AFIO
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);

    // PB0 复用推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void TIM3_PWM_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;

    // 开 TIM3 时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    // 定时器配置 72M / 7200 = 10kHz
    TIM_TimeBaseStructure.TIM_Period = 7199;       // 自动重装载
    TIM_TimeBaseStructure.TIM_Prescaler = 0;      // 不分频
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    // PWM 配置 CH3
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_Pulse = 3600;         // 50%占空比
    TIM_OC3Init(TIM3, &TIM_OCInitStructure);      // 注意是 OC3！

    TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM3, ENABLE);

    TIM_Cmd(TIM3, ENABLE);  // 启动定时器
}


#include "stm32f10x.h"                  // Device header
#include "app.h"
#include "uart.h"
#include "stdio.h"
#include "drv_Key.h"
#include "delay.h"
#include "drv_led.h"
#include "string.h"
#include "drv_TIM.h"

uint8_t Capture_Status;
uint32_t Capture_Value;//脉冲值
uint32_t Capture_Period = 0;    // 周期值（总周期）
uint32_t Capture_High = 0;      // 高电平时间
uint16_t Capture_Cnt = 0;       // 临时计数值
// 计算后的值
uint32_t Frequency = 0;         // 频率
float    Duty = 0.0;            // 占空比

uint32_t pwm_val=0,dir=1;

char send_buffer[40];

void printf_Capture(void);
void topic2(void);
void topic3(void);

void app_TIM_test(void)
{
	uart_Init();
	Key_Init();
	LED_Init();
	TIM_Init();
	
	
	while(1)
	{
			topic3();
//		topic2();//第二题
//		printf_Capture();//第一题
		
		
	}
	
	
	
}

void printf_Capture(void)
{
	if(Capture_Status==2)
	{
		Capture_Status=0;

		sprintf(send_buffer,"正脉冲宽度 = %d us\r\n",Capture_High);
		uart_SendString(send_buffer,strlen(send_buffer));
		
	}
	
	
}

void topic2(void)
{
			        // 1. 判断是否捕获完成（状态=0表示一次测量结束）
        if(Capture_Status == 0)
        {
            // 2. 计算占空比
            if(Capture_Period != 0)  // 防止除0
            {
                Duty = (float)Capture_High / Capture_Period * 100;
            }

            // 3. 计算频率（定时器72MHz，0分频）
            // 频率 = 72000000 / 周期值
            if(Capture_Period != 0)
            {
                Frequency = 72000000 / Capture_Period;
            }

            
           		sprintf(send_buffer,"脉冲周期 = %d us，占空比= %.2f% \r\n",Frequency,Duty);
							uart_SendString(send_buffer,strlen(send_buffer));
        }
			
}

void topic3(void)
{
	
		// 呼吸灯逻辑
		if(dir) pwm_val++;   // 亮
		else    pwm_val--;   // 灭

		if(pwm_val >= 7199) dir = 0;  // 最亮 → 变暗
		if(pwm_val == 0)    dir = 1;  // 灭   → 变亮
		TIM_SetCompare3(TIM3, pwm_val);
		
		Delay_us(100);

	
	
}
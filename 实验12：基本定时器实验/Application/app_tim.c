#include "stm32f10x.h"                  // Device header
#include "drv_led.h"
#include "delay.h"
#include "app.h"
#include "drv_TIM.h"

extern uint16_t timebase;

#define My_NVIC 1

	uint8_t count=0; 
	uint8_t color_flag=0;

void app_tim(void)
{
	
	LED_Init();
	BASIC_TIM_Init();
	
	while(1)
	{
		
		#if My_NVIC==0
		// 查询溢出标志
		if(TIM_GetFlagStatus(TIM6, TIM_FLAG_Update) == SET)
		{
			TIM_ClearFlag(TIM6, TIM_FLAG_Update); // 清标志
				
			count++;
			
			if(timebase==750&&count>=2)
			{
				count=0;
				
				color_flag++;
				color_flag%=3;
				
				switch (color_flag)
				{
					case 0 :
						LED_R_Only;
						break;
					case 1 :
						LED_G_Only;
						break;
					case 2 :
						LED_B_Only;
						break;
				}				
			}
			
			if(timebase==500&&count>=3)
			{
				count=0;
				
				color_flag++;
				color_flag%=3;
				
				switch (color_flag)
				{
					case 0 :
						LED_R_Only;
						break;
					case 1 :
						LED_G_Only;
											break;
					case 2 :
						LED_B_Only;
											break;
				}
			}		
		}
	#endif		
		
	}

}

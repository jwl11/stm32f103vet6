#include "stm32f10x.h"                  // Device header
#include "drv_TIM.h"
#include "drv_led.h"
#include "delay.h"
#include "app.h"
#include "drv_Key.h"
#include "EXTI.h"


uint8_t LED_state=0;
uint8_t led_flag=0;
int8_t N=-1;
uint8_t Key1_cnt=0;
uint8_t Key2_cnt=0;

enum state
{
	Init=1,
	start=2,
	stop=3
	
}LedState;

void topic1f(void);
void topic2(void);
void topic3(void);

void app_TIM2_test(void)
{
	GENERAL_TIM2_Init();
	LED_Init();
	Key_Init();
	EXTI_Key_Config();
	

	while(1)
	{
			topic3();
		
	}
	
}

void topic3(void)
{
	if(N==0)
		return;
	if(led_flag)
		return ;
		LED_state=N%3;
		if(N<=3)//小于3时闪烁
		{
			switch (LED_state)
			{
				case 0 :
					LED_B_Only();
					Delay_ms(200);
					LED_ALL_OFF();
					Delay_ms(200);
					break;
				case 1 :
					LED_R_Only();
					Delay_ms(200);
					LED_ALL_OFF();
					Delay_ms(200);
					break;			
				case 2 :
					LED_G_Only();
					Delay_ms(200);
					LED_ALL_OFF();
					Delay_ms(200);
				break;
			}
		}
		else if(N%2==0)//亮
		{
			LED_R_NO; 
			LED_G_NO;
			LED_B_NO; 			
		}
		else//灭
		{
			LED_R_OFF;
			LED_G_OFF;
			LED_B_OFF;
		}	

}

void topic2(void)
{
	if(N==0)
		return;
		LED_state=N%3;
		if(N<=3)//小于3时闪烁
		{
			switch (LED_state)
			{
				case 0 :
					LED_B_Only();
					Delay_ms(200);
					LED_ALL_OFF();
					Delay_ms(200);
					break;
				case 1 :
					LED_R_Only();
					Delay_ms(200);
					LED_ALL_OFF();
					Delay_ms(200);
					break;			
				case 2 :
					LED_G_Only();
					Delay_ms(200);
					LED_ALL_OFF();
					Delay_ms(200);
				break;
			}
		}
		else if(N%2==0)//亮
		{
			LED_R_NO; 
			LED_G_NO;
			LED_B_NO; 			
		}
		else//灭
		{
			LED_R_OFF;
			LED_G_OFF;
			LED_B_OFF;
		}
}


void topic1f(void)
{
	while(1)
	{
		LED_state=N%3;

		if(N>6)
		{
			break;
		}

		switch (LED_state)
		{
			case 0 :
				LED_B_Only();
				Delay_ms(200);
				LED_ALL_OFF();
				Delay_ms(200);
				break;
			case 1 :
				LED_R_Only();
				Delay_ms(200);
				LED_ALL_OFF();
				Delay_ms(200);
				break;			
			case 2 :
				LED_G_Only();
				Delay_ms(200);
				LED_ALL_OFF();
				Delay_ms(200);
			break;
		}
	}
}


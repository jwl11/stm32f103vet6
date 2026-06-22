#include "stm32f10x.h"                  // Device header
#include "drv_key.h"
#include "drv_led.h"
#include "app.h"

void Key1(void);
void Key2(void);

void app_Key_test(void)
{
	LED_Init();
	LED_ALL_OFF();
	Key_Init();
	while(1)
	{
		Key1();
		Key2();
	}
}

void Key1(void)
{
		static uint8_t Key1Num=0;
		if(GetKey1Num()==1)
		{
			Key1Num=(Key1Num+1)%3;
			switch (Key1Num)
			{
				case 1:
						LED_R_NO;
						LED_G_OFF;
					  LED_B_OFF;	
						break;				
				case 2:
						LED_G_NO;
						break;				
				
				case 0:
					  LED_B_NO;
						break;				
			}
		}
}

void Key2(void)
{
		static uint8_t Key2Num=0;
		if(GetKey2Num()==1)
		{
			Key2Num=(Key2Num+1)%3;
			switch (Key2Num)
			{
				case 1:
						LED_R_OFF;
						break;				
				case 2:
						LED_G_OFF;
						break;				
				case 0:
					  LED_B_OFF;
						break;				
			}
		}
}

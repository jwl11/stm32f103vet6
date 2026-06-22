#include "stm32f10x.h"                  // Device header
#include "drv_Buzzer.h"
#include "drv_key.h"
#include "drv_led.h"
#include "app.h"

void Buzzer_Event1(void);
void Buzzer_Event2(void);

void app_buzzer_test(void)
{
	Buzzer_Init();
	LED_Init();
	LED_ALL_OFF();
	Key_Init();
	static uint8_t KeyFlag=0;
	
	while(1)
	{
		if(GetKey1Num()==1)
		{
			KeyFlag=1;
		}
		else if(GetKey2Num()==1)
		{
			KeyFlag=2;
		}
		
		if(KeyFlag==1)
		{
			//阻塞延时，导致按键2要按很久
			Buzzer_Event1();
			
		}
		else
		{
			Buzzer_Event2();
		}
		
	}
}

void Buzzer_Event1(void)
{
	Buzzer_ON();
	LED_R_blink();

}

void Buzzer_Event2(void)
{
	Buzzer_OFF();
	LED_R_OFF;
}



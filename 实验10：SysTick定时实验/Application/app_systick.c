#include "stm32f10x.h"                  // Device header
#include "app.h"
#include "SysTick.h"
#include "drv_led.h"

void app_systick(void)
{
	
	LED_Init();
	SysTick_Init();
	while(1)
	{
		
#if 0		
		LED_R_Only();
		SysTick_Delay_Ms( 1000 );
		
		LED_G_Only();
		SysTick_Delay_Ms( 1000 );

		LED_B_Only();
		SysTick_Delay_Ms( 1000 );
#else

		LED_R_Only();
		delay_ms(1000);		
		LED_G_Only();
		delay_ms(1000);		
		LED_B_Only();
		delay_ms(1000);		

#endif		
	}
}


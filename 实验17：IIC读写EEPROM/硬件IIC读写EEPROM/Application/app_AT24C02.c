#include "stm32f10x.h"                  // Device header
#include "app.h"
#include "uart.h"
#include "stdio.h"
#include "delay.h"
#include "string.h"
#include "drv_IIC.h"
#include "drv_led.h"
#include "BSP_AT24C02.h"


void app_AT24C02_test()
{
	uart_Init();
	LED_Init();
	
	
	printf("eeprom Èí¼þÄ£Äâi2c²âÊÔ \r\n");		

	if(ee_Test() == 1)
	{
		LED_R_NO;
	}
	else
	{
			LED_G_NO;
	}
	while(1);
	
}

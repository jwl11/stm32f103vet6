#include "stm32f10x.h"                  // Device header
#include "drv_led.h"

void LED_ALL_OFF(void)
{
	LED_R_OFF;
	LED_G_OFF;
	LED_B_OFF;
}

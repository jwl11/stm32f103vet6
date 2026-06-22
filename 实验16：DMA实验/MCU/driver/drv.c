#include "stm32f10x.h"                  // Device header
#include "drv.h"


void drv_Init(void)
{
	dma_Init();
	//Key_Init();
	uart_Init();
	//LED_Init();
	ADCx_Init();
}


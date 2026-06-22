#include "stm32f10x.h"                  // Device header
#include "drv_dma.h"
#include "app.h"
#include "drv.h"
#include "mid.h"
#include "string.h"

char uart_buffer[50];

void app_dma_test(void)
{
	
	while(1)
	{
		
		float vol0, vol1, vol2, vol4;

		vol0 = (ADC_ConvertedValue[0] * 3.3f) / 4095.0f;
		vol1 = (ADC_ConvertedValue[1] * 3.3f) / 4095.0f;
		vol2 = (ADC_ConvertedValue[2] * 3.3f) / 4095.0f;
		vol4 = (ADC_ConvertedValue[3] * 3.3f) / 4095.0f;

		sprintf(uart_buffer,"VOLT: %.2fV, %.2fV, %.2fV, %.2fV\r\n", vol0, vol1, vol2, vol4);
		uart_SendString(uart_buffer, strlen (uart_buffer));
		Delay_ms(300);
		
	}
	
	
}

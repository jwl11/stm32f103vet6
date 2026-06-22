#include "stm32f10x.h"
#include "app.h"
#include "drv.h"

int main(void)
{
	drv_Init();
	app_dma_test();
	//app_uart_test();
	
	while(1)
	{
		
	}
}

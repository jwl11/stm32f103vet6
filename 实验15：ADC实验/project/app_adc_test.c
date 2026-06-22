#include "stm32f10x.h"                  // Device header
#include "drv_adc.h"
#include "delay.h"
#include "uart.h"
#include "string.h"
#include "stdio.h"
#include "app.h"
#include "drv_key.h"


// 局部变量，用于保存转换计算后的电压值 	 
float ADC_ConvertedValueLocal;  
char send_buf[30];
char AD_start_buf[50];
char AD_stop_buf[50];
uint8_t AD_State = 3;
uint8_t AD_uart_state=255;
char recieve_error[50];

void AD_start(void)
{
	sprintf(AD_start_buf,"AD转换开始\r\n");
	uart_SendString(AD_start_buf,strlen(AD_start_buf));		
}

void AD_stop(void)
{
	sprintf(AD_stop_buf,"AD转换结束\r\n");
	uart_SendString(AD_stop_buf,strlen(AD_stop_buf));		
}

void topic1(void)
{
		//12位精度是4096，测量最大电压3v3
		ADC_ConvertedValueLocal =(float) ADC_ConvertedValue/4096*3.3; 
		
		sprintf(send_buf,"ADC:%.5f\r\n",ADC_ConvertedValueLocal);
		uart_SendString(send_buf,strlen(send_buf));		
		Delay_ms(500);	
}


void app_adc_test(void)
{
	uart_Init();
	ADCx_Init();
	Key_Init();
	
	while(1)
	{
		if(GetKey2Num()==1|AD_uart_state==0)
		{
			AD_State=0;
			AD_stop();
			topic1();
			AD_uart_state=255;
		}		
		else if(GetKey1Num()==1|AD_uart_state==1)
		{
			AD_State=1;
			AD_start();
			AD_uart_state=255;
		}
		else if(AD_State==1)
		{
			topic1();
		}
		else if((AD_uart_state!=0|AD_uart_state!=1)&AD_uart_state!=255)
		{
			sprintf(recieve_error,"错误指令\r\n");
			uart_SendString(recieve_error,strlen(recieve_error));
			AD_uart_state=255;
		}

	}
	
}


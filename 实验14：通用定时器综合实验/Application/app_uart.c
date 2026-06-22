#include "stm32f10x.h"                  // Device header
#include "app.h"
#include "uart.h"
#include "stdio.h"
#include "drv_Key.h"
#include "delay.h"
#include "drv_led.h"
#include "string.h"

uint8_t topic4=0;


/*
1 	2
LED 电平 

*/
uint8_t RxBuffer1[2];
char arr[30]={3};
uint8_t Key1Num=0;	
uint8_t Key2Num=0;	
// 发送一个字符
void uart_SendByte(uint8_t ch);
void uart_SendString(char *str,uint16_t lenth);
void led_print(uint8_t led_num,uint8_t KeyNum);	
void printf_float(void);

	
void app_uart_test(void)
{
	uart_Init();
	Key_Init();
	LED_Init();
	
	
	while(1)
	{
//		printf_float();//第三题
		
//#if topic4	
		/******按键1的扫描********/
		if(GetKey1Num()==1)
		{
			//控制小于3
			Key1Num =(Key1Num+1)%3;
			
			if(Key1Num==0)
			{
				LED_G_NO;
				LED_R_OFF;
				LED_B_OFF;
				led_print(2,1);
			}
			else if (Key1Num==1)
			{
				LED_G_OFF;
				LED_R_OFF;
				LED_B_NO;
				led_print(0,1);
			}
			else
			{
				LED_G_OFF;
				LED_R_NO;
				LED_B_OFF;
				led_print(1,1);
			}
		}
		
		/******按键2的扫描********/
		if(GetKey2Num()==1)
		{
			Key2Num = (Key2Num + 1) % 3;
			
			if(Key2Num==0)
			{
				LED_G_NO;
				LED_R_OFF;
				LED_B_OFF;
				led_print(2,2);
			}
			else if (Key2Num==1)
			{
				LED_G_OFF;
				LED_R_OFF;
				LED_B_NO;
				led_print(0,2);
			}
			else
			{
				LED_G_OFF;
				LED_R_NO;
				LED_B_OFF;
				led_print(1,2);
			}
		}
//#else	

			switch (RxBuffer1[0])
		{
			case 0x01 :
				if(RxBuffer1[1]==0x01)
				{
					LED_B_NO;
				}
				else
				{
					LED_B_OFF;
				}
				break;
			case 0x02 :
				if(RxBuffer1[1]==0x01)
				{
					LED_R_NO;
				}
				else
				{
					LED_R_OFF;
				}				
				break;
			case 0x03 :
				if(RxBuffer1[1]==0x01)
				{
					LED_G_NO;
				}
				else
				{
					LED_G_OFF;
				}	
				break;
				
		}
//#endif
	}
}

void uart_SendByte(uint8_t ch)
{
    // 第一步：等待发送寄存器为空（必须先等！）
    while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    
    // 第二步：为空了，再写入数据
    USART_SendData(USART1, ch);
}

// 发送字符串
void uart_SendString(char *str,uint16_t lenth)
{
	
	for(int i=0;i<lenth;i++)
	{
		 uart_SendByte(*(str+i));
	}
}

void led_print(uint8_t led_num,uint8_t KeyNum)
{
	switch (led_num)
	{
		case 1:
				sprintf(arr,"Key%u:LED_Red,Light!!\r\n",KeyNum);
				uart_SendString(arr,strlen(arr));
			break;
		case 2:
				sprintf(arr,"Key%u:LED_Green,Light!!\r\n",KeyNum);
				uart_SendString(arr,strlen(arr));
			break;
		case 0:
				sprintf(arr,"Key%u:LED_Blue,Light!!\r\n",KeyNum);
				uart_SendString(arr,strlen(arr));
			break;
	}
	
}

void printf_float(void)
{
	float val = 123.45;
	char float_printf[20];
	// %.2f 表示保留两位小数
	sprintf(float_printf, "Value: %.2f\r\n", val); 

	// 使用你现有的发送函数
	uart_SendString(float_printf, strlen(float_printf));
	Delay_ms(500);
}



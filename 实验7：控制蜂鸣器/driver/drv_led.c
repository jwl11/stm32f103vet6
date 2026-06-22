#include "stm32f10x.h"                  // Device header

#define LED_Port GPIOB
#define LED_Pin1 GPIO_Pin_0
#define LED_Pin2 GPIO_Pin_1
#define LED_Pin3 GPIO_Pin_5


void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_InitStructure.GPIO_Pin = LED_Pin1|LED_Pin2|LED_Pin3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(LED_Port, &GPIO_InitStructure);
}




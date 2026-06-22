#include "stm32f10x.h"                  // Device header
#include "Key.h"
#include "delay.h"
#include "drv.h"

void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
}

uint8_t GetKey1Num(void)
{
	uint8_t KeyNum=0;
	
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)==1)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0) == 1);	
		Delay_ms(20);
		
		KeyNum=1;
	}
	return KeyNum;
}

uint8_t GetKey2Num(void)
{
	uint8_t KeyNum;
	
	if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_13)==1)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_13) == 1);	
		Delay_ms(20);
		
		KeyNum=1;
	}
	return KeyNum;
	
}



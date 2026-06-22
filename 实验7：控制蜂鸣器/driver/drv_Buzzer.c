#include "stm32f10x.h"                  // Device header
#include "drv_Buzzer.h"
#include "delay.h"


#define Buzzer_Port	GPIOA
#define Buzzer_Pin	GPIO_Pin_8


void Buzzer_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = Buzzer_Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(Buzzer_Port, &GPIO_InitStructure);
	
}

void Buzzer_ON(void)
{
	GPIO_SetBits(Buzzer_Port,Buzzer_Pin);
}

void Buzzer_OFF(void)
{
	GPIO_ResetBits(Buzzer_Port,Buzzer_Pin);
}




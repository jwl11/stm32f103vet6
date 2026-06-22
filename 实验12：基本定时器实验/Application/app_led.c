#include "stm32f10x.h"                  // Device header
#include "drv_led.h"
#include "delay.h"

#define LED_R_NO GPIO_ResetBits(GPIOB,GPIO_Pin_5)
#define LED_G_NO GPIO_ResetBits(GPIOB,GPIO_Pin_0)
#define LED_B_NO GPIO_ResetBits(GPIOB,GPIO_Pin_1)

#define LED_R_OFF GPIO_SetBits(GPIOB,GPIO_Pin_5)
#define LED_G_OFF GPIO_SetBits(GPIOB,GPIO_Pin_0)
#define LED_B_OFF GPIO_SetBits(GPIOB,GPIO_Pin_1)

#define LED_R_Write(val)  GPIO_WriteBit(GPIOB, GPIO_Pin_5, (BitAction)val)
#define LED_G_Write(val)  GPIO_WriteBit(GPIOB, GPIO_Pin_0, (BitAction)val)
#define LED_B_Write(val)  GPIO_WriteBit(GPIOB, GPIO_Pin_1, (BitAction)val)

void LED_ALL_OFF(void);
void Way_SetAndReset(void);
void Way_Write(void);

void LED_Test(void)
{
	LED_Init();
	LED_ALL_OFF();
	
	while(1)
	{
#if 0
		Way_SetAndReset();
#else
		Way_Write();
#endif
	}
}

void LED_ALL_OFF(void)
{
	LED_R_OFF;
	LED_G_OFF;
	LED_B_OFF;
}

void Way_SetAndReset(void)
{
		LED_R_Write(1);
		LED_G_Write(1);
		LED_B_Write(0);
		Delay_ms(800);
		
		LED_R_Write(1);
		LED_G_Write(0);
		LED_B_Write(1);
		Delay_ms(800);
		
		LED_R_Write(0);
		LED_G_Write(1);
		LED_B_Write(1);
		Delay_ms(800);
	
}

void Way_Write(void)
{
		LED_G_NO;
		LED_R_NO;
		LED_B_OFF;
		Delay_ms(800);
		
		LED_G_NO;
		LED_R_OFF;
		LED_B_NO;
		Delay_ms(800);
		
		LED_G_OFF;
		LED_R_NO;
		LED_B_NO;
		Delay_ms(800);

}

void LED_R_Only(void)
{
	LED_R_NO;
	LED_G_OFF;
	LED_B_OFF;
}

void LED_G_Only(void)
{
	LED_R_OFF;
	LED_G_NO;
	LED_B_OFF;
}

void LED_B_Only(void)
{
	LED_R_OFF;
	LED_G_OFF;
	LED_B_NO;
}

#include "stm32f10x.h"                  // Device header

//#define LED_red
#define LED_Blue
//#define LED_Green


int main(void)
{
	// 打开 GPIOB 端口的时钟 RCC_APB2ENR
	*( unsigned int * )0x40021018 |= ( (1) << 3 );
	
	//配置IO口为输出 GPIOB_CRL
	
#ifdef	LED_red
	//控制ODR寄存器
	*( unsigned int *)0x40010C0C &=~(1<<5);
	*( unsigned int *)0x40010C00 |=( (1) << (4*5) );
#endif

#ifdef  LED_Green
	*( unsigned int *)0x40010C0C &=~(1<<0);
	*( unsigned int *)0x40010C00 |=( (1) << (4*0) );
	
#endif
	
#ifdef 	 LED_Blue
	*( unsigned int *)0x40010C0C &=~(1<<1);
	*( unsigned int *)0x40010C00 |=( (1) << (4*1) );	
#endif
	
//	#if 0
//	// 打开 GPIOB 端口的时钟 RCC_APB2ENR
//	*( unsigned int * )0x40021018 |= ( (1) << 3 );
//	// 配置 IO 口为输出 GPIOB_CRL
//	*( unsigned int * )0x40010C00 &= ~( (0x0f) << (4*0) );
//	*( unsigned int * )0x40010C00 |= ( (1) << (4*0) );
//	// 控制 ODR 寄存器
//	*( unsigned int * )0x40010C0C &= ~(1<<0);
//	#else
//	// 打开 GPIOB 端口的时钟
//	RCC_APB2ENR |= ( (1) << 3 );
//	// 配置 IO 口为输出
//	GPIOB_CRL &= ~( (0x0f) << (4*0) );
//	GPIOB_CRL |= ( (1) << (4*0) );
//	// 控制 ODR 寄存器
//	GPIOB_ODR &= ~(1<<0);
//	//GPIOB_ODR |= (1<<0);
//	#endif
}

void SystemInit(void)
{
	//函数体为空，目的是为了骗过编译器
}


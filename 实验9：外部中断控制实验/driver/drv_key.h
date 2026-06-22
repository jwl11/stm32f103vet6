#ifndef __KEY_H
#define __KEY_H

#define Key_port 							GPIO_Pin_0
#define Key_pin 							GPIOA
#define key_INT_GPIO_CLK		 	RCC_APB2Periph_GPIOA


void Key_Init(void);
uint8_t GetKey1Num(void);
uint8_t GetKey2Num(void);


#endif

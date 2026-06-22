#ifndef __APP_H
#define __APP_H

#define LED_R_NO GPIO_ResetBits(GPIOB,GPIO_Pin_5)
#define LED_G_NO GPIO_ResetBits(GPIOB,GPIO_Pin_0)
#define LED_B_NO GPIO_ResetBits(GPIOB,GPIO_Pin_1)

#define LED_R_OFF GPIO_SetBits(GPIOB,GPIO_Pin_5)
#define LED_G_OFF GPIO_SetBits(GPIOB,GPIO_Pin_0)
#define LED_B_OFF GPIO_SetBits(GPIOB,GPIO_Pin_1)

#define LED_R_Write(val)  GPIO_WriteBit(GPIOB, GPIO_Pin_5, (BitAction)val)
#define LED_G_Write(val)  GPIO_WriteBit(GPIOB, GPIO_Pin_0, (BitAction)val)
#define LED_B_Write(val)  GPIO_WriteBit(GPIOB, GPIO_Pin_1, (BitAction)val)

void LED_Test(void);
void LED_ALL_OFF(void);
void LED_R_Only(void);
void LED_G_Only(void);
void LED_B_Only(void);

void app_Key_test(void);

void app_systick(void);
#endif

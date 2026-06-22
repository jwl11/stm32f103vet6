#include "stm32f10x.h"                  // Device header
#include "EXTI.h"
#include "drv_led.h"
#include "drv_Key.h"
#include "app.h"
#include "delay.h"


uint8_t  led_red_flag = 0;  // 中断标志
uint32_t led_reg_timer   = 0;   // 计时变量
uint8_t led_r_state_flag=0;		
uint8_t reg_toggle_cnt=90;

uint8_t  led_green_flg = 0;  // 中断标志
uint32_t green_timer   = 0;   // 计时变量
uint8_t green_toggle_cnt=90;
uint8_t led_g_state_flag;

void LED_G_Toggle(void)
{
		if(led_g_state_flag==0)
		{
			LED_G_NO;   // 亮
			led_g_state_flag=1;			
		}
		else
		{
			LED_G_OFF;   // 灭	
			led_g_state_flag=0;
		}
}

void LED_R_Toggle(void)
{
		if(led_r_state_flag==0)
		{
			LED_R_NO;   // 亮
			led_r_state_flag=1;			
		}
		else
		{
			LED_R_OFF;   // 灭	
			led_r_state_flag=0;
		}
}


void EXTI_test(void)
{

	EXTI_Key_Config();
	
	
	while(1)
	{
		// ============= 红灯8秒逻辑 =============
		if(led_red_flag == 1)
		{
			led_red_flag = 0;    // 清除标志
			LED_R_NO;     
			led_r_state_flag=1;			// 亮灯
			reg_toggle_cnt=0;
			led_reg_timer = 0;       // 计时清零
			LED_B_OFF;
		}
		
	if(reg_toggle_cnt < 16)
	{
		LED_B_OFF;
		LED_G_OFF;
		green_toggle_cnt=17;		
		led_reg_timer++;
		Delay_ms(1); // 轻微延时，不影响系统

		// 每500ms翻转一次
		if(led_reg_timer >= 500)
		{
			led_reg_timer = 0;
			
			LED_R_Toggle();

			reg_toggle_cnt++;//反转次数
		}
	}
	else
	{
		LED_R_OFF; // 闪烁结束，确保关灯
		LED_B_NO;
	}
		
			// ================= 绿灯闪烁 8次 =================
	if(led_green_flg == 1)
	{
		led_green_flg = 0;    // 清除标志
		green_toggle_cnt = 0; // 次数清零
		green_timer = 0;      // 计时清零
		LED_G_NO;          // 初始开灯
		led_g_state_flag=1;

	}

	// 正在闪烁
	if(green_toggle_cnt < 16)
	{
		LED_R_OFF;
		LED_B_OFF;		
		reg_toggle_cnt=17;
		green_timer++;
		Delay_ms(1); // 轻微延时，不影响系统

		// 每500ms翻转一次
		if(green_timer >= 500)
		{
			green_timer = 0;
			
			LED_G_Toggle();

			green_toggle_cnt++;//反转次数
		}
	}
	else
	{
		LED_G_OFF; // 闪烁结束，确保关灯
		LED_B_NO;		
	}
	}	
}

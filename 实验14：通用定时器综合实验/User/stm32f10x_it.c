/**
  ******************************************************************************
  * @file    Project/STM32F10x_StdPeriph_Template/stm32f10x_it.c 
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and 
  *          peripherals interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x_it.h"
#include "app.h"
#include "uart.h"

extern uint8_t topic4;

extern uint8_t Capture_Status;
extern uint32_t Capture_Value;
extern uint32_t Capture_Period;    // 周期值（总周期）
extern uint32_t Capture_High ;      // 高电平时间
extern uint16_t Capture_Cnt;       // 临时计数值

/** @addtogroup STM32F10x_StdPeriph_Template
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M3 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
}

/******************************************************************************/
/*                 STM32F10x Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f10x_xx.s).                                            */
/******************************************************************************/

/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/

void TIM2_IRQHandler(void)
{
    uint16_t val;

    // 检测是否是通道1捕获中断
    if(TIM_GetITStatus(TIM2, TIM_IT_CC1) != RESET)
    {
        // 状态 0：等待上升沿（第一次捕获）
        if(Capture_Status == 0)
        {
            TIM_SetCounter(TIM2, 0);        // 计数器清零
            Capture_Status = 1;             // 标记已捕获上升沿
            // 切换为下降沿捕获
            TIM_OC1PolarityConfig(TIM2, TIM_ICPolarity_Falling);
        }
        // 状态 1：捕获到下降沿 → 得到高电平时间
        else if(Capture_Status == 1)
        {
            val = TIM_GetCapture1(TIM2);    // 读取计数值 = 高电平时间
            Capture_High = val;             // 保存高电平时间
            Capture_Status = 2;             // 标记已测到高电平
            // 切换为上升沿捕获，准备测周期
            TIM_OC1PolarityConfig(TIM2, TIM_ICPolarity_Rising);
        }
        // 状态 2：再次捕获上升沿 → 得到总周期
        else if(Capture_Status == 2)
        {
            val = TIM_GetCapture1(TIM2);    // 读取计数值 = 总周期
            Capture_Period = val;           // 保存周期
            Capture_Status = 0;             // 重置状态，准备下一次测量
        }

        TIM_ClearITPendingBit(TIM2, TIM_IT_CC1); // 清除中断标志
    }
}


void USART1_IRQHandler(void)
{
    uint8_t ch;  // 用来存收到的字节
    
    // 1. 判断：是不是【接收中断】触发的
    if(USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
    {
#if topic4 			
			ch = USART_ReceiveData(USART1);  // 读取收到的数据
			uart_SendByte(ch);
#else
		static uint8_t RxState = 0;
		static uint8_t pRxPacket = 0;

		uint8_t RxData  =USART_ReceiveData(USART1);
		uart_SendByte(RxData);
		if(RxState ==0)
		{
			if(RxData == 0xFE)
			{
				RxState = 1;
				pRxPacket =0;
			}
		}
		else if(RxState == 1)
		{
			RxBuffer1[pRxPacket++] = RxData;
			if(pRxPacket>=2)
			{
				RxState = 2;
			}
		}
		else if(RxState == 2)
		{
			if(RxData==0xFF)
			{
				RxState = 0;
			}
		}			
			
#endif		
    }
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
}


/**
  * @}
  */ 


/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/

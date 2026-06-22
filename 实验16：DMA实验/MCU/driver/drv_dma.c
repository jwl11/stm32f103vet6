#include "stm32f10x.h"                  // Device header
#include "drv_dma.h"
#include "drv.h"


void dma_Init(void)
{
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
	
	DMA_InitTypeDef DMA_InitStructure;
	
	// 外设地址：ADC1 数据寄存器
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;
	// 内存地址：你的数组
	DMA_InitStructure.DMA_MemoryBaseAddr     = (uint32_t)ADC_ConvertedValue;
	// 方向：外设 → 内存
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
	// 4个数据
	DMA_InitStructure.DMA_BufferSize = 4;
	// 外设不自增
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	// 内存自增（自动存到数组下一个）
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	// 数据宽度 16位
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
	DMA_InitStructure.DMA_MemoryDataSize     = DMA_MemoryDataSize_HalfWord;
	// 循环模式（自动循环采集）
	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
	// 优先级
	DMA_InitStructure.DMA_Priority = DMA_Priority_High;
	
	DMA_Init(DMA1_Channel1, &DMA_InitStructure);
	DMA_Cmd(DMA1_Channel1, ENABLE);
	
}


#ifndef __DRV_ADC_H
#define __DRV_ADC_H


//温度传感器PE6 电容按键PA1 pc0 pc1 pc2 pc4


// ADC 编号选择
// 可以是 ADC1/2，如果使用ADC3，中断相关的要改成ADC3的
#define    ADC_APBxClock_FUN             RCC_APB2PeriphClockCmd
#define    ADCx                          ADC1
#define    ADC_CLK                       RCC_APB2Periph_ADC1

// ADC GPIO宏定义
// 注意：用作ADC采集的IO必须没有复用，否则采集电压会有影响
#define    ADC_GPIO_APBxClock_FUN        RCC_APB2PeriphClockCmd
#define    ADC_GPIO_CLK                  RCC_APB2Periph_GPIOC  
#define    ADC_PORT                      GPIOC
#define    ADC_PIN                       GPIO_Pin_1|GPIO_Pin_0|GPIO_Pin_2|GPIO_Pin_4



// ADC 通道宏定义
#define    ADC_CHANNEL                   ADC_Channel_11

#define ADC_CH10            ADC_Channel_10   // PC0
#define ADC_CH11            ADC_Channel_11   // PC1
#define ADC_CH12            ADC_Channel_12   // PC2
#define ADC_CH14            ADC_Channel_14   // PC4

// ADC 中断相关宏定义
#define    ADC_IRQ                       ADC1_2_IRQn
#define    ADC_IRQHandler                ADC1_2_IRQHandler

extern uint16_t ADC_ConvertedValue[4];
void ADCx_Init(void);


#endif

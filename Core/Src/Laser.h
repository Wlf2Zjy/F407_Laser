#ifndef __LASER_H
#define __LASER_H

#include "main.h"

// 初始化函数（启动 ADC+DMA+定时器）
void Laser_Init(ADC_HandleTypeDef *hadc, TIM_HandleTypeDef *htim, uint32_t *pAdcValue);

// 在 ADC 回调里调用，传入当前值
void Laser_ADCConvCpltCallback(uint32_t adc_value);

// 获取最新距离 (mm, 1 位小数)
float Laser_GetDistance(void);

#endif

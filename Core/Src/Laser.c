#include "Laser.h"
#include <string.h>
#include <stdio.h>

#define SAMPLE_LEN 10

static uint32_t adc_buffer[SAMPLE_LEN] = {0};
static uint8_t sample_index = 0;
static float distance = 0.0f;

static ADC_HandleTypeDef *laser_hadc;
static TIM_HandleTypeDef *laser_htim;
static uint32_t *laser_adc_value;

void Laser_Init(ADC_HandleTypeDef *hadc, TIM_HandleTypeDef *htim, uint32_t *pAdcValue)
{
    laser_hadc = hadc;
    laser_htim = htim;
    laser_adc_value = pAdcValue;

    HAL_ADC_Start_DMA(laser_hadc, laser_adc_value, 1);
    HAL_TIM_Base_Start_IT(laser_htim);
}

void Laser_ADCConvCpltCallback(uint32_t adc_value)
{
    adc_buffer[sample_index++] = adc_value;

    if (sample_index >= SAMPLE_LEN)
    {
        uint32_t sum = 0;
        for (int i = 0; i < SAMPLE_LEN; i++)
            sum += adc_buffer[i];

        uint32_t avg_adc = sum / SAMPLE_LEN;
        distance = ((float)avg_adc / 4095.0f) * (200.0f - 25.0f) + 25.0f;

        sample_index = 0;
    }
}

float Laser_GetDistance(void)
{
    return distance;
}

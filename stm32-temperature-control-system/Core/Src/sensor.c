#include "sensor.h"

#define VREF_V       3.3f
#define ADC_MAX      4095.0f
#define LM35_V_PER_C 0.010f

static volatile uint16_t adc_buf[ADC_DMA_SAMPLES];

void Sensor_Start(ADC_HandleTypeDef *hadc)
{
    HAL_ADCEx_Calibration_Start(hadc);
    HAL_ADC_Start_DMA(hadc, (uint32_t *)adc_buf, ADC_DMA_SAMPLES);
}

float Sensor_ReadTempC(void)
{
    uint32_t sum = 0;
    for (uint32_t i = 0; i < ADC_DMA_SAMPLES; i++) sum += adc_buf[i];
    float avg = (float)sum / (float)ADC_DMA_SAMPLES;      /* 16-sample average */
    return (avg * VREF_V / ADC_MAX) / LM35_V_PER_C;
}

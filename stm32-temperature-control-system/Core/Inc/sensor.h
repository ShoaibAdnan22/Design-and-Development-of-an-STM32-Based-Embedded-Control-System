#ifndef SENSOR_H
#define SENSOR_H
#include <stdint.h>
#include "stm32f1xx_hal.h"

#define ADC_DMA_SAMPLES 16u

void  Sensor_Start(ADC_HandleTypeDef *hadc);
float Sensor_ReadTempC(void);   /* LM35: 10 mV per deg C */
#endif

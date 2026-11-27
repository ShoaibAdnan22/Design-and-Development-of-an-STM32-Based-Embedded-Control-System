#ifndef ACTUATOR_H
#define ACTUATOR_H
#include "stm32f1xx_hal.h"

void Actuator_Init(TIM_HandleTypeDef *htim, uint32_t channel);
void Actuator_SetDuty(float percent);   /* 0..100 % */
#endif

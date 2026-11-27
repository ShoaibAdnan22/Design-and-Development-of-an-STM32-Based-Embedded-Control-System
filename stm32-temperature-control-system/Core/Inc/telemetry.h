#ifndef TELEMETRY_H
#define TELEMETRY_H
#include "stm32f1xx_hal.h"

void Telemetry_Init(UART_HandleTypeDef *huart);
void Telemetry_Send(uint32_t t_ms, float sp, float temp, float duty, uint8_t fault);
#endif

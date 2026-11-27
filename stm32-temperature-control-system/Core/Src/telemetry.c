#include "telemetry.h"
#include <stdio.h>

static UART_HandleTypeDef *uart;

void Telemetry_Init(UART_HandleTypeDef *huart)
{
    uart = huart;
    const char hdr[] = "t_ms,setpoint_C,temp_C,duty_pct,fault\r\n";
    HAL_UART_Transmit(uart, (uint8_t *)hdr, sizeof(hdr) - 1, 100);
}

/* integer formatting: avoids -u _printf_float, saves ~10 KB flash */
void Telemetry_Send(uint32_t t_ms, float sp, float temp, float duty, uint8_t fault)
{
    char buf[64];
    int32_t sp_c = (int32_t)(sp * 100.0f);
    int32_t tm_c = (int32_t)(temp * 100.0f);
    int32_t du_c = (int32_t)(duty * 10.0f);
    int n = snprintf(buf, sizeof(buf), "%lu,%ld.%02ld,%ld.%02ld,%ld.%01ld,%u\r\n",
                     (unsigned long)t_ms,
                     (long)(sp_c / 100), (long)(sp_c % 100),
                     (long)(tm_c / 100), (long)(tm_c % 100),
                     (long)(du_c / 10),  (long)(du_c % 10), fault);
    HAL_UART_Transmit(uart, (uint8_t *)buf, (uint16_t)n, 50);
}

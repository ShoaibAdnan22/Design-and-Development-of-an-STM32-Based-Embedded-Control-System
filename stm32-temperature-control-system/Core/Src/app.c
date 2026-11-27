/* Closed-loop temperature control - STM32F103C8T6 (Blue Pill)
 * LM35 -> ADC1_IN1 (PA1, DMA) -> PID @10 Hz -> TIM2_CH1 PWM (PA0) -> MOSFET heater
 * UART1 (PA9) CSV telemetry, PB0/PB1 setpoint up/down, PC13 status LED */
#include "app.h"
#include "main.h"
#include "pid.h"
#include "sensor.h"
#include "actuator.h"
#include "telemetry.h"

extern ADC_HandleTypeDef  hadc1;
extern TIM_HandleTypeDef  htim2;
extern TIM_HandleTypeDef  htim3;
extern UART_HandleTypeDef huart1;

#define CONTROL_DT_S     0.1f
#define SP_DEFAULT_C     45.0f
#define SP_MIN_C         20.0f
#define SP_MAX_C         70.0f
#define OVERTEMP_C       80.0f     /* hard safety cutoff (latched) */
#define SENSOR_MIN_C     -5.0f     /* open/short sensor detection  */
#define SENSOR_MAX_C     120.0f

#define KP 4.0f
#define KI 0.15f
#define KD 10.0f

static PID_Controller pid;
static volatile uint8_t tick_flag;
static float setpoint = SP_DEFAULT_C;
static uint8_t fault;
static uint8_t btn_up_prev = 1, btn_dn_prev = 1;
static uint32_t cycle;

void App_Init(void)
{
    PID_Init(&pid, KP, KI, KD, CONTROL_DT_S, 0.0f, 100.0f);
    Sensor_Start(&hadc1);
    Actuator_Init(&htim2, TIM_CHANNEL_1);
    Telemetry_Init(&huart1);
    HAL_TIM_Base_Start_IT(&htim3);          /* 100 ms control tick */
}

void App_TickISR(void) { tick_flag = 1; }

static void handle_buttons(void)
{
    uint8_t up = HAL_GPIO_ReadPin(BTN_UP_GPIO_Port, BTN_UP_Pin);
    uint8_t dn = HAL_GPIO_ReadPin(BTN_DN_GPIO_Port, BTN_DN_Pin);
    if (btn_up_prev && !up && setpoint < SP_MAX_C) setpoint += 1.0f;  /* falling edge */
    if (btn_dn_prev && !dn && setpoint > SP_MIN_C) setpoint -= 1.0f;
    btn_up_prev = up; btn_dn_prev = dn;
}

void App_Run(void)
{
    if (!tick_flag) return;
    tick_flag = 0;

    handle_buttons();
    float temp = Sensor_ReadTempC();
    float duty = 0.0f;

    if (temp > OVERTEMP_C || temp < SENSOR_MIN_C || temp > SENSOR_MAX_C) {
        fault = 1;                           /* latched until reset */
    }
    if (fault) {
        PID_Reset(&pid);
        Actuator_SetDuty(0.0f);
        HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);     /* fast blink = fault */
    } else {
        duty = PID_Update(&pid, setpoint, temp);
        Actuator_SetDuty(duty);
        if ((cycle % 5u) == 0u) HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin); /* 1 Hz heartbeat */
    }

    if ((cycle % 5u) == 0u)                  /* telemetry at 2 Hz */
        Telemetry_Send(HAL_GetTick(), setpoint, temp, duty, fault);
    cycle++;
}

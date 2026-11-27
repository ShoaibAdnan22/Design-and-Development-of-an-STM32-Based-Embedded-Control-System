#include "actuator.h"

static TIM_HandleTypeDef *pwm_tim;
static uint32_t pwm_ch;

void Actuator_Init(TIM_HandleTypeDef *htim, uint32_t channel)
{
    pwm_tim = htim; pwm_ch = channel;
    HAL_TIM_PWM_Start(htim, channel);
    Actuator_SetDuty(0.0f);
}

void Actuator_SetDuty(float percent)
{
    if (percent < 0.0f)   percent = 0.0f;
    if (percent > 100.0f) percent = 100.0f;
    uint32_t arr = __HAL_TIM_GET_AUTORELOAD(pwm_tim);
    __HAL_TIM_SET_COMPARE(pwm_tim, pwm_ch, (uint32_t)((percent / 100.0f) * (float)(arr + 1u)));
}

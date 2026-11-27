#ifndef APP_H
#define APP_H
void App_Init(void);       /* call once in main() after MX_xxx_Init() */
void App_Run(void);        /* call inside while(1) */
void App_TickISR(void);    /* call from HAL_TIM_PeriodElapsedCallback (TIM3, 10 Hz) */
#endif

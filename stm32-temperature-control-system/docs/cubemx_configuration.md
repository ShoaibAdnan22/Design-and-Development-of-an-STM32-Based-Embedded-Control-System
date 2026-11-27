# STM32CubeMX / CubeIDE configuration (STM32F103C8T6 "Blue Pill")

| Peripheral | Setting |
|---|---|
| RCC | HSE = Crystal/Ceramic resonator; SYSCLK = 72 MHz (PLL x9), APB1 = 36 MHz |
| SYS | Debug = Serial Wire |
| ADC1 | IN1 (PA1), Continuous conversion ENABLED, 71.5 cycles sampling, DMA1 Ch1: Circular, Half-Word |
| TIM2 | Clock source = Internal; Channel 1 = PWM Generation CH1 (PA0); Prescaler 71, Counter period 999 -> 1 kHz PWM |
| TIM3 | Internal clock; Prescaler 7199, Counter period 999 -> 10 Hz (100 ms); NVIC: TIM3 global interrupt ENABLED |
| USART1 | Asynchronous, 115200 8N1 (PA9 TX, PA10 RX) |
| GPIO PC13 | Output, user label `LED` |
| GPIO PB0 | Input, Pull-up, user label `BTN_UP` |
| GPIO PB1 | Input, Pull-up, user label `BTN_DN` |

Generate code, then copy the files from `Core/Inc` and `Core/Src` of this repo into the
project's `Core/Inc` and `Core/Src`, and paste the snippets from `Core/Src/main_user_code.txt`
into `main.c` (USER CODE blocks).

## Wiring
| Signal | Pin | Connects to |
|---|---|---|
| LM35 Vout | PA1 | LM35 pin 2 (power LM35 from 5 V; output stays below 3.3 V up to 150 C) |
| PWM out | PA0 | Gate of logic-level N-MOSFET (e.g. IRLZ44N) via 100 ohm; 10 k pulldown gate-source |
| Heater / fan | - | Drain side load (12 V, e.g. 10 ohm power resistor or 12 V fan), flyback diode across inductive loads |
| UART TX | PA9 | USB-TTL RX (115200) |
| Setpoint + | PB0 | Push-button to GND |
| Setpoint - | PB1 | Push-button to GND |
| Status LED | PC13 | On-board LED |

Common ground between Blue Pill, MOSFET source and 12 V supply is mandatory.

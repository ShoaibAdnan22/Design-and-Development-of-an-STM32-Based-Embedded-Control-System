# Design-Development-of-an-STM32-Based-Embedded-Control-System

Closed-loop **PID temperature controller** on an **STM32F103C8T6 (Blue Pill)**.
An LM35 sensor is sampled by ADC + DMA, a PID controller runs at a fixed 10 Hz,
and the output drives a MOSFET heater/fan through hardware PWM. Live CSV telemetry
is streamed over UART. Written in C with STM32 HAL.

## Features
- ADC1 + DMA circular buffer, 16-sample averaging (low CPU load, noise reduction)
- PID with derivative-on-measurement, filtered D term and conditional-integration anti-windup
- Deterministic 100 ms control loop from TIM3 interrupt (ISR only sets a flag)
- 1 kHz hardware PWM output (TIM2 CH1)
- Safety: latched over-temperature cutoff (80 C) and sensor open/short detection
- Setpoint adjustment with two push-buttons (20-70 C, 1 C steps)
- UART CSV telemetry (integer formatting - no float printf needed)
- Hardware-independent PID unit tests and closed-loop simulation that run on a PC

## Block diagram
```
LM35 -> ADC1 (DMA) -> 16-sample avg -> PID (10 Hz, TIM3) -> TIM2 PWM -> MOSFET -> Heater/Fan
                                         ^                                      |
                                  Setpoint buttons                    (thermal feedback)
                                         |
                              UART1 telemetry (CSV) -> PC
```

## Repository structure
```
stm32-temperature-control-system/
|-- Core/
|   |-- Inc/  app.h  pid.h  sensor.h  actuator.h  telemetry.h
|   `-- Src/  app.c  pid.c  sensor.c  actuator.c  telemetry.c  main_user_code.txt
|-- test/     test_pid.c
|-- docs/     cubemx_configuration.md  (+ images you add)
|-- results/  simulation.csv  pid_response.png
|-- .gitignore
|-- LICENSE
`-- README.md
```

## Build and flash
1. Create a CubeIDE project for STM32F103C8Tx using the settings in `docs/cubemx_configuration.md`.
2. Copy `Core/Inc/*` and `Core/Src/*.c` into the project; paste the snippets from `main_user_code.txt` into `main.c`.
3. Build, then flash via ST-Link. Open a serial terminal at 115200 baud.

## Run the PC tests / simulation
```
cd test
gcc -O2 -Wall -I../Core/Inc test_pid.c ../Core/Src/pid.c -o test_pid -lm
./test_pid
```

## Results
Simulated closed loop (first-order thermal plant: 60 C rise at 100 % duty, tau = 40 s,
ADC quantisation 0.08 C plus noise, gains Kp=4, Ki=0.15, Kd=10, dt=0.1 s):

| Metric | Result |
|---|---|
| Unit tests | 4 / 4 pass |
| Rise time (10-90 %), 25 -> 45 C | 28.5 s |
| Overshoot, 25 -> 45 C | 1.14 C (5.7 %) |
| 2 % settling time | 110.5 s |
| Steady-state error | 0.003 C |
| Ambient drop 25 -> 20 C at t = 300 s | min 43.98 C, back within 1 C of setpoint in under 1 s |
| Setpoint step 45 -> 55 C at t = 450 s | overshoot 0.58 C, steady-state error 0.05 C |

<img width="1350" height="900" alt="pid_response" src="https://github.com/user-attachments/assets/71529f22-6852-4b71-92b9-6bb801e221cc" />


> These are **simulation** results. Add your measured hardware log (UART CSV) and
> screenshot here once you test on the board, for example `results/hardware_log.csv`.

## Tech stack
STM32F103C8T6, STM32 HAL, STM32CubeIDE/CubeMX, C, LM35, N-MOSFET PWM drive, UART.

## License
MIT

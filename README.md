# STM32 Bare-Metal Rotary Encoder & RGB Controller

A bare-metal C implementation for the STM32F103 demonstrating hardware quadrature decoding and active-low GPIO control without HAL libraries.

## Features
* **Hardware Quadrature Decoding:** Utilizes TIM2 in Encoder Mode 3 to track position via silicon-level phase-shift calculation.
* **Active-Low GPIO Control:** Manages sinking currents for a Common Anode RGB LED.
* **State-Machine Logic:** Uses the encoder's push-button as a software-debounced master power toggle.
* **Direct Register Manipulation:** Configures clocks, GPIOs, and Timers via direct memory-mapped bitwise operations.

## Hardware & Pin Mapping
* **Microcontroller:** STM32F103
* **Input:** KY-040 Rotary Encoder
* **Output:** Common Anode RGB LED

| Component | STM32 Pin | Register Config |
|---|---|---|
| Encoder CLK (Ch A) | PA0 | Floating Input / Pull-up (TIM2_CH1) |
| Encoder DT (Ch B) | PA1 | Floating Input / Pull-up (TIM2_CH2) |
| Encoder SW (Button)| PB8 | Input Pull-up |
| RGB Red | PB5 | Output Push-Pull (Active-Low) |
| RGB Green | PB6 | Output Push-Pull (Active-Low) |
| RGB Blue | PB7 | Output Push-Pull (Active-Low) |
| RGB Common | 3.3V | N/A |

## Build Instructions
Written in standard C. Can be compiled using the `arm-none-eabi-gcc` toolchain or STM32CubeIDE. 

1. Create a blank STM32F103 project.
2. Replace the auto-generated `main.c` with the provided source file.
3. Compile and flash via ST-Link.

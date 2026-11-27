# STM32 remote-controlled robot cart

Firmware for a two-microcontroller robot cart built for the Embedded Systems course at Ashesi University (Sept to Dec 2025, team of two).

One STM32F0 board drives the cart. A second STM32F0 board is the remote control. The two talk over UART through a cable.

## What it does

- The remote has a keypad and an LCD. The keypad sends move commands (forward, reverse, left, right, stop) and the LCD shows the current command.
- The remote beeps each time a command is sent successfully.
- The cart holds a move until it is told otherwise. It lights a headlamp LED going forward and beeps in reverse.
- The cart shows its status for people on its own display.
- A self-test mode steps through every feature in turn: lights, beeps, a unique message and movement.
- A heartbeat LED on PA5 flashes the pattern `G_G_G___G_G____` (100 ms per step, timed by TIM14) while the cart is powered.

GPIO, timers, PWM, ADC, DMA, UART and I2C are configured at register level, with inline assembly where bit operations had to be exact.

## Layout

```
robotCart/   firmware for the cart: motors, lamps, display, heartbeat, UART
remoteMCU/   firmware for the remote: keypad, display, UART
```

Each folder holds the application sources. `stm32f0xx_hal_msp.c`, `stm32f0xx_it.c`, `syscalls.c`, `sysmem.c` and `system_stm32f0xx.c` are STM32CubeIDE-generated files and keep STMicroelectronics' licence headers.

## Building

These are source folders, not complete IDE projects. To build one, create an STM32CubeIDE project for your STM32F0 board, then copy the folder's `.c` and `.h` files into the project's `Core/Src` and `Core/Inc`, replacing the generated ones.

Portfolio: https://noell-z.github.io

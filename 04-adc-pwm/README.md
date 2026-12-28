# Lab 04: 12-Bit ADC Reading & 1 kHz Timer PWM LED Dimmer

Samples an analog potentiometer voltage on **`PA0` (`ADC1_IN0`, 12-bit: `0–4095`)** and dynamically scales **`TIM2 Channel 2` (`PA1`)** PWM duty cycle (`0–999` at 1 kHz) to control external LED brightness.

## Wiring

```text
Potentiometer:   3.3V --- (Pin 1) | PA0 --- (Wiper) | GND --- (Pin 3)
External LED:    PA1 ---> [ 220 Ω ] ---> (+) LED (-) ---> GND
```

## STM32CubeMX Configuration
- **ADC1**: Enable `IN0` (`PA0`), 12-bit resolution, right-aligned, single conversion polling mode.
- **TIM2**: Internal clock (72 MHz), Channel 2 = `PWM Generation CH2` (`PA1`), **Prescaler (`PSC`) = `71`** (1 MHz timer tick), **Counter Period (`ARR`) = `999`** (1 kHz PWM).

## Source Files
- [`Core/Src/main.c`](Core/Src/main.c)
- [`Core/Inc/main.h`](Core/Inc/main.h)

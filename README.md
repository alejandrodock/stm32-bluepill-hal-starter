# STM32 Blue Pill (STM32F103C8T6) — STM32CubeHAL Starter Labs

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![MCU: STM32F103C8T6](https://img.shields.io/badge/MCU-STM32F103C8T6%20(ARM%20Cortex--M3)-03234B.svg)](https://www.st.com/)
[![Framework: STM32CubeHAL](https://img.shields.io/badge/Framework-STM32CubeHAL-blue.svg)](https://www.st.com/en/embedded-software/stm32cube-mcu-mpu-packages.html)

A structured set of beginner-friendly embedded C projects for the **STM32F103C8T6 ("Blue Pill")** development board using **STM32CubeHAL** and an **ST-Link V2** SWD debugger. Designed to work seamlessly with both **VS Code (official STM32 extension + CMake)** and **STM32CubeIDE**.

---

## Board Pinout & Hardware Reference

| Functional Pinout Schematic | Quick Reference Pinout |
| :---: | :---: |
| ![STM32 Blue Pill Pinout](bluepill_pin.png) | ![STM32 Blue Pill Reference](bluepill_pinout.png) |

---

## Learning Progression & Hardware Overview

```mermaid
flowchart LR
  L1["01-blink\nGPIO Output (PC13)"] --> L2["02-gpio-input\nPull-Up Button (PA0 -> PC13)"]
  L2 --> L3["03-uart-echo\nUSART1 115200 8N1 (PA9/PA10)"]
  L3 --> L4["04-adc-pwm\n12-bit ADC1 (PA0) -> TIM2 PWM (PA1)"]
```

### SWD Wiring (ST-Link V2 → Blue Pill)

> **Warning — Dual Power Hazard:** When powering the board via the ST-Link V2 `3.3V` pin, **do not** connect the Blue Pill's micro-USB port to your PC simultaneously.

| ST-Link V2 Pin | Blue Pill Pin | Suggested Wire | Signal |
|---|---|---|---|
| **3.3V** | **3.3** | Red | 3.3 V Supply |
| **GND** | **GND** | Black | Common Ground |
| **SWCLK** | **DCLK / SWCLK** | Yellow | Serial Wire Clock |
| **SWDIO** | **DIO / SWDIO** | Green | Serial Wire Data |

Set **BOOT0 = `0`** and **BOOT1 = `0`** for normal Flash boot and ST-Link V2 debugging.

---

## Included Starter Labs

| # | Project Folder | Peripherals Covered | Summary |
|---|---|---|---|
| **01** | [`01-blink/`](01-blink/README.md) | `GPIO` (Output), `SysTick` | Blinks the onboard active-low `PC13` LED every 500 ms. |
| **02** | [`02-gpio-input/`](02-gpio-input/README.md) | `GPIO` (Input Pull-Up / Output) | Reads a push-button on `PA0` with internal pull-up and 10 ms debounce to drive `PC13`. |
| **03** | [`03-uart-echo/`](03-uart-echo/README.md) | `USART1` (`PA9`/`PA10`, 115200 8N1) | Sends an English welcome banner and echoes serial characters over a USB-to-TTL adapter. |
| **04** | [`04-adc-pwm/`](04-adc-pwm/README.md) | `ADC1` (`PA0`, 12-bit) + `TIM2` PWM (`PA1`, 1 kHz) | Maps a potentiometer reading (`0–4095`) to LED brightness (`0–999` CCR duty cycle). |

---

## Author & License

Developed by **Ivan Alejandro Mendoza Mendoza** (`iamendoza@ieee.org`). Licensed under the [MIT License](LICENSE).

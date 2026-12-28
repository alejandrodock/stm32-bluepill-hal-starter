# Lab 01: Onboard LED Blink (Active-Low `PC13`)

Verifies your STM32 toolchain, compiler, and ST-Link V2 debugger by toggling the STM32 Blue Pill's onboard LED connected to **`PC13`**.

## Hardware Note: Active-Low LED
On the Blue Pill board, the LED cathode connects to `PC13` and its anode connects to `3.3 V` through a series resistor:
- `GPIO_PIN_RESET` (`0`) turns the LED **ON**.
- `GPIO_PIN_SET` (`1`) turns the LED **OFF**.

## STM32CubeMX Configuration
1. Set **`PC13`** → `GPIO_Output`.
2. In **System Core → GPIO → PC13**:
   - **GPIO output level**: `High` (LED initially OFF)
   - **GPIO mode**: `Output Push Pull`
   - **Pull-up / Pull-down**: `No pull-up and no pull-down`
   - **User Label**: `LED_INTERNO`
3. Under **System Core → SYS**, set **Debug** to `Serial Wire`.

## Source Files
- [`Core/Src/main.c`](Core/Src/main.c)
- [`Core/Inc/main.h`](Core/Inc/main.h)

# Lab 02: Digital GPIO Input (Push-Button with Internal Pull-Up)

Reads a push-button on **`PA0`** using the STM32's internal pull-up resistor and controls the onboard active-low LED on **`PC13`**.

## Wiring

```text
[ PA0 ] --------o  o-------- [ GND ]
             Push-Button
```

With the internal pull-up enabled:
- **Released**: `PA0` reads `GPIO_PIN_SET` (`1`) → LED OFF.
- **Pressed**: `PA0` reads `GPIO_PIN_RESET` (`0`) → LED ON (with 10 ms software debounce).

## STM32CubeMX Configuration
- **`PA0`** → `GPIO_Input`, **Pull-up**, User Label `BOTON`.
- **`PC13`** → `GPIO_Output`, initial output `High`, User Label `LED_INTERNO`.

## Source Files
- [`Core/Src/main.c`](Core/Src/main.c)
- [`Core/Inc/main.h`](Core/Inc/main.h)

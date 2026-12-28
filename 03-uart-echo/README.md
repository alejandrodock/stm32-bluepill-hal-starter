# Lab 03: Serial UART Echo (`USART1`, 115200 8N1)

Configures **`USART1`** (`PA9` TX / `PA10` RX) to send a startup banner and echo every received byte back to a PC serial terminal via a USB-to-TTL adapter.

## Wiring (USB-to-TTL Adapter)

| USB-TTL Pin | Blue Pill Pin | Role |
|---|---|---|
| **GND** | **GND** | Common ground |
| **RXD** | **PA9** (`USART1_TX`) | MCU transmit → PC receive |
| **TXD** | **PA10** (`USART1_RX`) | PC transmit → MCU receive |

> **Warning:** When powered via ST-Link V2, leave the USB-TTL `3.3V`/`5V` power pin disconnected.

## STM32CubeMX Configuration
- **Connectivity → USART1 → Asynchronous**
- **115200 bps**, **8 data bits**, **No parity**, **1 stop bit**.

## Source Files
- [`Core/Src/main.c`](Core/Src/main.c)
- [`Core/Inc/main.h`](Core/Inc/main.h)

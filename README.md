# TTGO T-Display LCD Demo

Arduino sketch for TTGO T-Display ESP32 v1.1 with ST7789 240x135 LCD.

## Features

- Shows a simple title on the LCD
- Displays an increasing seconds counter
- Left button `GPIO35`: changes background color
- Right button `GPIO0`: resets the counter

## Hardware

- TTGO T-Display ESP32, back marking `2019-6-28 v1.1`
- USB data cable

## Arduino Setup

Install:

- ESP32 board package
- `TFT_eSPI` library

In `TFT_eSPI/User_Setup_Select.h`, enable:

```cpp
#include <User_Setups/Setup25_TTGO_T_Display.h>
```

and disable the default:

```cpp
//#include <User_Setup.h>
```

## Pins

| Function | GPIO |
| --- | --- |
| TFT MOSI | 19 |
| TFT SCLK | 18 |
| TFT CS | 5 |
| TFT DC | 16 |
| TFT RST | 23 |
| TFT backlight | 4 |
| Left button | 35 |
| Right button | 0 |

## Upload Example

```powershell
arduino-cli compile --fqbn esp32:esp32:esp32 .
arduino-cli upload -p COM5 --fqbn esp32:esp32:esp32 .
```

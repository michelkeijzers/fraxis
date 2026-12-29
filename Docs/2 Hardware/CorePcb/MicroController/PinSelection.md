# ESP32 S3 PIN SELECTIONS

## Goal

Select the pin selections for the ESP32 S3.

## Background

These pins match the firmware settings in `main/M00_System/DeviceSettings.hpp`.

## PINOUT

| GPIO Pin | Function | Notes |
| -- | -- | -- |
| GPIO4 | PASSIVE_BUZZER | Passive buzzer output |
| GPIO10 | SPI_CS | microSD chip select |
| GPIO11 | SPI_MOSI | SPI MOSI |
| GPIO12 | SPI_SCLK | SPI clock |
| GPIO13 | SPI_MISO | SPI MISO |
| GPIO14 | I2S_DOUT | I2S data out |
| GPIO15 | TM1637_CENTRAL_PANEL_DATA | Central panel TM1637 data |
| GPIO16 | TM1637_PLAYER_1_DATA | Player 1 TM1637 data |
| GPIO17 | TM1637_PLAYER_2_DATA | Player 2 TM1637 data |
| GPIO18 | WS2812_DATA | WS2812 LED strip data |
| GPIO19 | I2S_BCLK | I2S bit clock |
| GPIO20 | I2S_WS | I2S word select |
| GPIO21 | I2S_DIN | I2S data in |
| GPIO38 | I2C_SDA | I2C data |
| GPIO39 | I2C_SCL | I2C clock |
| GPIO40 | MCP23017_INTERRUPT | MCP23017 interrupt |
| GPIO41 | TM1637_CLOCK | Shared TM1637 clock |

## Pin check

- The pin check accepts GPIO 1-21 and GPIO 26-48.
- GPIO0 is rejected because it is a boot strapping pin.
- GPIO22-25 do not exist on the ESP32-S3 and are rejected.
- GPIO26-37 are not used because many modules use them for flash or PSRAM.
- GPIO49 and higher do not exist and are rejected.
- Unlisted GPIO pins are free.

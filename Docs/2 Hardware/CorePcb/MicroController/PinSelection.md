# ESP32 S3 PIN SELECTIONS 

## Goal

Select the pin selections for the ESP32 S3.

## Background

The following pins need to be allocated:

- Led matrices/strips:
    - LED_STRIP_DATA_CP_3V3
    - LED_STRIP_DATA_P1_3V3
    - LED_STRIP_DATA_P2_3V3

- SPI
    - SPI_CS_MICRO_SD_CARD
    - SPI_MOSI
    - SPI_SCK
    - SPI_MISO

- I2C
    - I2C_SDA_3V3
    - I2C_SCL_3V3

- TM1637s (three separate clock lines, see [TM1637 Clock Pins](../../Modules/Tm1637s/ClockPinsDD.md)):
    - P1_TM1637_CLK
    - P1_TM1637_DIN
    - P2_TM1637_CLK
    - P2_TM1637_DIN
    - CP_TM1637_CLK
    - CP_TM1637_DIN

- Audio:
    - PASSIVE_BUZZER
    - I2S_MAX98357A
    - I2S_INMP441_DIN
    - I2S_BCLK
    - I2S_WS_LRCLK

- Distance sensors
    - HC_SR04_TRIGGER_LEFT
    - HC_SR04_TRIGGER_RIGHT
    - HC_SR04_ECHO_P1_LEFT
    - HC_SR04_ECHO_P1_RIGHT
    - HC_SR04_ECHO_P2_LEFT
    - HC_SR04_ECHO_P2_RIGHT

- UART
    - UART_SUB_TX (Sub ESP, GPIO47, edge pad J49)
    - UART_SUB_RX (Sub ESP, GPIO48, edge pad J48)
    - UART0 on GPIO43/44 goes to the dev board USB-UART bridge (PC link)

## PINOUT 

| Pin | GPIO Pin | Function | Conflicts | Consequences/Reason
| -- | -- | -- | -- | --
| 1, 2 | 3V3 | NC | - | No 3V3 needed 
| 3 | EN/RESET | NC | - | No need, handled by development board
| 4 | GPIO4 | PASSIVE_BUZZER | - | 
| 5 | GPIO5 | HC_SR04_ECHO_P2_RIGHT | - 
| 6 | GPIO6 | P1_TM1637_DIN | -
| 7 | GPIO7 | P2_TM1637_DIN | -
| 8 | GPIO15 | CP_TM1637_DIN | -
| 9 | GPIO16 | I2S_BCLK | -
| 10 | GPIO17 | P1_TM1637_CLK | -
| 11 | GPIO18 | I2S_MAX98357A | -
| 12 | GPIO8 | I2C_SDA_3V3  | -
| 13 | GPIO3 | I2C_SCL_3V3 | JTAG strapping pin (floating by default) | Only sampled if EFUSE_STRAP_JTAG_SEL is burned. No on-board pull-up; module pull-ups hold SCL at 3V3 during boot. No I2C module may hold SCL low at reset. |
| 14 | GPIO46 | P2_TM1637_CLK | Strapping pin (weak pull-down; boot mode and ROM messages) | Remove the pull-up resistor from the TM1637 module CLK line so GPIO46 stays low at reset. GPIO46 must be low for Joint Download Boot (GPIO0 = 0). |
| 15 | GPIO9 | CP_TM1637_CLK  | -
| 16 | GPIO10 | SPI_CS_MICRO_SD_CARD | -
| 17 | GPIO11 | SPI_MOSI | -
| 18 | GPIO12 | SPI_SCK  | -
| 19 | GPIO13 | SPI_MISO | -
| 20 | GPIO14 | LED_STRIP_DATA_P2_3V3 | -
| 21 | 5V | 5V | USB power | Do not connect a USB cable to the USB port at the same time. |
| 22, 23, 24 | GND | GND | -
| 25 | GPIO19 | USB D- | Used for USB-JTAG/Serial debugging and downloading
| 26 | GPIO20 | USB D+ | Used for USB-JTAG/Serial debugging and downloading
| 27 | GPIO21 | LED_STRIP_DATA_P1_3V3 | -
| 28 | GPIO47 | UART_SUB_TX | -
| 29 | GPIO48 | UART_SUB_RX | -
| 30 | GPIO45 | HC_SR04_ECHO_P2_LEFT | VDD_SPI strapping pin | The divider and idle-low HC-SR04 echo hold the pin low during boot, which selects 3.3 V flash (EFUSE_VDD_SPI_FORCE = 0). |
| 31 | GPIO0 | I2S_WS_LRCLK | Boot strapping pin | R17 (10 kΩ) pulls the pin to 3V3 so it is high during boot (SPI boot). The chip also has a weak internal pull-up. |
| 32, 33, 34 | GPIO35, GPIO36, GPIO37 | Octal PSRAM | Octal PSRAM | Do not use
| 35 | GPIO38 | LED_STRIP_DATA_CP_3V3 | -
| 36 | GPIO39/MTCK | I2S_INMP441_DIN | JTAG pin | Not a strapping pin. Pad JTAG is not used; USB-Serial/JTAG is used for debugging. |
| 37 | GPIO40/MTDO | HC_SR04_ECHO_P1_LEFT | JTAG pin | Not a strapping pin. Pad JTAG is not used; USB-Serial/JTAG is used for debugging. |
| 38 | GPIO41/MTDI | HC_SR04_ECHO_P1_RIGHT | JTAG pin | Not a strapping pin. Pad JTAG is not used; USB-Serial/JTAG is used for debugging. |
| 39 | GPIO42/MTMS | MCP23017_INT_AB | JTAG pin | Not a strapping pin. Pad JTAG is not used; USB-Serial/JTAG is used for debugging. |
| 40 | GPIO2 | HC_SR04_TRIGGER_RIGHT | -
| 41 | GPIO1 | HC_SR04_TRIGGER_LEFT | -
| 42 | GPIO44/U0RXD | UART0 | Dev board USB-UART | Do not use; connected to the dev board USB-UART bridge. |
| 43 | GPIO43/U0TXD | UART0 | Dev board USB-UART | Do not use; connected to the dev board USB-UART bridge. |
| 44 | GND | GND | -

## See also

- [ESP32 Pin Management](../../../3%20Software/Framework/Esp32S3PinMapping.md)
- [CORE PCB CONNECTORS](../Connectors.md)
- [I2C Channel Collision](../I2c/Channels.md)
- [GY-521 PIN OUIT](../../Modules/Gy521Gyroscope/Pinout.md)
- [TM1637 CLOCK PINS](../../Modules/Tm1637s/ClockPinsDD.md)

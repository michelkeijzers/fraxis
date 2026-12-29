# 3V3 Power

## Goal

How to provide 3V3 power.

## Background

The following items need to be powered with 3.3V: 

| Item | Location | Current Average (mA) | Comments
| -- | -- | -- | -- | 
| Micro SD Card | Core PCB | 110 | During writing *1
| INMP441 | Enclosure | 2.2 | Typical at 3.3 V; 2.5 mA maximum |
| LEDs connected to MCP23017 | Enclosure | 50 | See [MCP 23017 LEDs Resistors DD](../Modules/Mcp23017GpioExtender/LedsResistorsDD.md)
| GY-521/MPU-6050 Gyroscope | PCB | 6 | 
| DS3231 RTC | PCB | 0.3
| I2C External pull-up resistors *2 | PCB | 0 | Negligible
| TOTAL | - | <170 |

*1 Most 1 or 2 GB microSD cards are designed for continuous current of 100 mA. The module itself needs 10 mA.
*2 Although no external pull-up resistors are used manually, I2c modules have pull-up resistors.

The ESP32 will be powered from 5V.

Note that 50 mA for the LEDs can be spared if transistors are used to drive the LEDs with 5V.

## Options

1. All 3.3V power from the ESP32 dev board
2. Splitting 3.3V modules between ESP32 and Power PCB 3.3V
3. All 3.3V power from the Power PCB 3.3V

## Pros and Cons

Power from the Power PCB is typically cleaner than from the ESP32 board.

## Decision

Option 3 is selected. Power from the Power PCB is typically cleaner than from the ESP32 board.

## Consequences

An LDO (low drop out) voltage regulator is needed to lower the voltage from 5V to 3.3V providing enough current needed.

## AMS1117 

Specs and calculations:
- Current capacity: 800 mA continuous
- Heat dissipation: dropping 5.0 to 3.3V gives 1.7V drop. At 200 mA current consumption this is 1.7V * 0.2A = 0.34W, meaning it will get slightly warm in SOT-223 format, let alone in DIP format. No heat sink is needed.

- Dropout voltage is 1.1 to 1.3V, while an input of 5V gives a headroom of around 1.7V.
- Output capacitor ESR can be a problem, but to prevent this a 22 µF tantalum or electrolytic capacitor on the output (or a 10–47 µF electrolytic + a 100 nF ceramic), and a 10 µF capacitor on the input will be used.

Since 22 uF tantalum capacitors are not present, the following capacitors will be used:

| Capacitor | Input / Output | Type | Placement 
| -- | -- | -- | -- 
| 10-47 uF, e.g. 10 uF | Input | Electrolytic | Manual soldering
| 0.1 uF | Input | Ceramic | PCBA
| 22 uF | Output | Electrolytic | Manual soldering 
| 0.1 uF | Output | Ceramic | PCBA

The biggest capacitor should be placed on the output part.

## See also

- [POWER ADAPTER](PowerAdapterCurrentUsage.md)
- [POWER ADAPTER SELECTION](PowerAdapterSelection.md)
- [EDGE PADS OR TERMINAL BLOCKS](EdgePadsOrTerminalBlocksDD.md)

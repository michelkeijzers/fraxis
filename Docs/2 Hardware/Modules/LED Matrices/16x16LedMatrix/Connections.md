# 16x16 LED Matrix Connections

## Connections

The following list show the connections of the pre-made WS2812 16x16 LED matrix.
Place the matrix upside down with the IN pin on the bottom left.
You can see five groups from bottom left to top right. These groups are virtually named A (bottom left), B, C, D, E (top right).

| Group | Pin | Meaning | Connect to
| -- | -- | -- | --
| A | IN | Data In signal | LED strip 16x16 Data
| A | - | GND | GND LED strip 16x16
| A | + | 5V | 5V LED strip 16x16
| B | unnamed left | NC / Backup Data *1 | (do not connect)
| B | unnamed right | NC / Backup Data *1 | (do not connect)
| B | DI | DI/DO | (do not connect)
| B | - | GND | (do not connect)
| B | + | 5V | (do not connect)
| C | - | GND, power injection | GND LED strip 16x16
| C | + | 5V, power injection  | 5V LED strip 16x16
| D | unnamed left | NC / Backup Data *1 | (do not connect)
| D | unnamed right | NC / Backup Data *1 | (do not connect)
| D | DI | DI/DO | (do not connect)
| D | - | GND | (do not connect)
| D | + | 5V | (do not connect)
| E | + | 5V | 5V LED strip 16x16
| E | - | GND | GND LED strip 16x16
| E | DO | Data out | (do not connect)

*1 Unused on WS2812, used by manufacturer to keep WS2513/15 boards equal.

## See also

- [16x16 LED Matrix Capacitors DD](CapacitorsDD.md)
- [5x72 LED Strips Layout Order DD](../5x72LedStrips/LayoutOrderDD.md)
- [LED MATRICES CURRENT CONSUMPTION](../CurrentConsumptionDD.md)
- [ESP32 S3 PIN SELECTIONS](../../../CorePcb/MicroController/PinSelection.md)

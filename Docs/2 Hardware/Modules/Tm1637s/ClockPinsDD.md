# TM1637 CLOCK PINS

## Goal

Find the best way to handle the clock pins.

## Background

It is not safe to use a shared clock pin for the three TM1637s because the wire length is too long. Therefore, each TM1637 will have their own pin.

## Options

1. Three ESP32 pins
2. MCP23017
3. 74HC595
4. ESPHome trick

## Pros and Cons

| Property | Option 1 | Option 2 | Option 3 | Option 4 | Comment |
| -- | -- | -- | -- |
| ESP pin usage | + | +++++ | +++++ | +++++
| Timing issues | +++++ | + | + | ++

## Decision

Option 1
Timing issues are unwanted. 
Three separate TM1637 clock signals will be used on the ESP32.

## Consequences

### GPIO00 Usage

GPIO00 is assigned to I2S WS LRCLK to make place for a TM1637 clock.
- GPIO00 is a strapping pin.
- WS/LRCLK does not have a high frequency, not in MHz level as I2S BCLK. 
- WS is an output, no input changing the pin during boot.
- A pull-up resistor to 3V3 is added.

- REQUIRED TEST: Check if booting still works (automatically or with boot button).

## GPIO46 Usage
 
 GPIO46 is used as TM1637 clock.
 - GPIO46 is a strapping pin
 
 REQUIRED: Remove the pull up resistor from CLK from the TM1637.

## See also

- [TM1637s SELECTIONS](Selections.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)
- [ENCLOSURE TOP VIEW](../../Enclosure/TopView.md)

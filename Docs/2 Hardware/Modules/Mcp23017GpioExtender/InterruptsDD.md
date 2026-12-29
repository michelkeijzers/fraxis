# MCP23017 INTERRUPTS DD

## Goal

Finding out if/which interrupts pin to use.

## Background

For the joystick and system button, interrupts can be used to prevent polling.

## Options

1. No interrupt pins
2. One interrupt pin
3. Two interrupt pins

## Pros and Cons

| Property | Option 1 | Option 2 | Option 3 | Comment |
| -- | -- | -- | -- | -- 
| Polling Prevention | - | +++++ | +++++ 
| Number of pins needed on ESP32 | +++++ | +++ | +

## Decision

Option 2 is selected. There is not much advantage of using two interrupts and it also would cost one additional ESP32 pin.

## Consequences

Interrupt handler in software needed.

## See also

- [MCP23017 INPUT PULL-UP RESISTORS DD](InputPullupResistorsDD.md)
- [MCP23017 LEDs Resistors](LedsResistorsDD.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)
- [GPIO EXPANDER SELECTION](../../../1%20System/GpioExpanderSelectionDD.md)
- [MCP23017 SOFTWARE DEBOUNCING](../../../3%20Software/HardwareModules/Mcp23017/SoftwareDebouncing.md)

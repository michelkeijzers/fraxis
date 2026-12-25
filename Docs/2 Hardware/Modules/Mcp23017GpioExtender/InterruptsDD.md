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

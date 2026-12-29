# JOYSTICKS SELECTION

## Goal

What joysticks to use?

## Background

For the arcade games, each player will use a joystick.

## Options

1. USB Joystick
2. Retro Joystick

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Easy Connection | +++ | ++ | 
| Possibilities | +++++ | + |
| Cost | ++ | ++ |
| Software Easiness | + | +++++ |

## Decision

Because USB joysticks cause issues like the need for multiple (at least two) USB ports and having one free for other purposes (such as flashing), the easiest is to use retro style joystick.

The Atari 2600 (replacement) joysticks can be easily bought from AliExpress, has 5 micro switches and can handle rough handling. 

This joystick uses a standard DB9 connector which can be easily attached using a panel mount for DB9.

## Consequences

- DB9 panel mounts needed
- This joystick can cause (though light) debouncing thus software debouncing is necessary.

## See also

- [MCP23017 INPUT PULL-UP RESISTORS DD](../Mcp23017GpioExtender/InputPullupResistorsDD.md)
- [GPIO EXPANDER SELECTION](../../../1%20System/GpioExpanderSelectionDD.md)
- [MCP23017 SOFTWARE DEBOUNCING](../../../3%20Software/HardwareModules/Mcp23017/SoftwareDebouncing.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)

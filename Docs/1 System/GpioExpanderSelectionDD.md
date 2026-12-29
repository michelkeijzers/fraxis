# GPIO EXPANDER SELECTION

## Goal

Finding a suitable GPIO expander.

## Background

The following buttons/LEDS need to be supported:

| Item | Signals | Amount | Priority | 
| -- | -- | -- | -- 
| Joystick Player 1 | Up, Right, Down, Left, Button | 5 | Must Have
| Joystick Player 2 | Up, Right, Down, Left, Button | 5 | Must Have
| System Button | - | 1 | Must Have
| LED player 1, 2 | - | 2 | Nice to have
| Menu LEDs | Select, Play/Pause, Setup | 3 | Optional

Totalling to 16 signals.

## Options

1. MCP23017
2. 74HC595 + 74HC165 combination
3. MCP23017 + 74HC595 combination

## Pros and Cons

| Property | Option 1 | Option 2 | Option 3 | Comment |
| -- | -- | -- | -- | -- | 
| IO Pins | +++++ | +++ | 
| Number of ICs/modules needed | 1 | 2 | 2
| Cost | ++++ | ++ | +++
| PCB space | ++++ | ++++  | +++++
| Interrupt support | Yes | No | Yes
| Number of ESP32 Pins | +++++ | ++ 

## Decision

Option 1 is selected.
Reasons: interrupt support is very nice to have (not possible on 74HC165 and two MCP23017 are too PCB space consuming).

- MCP23017: All inputs (joysticks, system button)

There is already an I2C bus and SPI bus available.

## Consequences

None.

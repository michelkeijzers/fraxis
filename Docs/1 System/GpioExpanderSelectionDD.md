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
2. 74HC595 + 74HC565 combination

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| IO Pins | +++++ | +++ | 
| Number of ICs/modules needed | 1 | 2 
| Cost | ++++ | ++ 
| PCB space | +++++ | ++ 

## Decision

Option 1 is selected, using an MCP23017 with I2C support.

Usage of 74HC595 + 74HC565 would result in needing one of each and the unused pins would be wasted. Also, the number of IO pins needed is important.

## Consequences

MCP23017 I2c will be intalled.

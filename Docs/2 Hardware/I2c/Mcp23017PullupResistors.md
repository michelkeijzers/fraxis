# MCP23017 Pullup Resistors

## Goal

Which resistors to use for the MCP23017 inputs? 

## Background

The following inputs are connected to the MCP23017:
- 2 joysticks (Atari 2600) type:
  - Each having 5 inputs (up, right, down, left, button)
- System button

| Item | Trace length | Inside wire length | Cable length
|-----------|-------------|----------| ------------- | 
| Joystick input | 5 cm |  20 cm | 100 cm
| System button | 5 cm | 30 cm | 0 cm |

The joystick cables are obviously connected to the joystick. 
Between the inside wire length and joystick cables is a DB9 connector (default joystick input).

## Options Considered

1. Using internal MCP23017 pull-up resistors (which is 100 kΩ)
2. Using external pull-up resistors.

## Pros and Cons

The internal MCP23017 pull-up resistor and wire lengths are not negligible.

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Current | ++++ | + |  Less current, but not important
| EMI/Crosstalk | ++ | ++++ | 
| PCB space | +++++ | + | 
| Contact rigidity | ++ | +++++ |
| Accidental shortcut | +++++ | + |

## Decision

Option 2, as the EMI/crosstalk outweighs other properties.

Regarding the value:
- 1 kΩ: maximum immunity against noise/leak current, around 3.3 mA at press. GOod for less knobs and lots of EMI.
- 2.2 kΩ: Best allround value. Strong enough for a longer wire, well within sink capacity of knob/gnd return.
- 4.7 kΩ: Lower current, but less forgiving in a busy 9mm MDF enclosure than 2.2 kΩ.

Instead of separate 4.7 kΩ resistors, networks (arrays) will be used. 
Note that at JLCPCB, the following resistor networks are basic parts
- 1 kΩ
- 4.7 kΩ
- 10 kΩ

# MCP23017 INPUT PULL-UP RESISTORS DD

## Goal

Which resistors to use for the MCP23017 inputs? 

## Background

The following inputs are connected to the MCP23017:
- 2 joysticks (Atari 2600) type:
  - Each having 5 inputs (up, right, down, left, button)
- System button
- 5 LEDs

## Pin limitations

On the MCP23017, GPA7 and GPB7 are output only. Do not connect buttons or sensors to these pins. The safe button inputs are GPA0-GPA6 and GPB0-GPB6 (14 pins).

The button input map is:

| MCP23017 pin | Bit | Function |
|---|---:|---|
| GPA0 | 8 | Player 1 up |
| GPA1 | 9 | Player 1 down |
| GPA2 | 10 | Player 1 button |
| GPA3 | 11 | Player 1 left |
| GPA4 | 12 | Player 2 up |
| GPA5 | 13 | Player 2 button |
| GPA6 | 14 | Player 1 right |
| GPB0 | 0 | Player 2 right |
| GPB1 | 1 | Player 2 left |
| GPB2 | 2 | Player 2 down |
| GPB6 | 6 | System button |

Required board change: swap the system button with the pause LED on GPB6/GPB7, and swap the player 2 button with the setup LED on GPA5/GPA7. Until this swap is done, the board wiring does not match this map.


| Item | Trace length | Inside wire length | Cable length
|-----------|-------------|----------| ------------- | 
| Joystick input | 5 cm |  20 cm | 100 cm
| System button | 5 cm | 30 cm | 0 cm |
| Leds | 5 cm | 30 cm | 0 cm |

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

Out of these values, 1 kΩ will be used, because 2.2 kΩ is not a basic part in JLCPCB and current is not an issue. 

## Consequences

When 1 kΩ resistors are used, the current per input is 3.3V / 1 kΩ = 3.3 mA. 
Per joystick maximum 3 inputs can be active (e.g. left/right cannot be active simultaneously). For two joysticks this results in 2 * 3 * 3.3 mA = 19.8 mA
For the system button it is one times 3.3 mA = 3.3 mA
For the 5 leds, the maximum current is limited to 10 mA per led, resulting in 50 mA.
This totals to 19.8 + 3.3 + 50 = 73.1 mA

The MCP2301 can handle 25 mA per pin and 125 mA total which is way within limits.

See: [MCP23017 LEDs Resistors DD](./LedsResistorsDD.md)

## See also

- [MCP23017 LEDs Resistors](LedsResistorsDD.md)
- [MCP23017 INTERRUPTS DD](InterruptsDD.md)
- [GPIO EXPANDER SELECTION](../../../1%20System/GpioExpanderSelectionDD.md)
- [JOYSTICKS SELECTION](../Joysticks/Selection.md)
- [MCP23017 SOFTWARE DEBOUNCING](../../../3%20Software/HardwareModules/Mcp23017/SoftwareDebouncing.md)

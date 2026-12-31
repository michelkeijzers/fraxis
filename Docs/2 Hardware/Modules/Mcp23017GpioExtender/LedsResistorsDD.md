# MCP23017 LEDs Resistors

## Goal

Which resistors to use for the LEDs connected to the MCP23017.

## Background

The following 3 mm LEDs are used:

| LED function | Color |
|-----------|---------- | 
| Player 1 | Green | 
| Player 2 | Green | 
| Select | Green | 
| Play/Pause 1 | Yellow | 
| Setup | Blue | 

In [MCP23017 Pull-up Resistors DD](InputPullupResistorsDD.md) it has been decided that 50 mA will be used for LEDs connected to the MCP23017. To make it easier, 10 mA per LED will be used.

GPA7 and GPB7 are output only on the MCP23017. They are used for LEDs and must not be used for button inputs.

## Decision

| LED function | MCP23017 pin | Color | Forward voltage | Calculation | Resistor value | Closes resistor value
|-----------|---------- | -- | -- |  -- | -- |
| Player 1 | GPB4 | Green | 2.0 - 2.2 | (3.3 - 2.1) / .01 | 120 Ω | 120 Ω
| Player 2 | GPB3 | Green | 2.0 - 2.2 | (3.3 - 2.1) / .01 | 120 Ω | 120 Ω
| Select | GPB5 | Green | 2.0 - 2.2 | (3.3 - 2.1) / .01 | 120 Ω | 120 Ω
| Play/Pause 1 | GPB7 (output only) | Yellow | 2.0 - 2.1 | (3.3 - 2.05) / 0.01 | 125 Ω | 150 Ω
| Setup | GPA7 (output only) | Blue | 2.9 - 3.1 | (3.3 - 3.0) / 0.01 | 30 Ω | 33 Ω

Measure with a multimeter the actual current.

## Consequences

- The pause LED uses GPB7 and the setup LED uses GPA7. The system button moves to GPB6 and the player 2 button moves to GPA5.


## See also

- [MCP23017 INTERRUPTS DD](InterruptsDD.md)
- [3V3 Power](../../MainPower/3V3Power.md)
- [POWER ADAPTER](../../MainPower/PowerAdapterCurrentUsage.md)

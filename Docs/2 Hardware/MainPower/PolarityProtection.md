# POLARITY PROTECTION

## Goal

Find suitable polarity protection for all/most components.

## Background

5V/10A is quite a lot, so polarity protection is needed.

## Options

1. Schottky Diodes
2. MOSFETs

## Pros and Cons

| Property | Schottky Diode | MOSFET | Comment |
| -- | -- | -- | -- |
| PCB space | +++++ | +++ | 
| High current (for LED matrices) | - | +++++ 
| Voltage drop | + | +++++ | for 1N5819 about 0.4V *1

*1 This is on the edge for the LCD2004 and HC-SR04 modules.

## Decision

MOSFETs will be used for the high current 5V lines, i.e. the LED matrices.
For the MOSFETs, the IRLZ44N is suitable.

Note: The IRLZ44N will not fit easily into a breadboard, use pin headers underneath.

## Consequences

None

## See also

- [Main Power Board PCB](BoardPcb.md)
- [FUSES SELECTION](FusesSelectionDD.md)
- [POWER ADAPTER](PowerAdapterCurrentUsage.md)

# I2C Level Shifter

## Goal

Finding out which transistor to use for I2C level shifting.

## Background

See [I2c Level Shifter DD](LevelShifterDD.md).

##  Options Considered

1. BSS138 transistor
2. 2N7002 transistor

##  Pros and Cons

The BSS138 is currently at JLCPCB an extended promotional part, while the 2N7002 is a basic part.

Both are specified ok to be used within I2C level shifting.

## Decision

Option 2

## Consequences

None.

## See also

- [I2C Channel Collision](Channels.md)

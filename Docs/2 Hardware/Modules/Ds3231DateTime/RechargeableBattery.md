# DS3231 Rechargeable Battery

## Goal

Find out if the rechargeable battery of a DS3231 module has an issue.

## Background

Some DS3231 modules are designed to charge a LIPO battery and placing a non rechargeable battery inside such as a CR032 can deform the battery with serious consequences. These are ZS-042 models.

Tests:
- Checked for a 201 (200 ohm) resistor. Not found, thus likely not a ZS-042 model.
- Silkscreen description shows 'DS3231 for PI', mostly meaning it is a non ZS-042 model.

##  Options Considered

1. Keep the current battery
2. Insert a rechargeable LIR032 battery.

## Decision

Option 1

Since the model is not a ZS-042 the existing battery is safe to use and no need for a LIPO battery. 

## Consequences

No battery replacement needed.

## See also

- [DS3231 Battery Age](BatteryAge.md)
- [I2C Channel Collision](../../CorePcb/I2c/Channels.md)

# DS3231 Battery Age

## Goal

Find out if the battery is still ok.

## Background

The battery needs to be 2.3V to backup the date/time.

A multimeter test measured 3.31 V.

##  Options Considered

1. Keep the current battery
2. Replace the battery

## Decision

Alternative 1. 

The voltage is sufficient.

## Consequences

No battery replacement needed.

## See also

- [DS3231 Rechargeable Battery](RechargeableBattery.md)
- [I2C Channel Collision](../../CorePcb/I2c/Channels.md)

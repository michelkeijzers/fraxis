# LCD2004 LCD Selection

## Goal

What size to use for the LCD, 16x02, 20x04 etc?

## Background

The menu will be shown on the LCD display. 
It also will be used for high scores, settings, and optionally (non arcade) games, tools and utilities making use of the LCD display.

## Options

1. 16x02
2. 20x04
3. Other

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Enclosure size | ++++ | ++ |
| Cost | ++++ | ++ |
| Amount of information | ++ | +++++ 

## Decision

Option 2 (20x04) will be selected, because it is important that enough information can be shown.

Obscure sizes such as 40x04 are too expensive and unnecessary.

To make it look cooler, a blue version will be used.

An PCF8574 LCD I2C module will be used to prevent using too many ESP32 pins.

## Consequences

Slightly bigger enclosure size.

## See also

- [I2C Channel Collision](../../CorePcb/I2c/Channels.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)
- [Main Power Board PCB](../../MainPower/BoardPcb.md)

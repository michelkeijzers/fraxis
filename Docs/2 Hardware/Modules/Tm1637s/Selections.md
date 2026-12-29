# TM1637s SELECTIONS

## Goal

Selecting the right TM1637 seven digits displays.

## Background

The displays should display the score, time or other info depending on the game or utility.

## Options

1. Three 4 digit displays
2. One 4 digit display and two 6 digit displays
3. Three 6 digit displays

## Pros and Cons

| Property | 3 x 4 | 1 x 4 + 2 x 6 | 3 x 6 | Comment |
| -- | -- | -- | -- | --
| Cost | ++++ | +++ | ++
| Size | ++++ | +++ | ++
| Score showing (6 digits) | + | +++ | ++++
| Time Display | + | +++++ | + 

## Decision

Option 2.

The 6 digits displays will typically be used for the score for each player, giving a value of `0` - `999,999`.
The 4 digit central display will have a colon so a time between `00:00` and `23:59` can be displayed.

Also, instead of the normal small digits, for players able to see the digits clearly, larger displays are used: 0.56" instead of 0.36".

## Consequences

- Because of bigger displays, more enclosure top plate space is needed.

## See also

- [TM1637 CLOCK PINS](ClockPinsDD.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)
- [ENCLOSURE TOP VIEW](../../Enclosure/TopView.md)

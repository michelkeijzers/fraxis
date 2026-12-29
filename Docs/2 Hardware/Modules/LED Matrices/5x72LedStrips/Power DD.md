# 5x72 LED STRIPS POWER DD

## Goal

Finding the best way to power the LEDs.

## Background

There are 5 x 72 = 360 LEDs.

## Options

1. 5V and GND at the beginning only
2. 5V and GND at the beginning and end
3. 5V and GND at each LED strip

## Pros and Cons

| Property | Option 1 | Option 2 | Option 3 | Comment |
| -- | -- | -- | -- | -- 
| Color shift reduction | + | ++ | +++++ 
| Solder easiness | +++++ | ++++ | + 
| Cost | +++++ | ++++ | +

## Decision

Option 3 will be selected.
Color shifting should be reduced at all cost.

However, only a single 22 AWG wire can be used for 5V and GND to each side, thus 4 in total.

## Consequences

### Voltage Drop

Assuming:
- Wires 50 cm (which is longer than in reality, 1 meter back and forth including GND)
- Powering from both sides, meaning around 1.25 A per wire.
- CCA wires (copper clad aluminum, having a 1.6 higher resistance)

| Wire Size | Resistance | Voltage Drop 
| -- | -- | --
| 22 AWG | 0.106 Ω | 0.13 V
| 18 AWG | 0.042 Ω | 0.05 V

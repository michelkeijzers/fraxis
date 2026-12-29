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

However, each LED strip gets a separate 18 AWG wire for 5V and a separate 18 AWG wire for GND, thus 10 wires in total.

## Consequences

### Voltage Drop

Assuming:
- Wires 50 cm (a conservative worst case: real wires are around 30 cm and max 40 cm; 1 meter back and forth including GND)
- Powering each LED strip separately, meaning around 1.05 A per wire.
- CCA wires (copper clad aluminum, having a 1.6 higher resistance)

| Wire Size | Resistance | Voltage Drop 
| -- | -- | --
| 22 AWG | 0.106 Ω | 0.11 V
| 18 AWG | 0.042 Ω | 0.04 V

## See also

- [5x72 LED Strips Capacitors DD](CapacitorsDD.md)
- [5x72 LED Strips Layout Order DD](LayoutOrderDD.md)
- [LED MATRICES CURRENT CONSUMPTION](../CurrentConsumptionDD.md)
- [POWER ADAPTER](../../../MainPower/PowerAdapterCurrentUsage.md)
- [Main Power Board PCB](../../../MainPower/BoardPcb.md)

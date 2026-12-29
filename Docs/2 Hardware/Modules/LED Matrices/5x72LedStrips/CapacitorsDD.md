# 5x72 LED STRIPS CAPACITORS

## Goal

Check what capacitors are needed for the 5x72 LED strips.

## Background

On the Power board there are capacitors, but also capacitors are needed close to the 5x72 LED strips.

## Options/Pros/Cons

Too many, see decision.

## Decision

Assumed the wires are 18 AWG.
The distance is around 30 cm, with a maximum of 40 cm.

  - A capacitor of 1,000 uF on both sides 
  - A smaller 100 uF decoupling capacitor on both sides

## Consequences

Capacitors need to be installed not on the PCB but near the LED strips ends.

## See also

- [5x72 LED Strips Power DD](Power%20DD.md)
- [5x72 LED Strips Layout Order DD](LayoutOrderDD.md)
- [16x16 LED Matrix Capacitors DD](../16x16LedMatrix/CapacitorsDD.md)
- [LED MATRICES CURRENT CONSUMPTION](../CurrentConsumptionDD.md)

# 16x16 LED MATRIX CAPACITORS

## Goal

Check what capacitors are needed for the two 16x16 LED matrix.

## Background

On the Power board there are capacitors, but also capacitors are needed close to the 16x16 LED matrix boards.

## Options/Pros/Cons

Too many, see decision.

## Decision

Assumed the wires are 18 AWG.
Depending on the length of the wires the capacitor needs are different:

- Distance/wires of 30 - 40 cm:
  - A capacitor of 470-1000 uF is needed, minimum 6.3 or 10V, preferably low ESR.
  - Optionally a smaller 100 uF decoupling capacitor, although mostly there is already on installed on the board.
- Distance/wires of 10 cm:
  - A capacitor of 220-470 uF, minimum 6.3 or 10V, preferably low ESR. 
  - Optionally a smaller 100 uF decoupling capacitor, although mostly there is already on installed on the board.

Note that a 2,200 uF is not needed because it would increase the inrush current.

## Consequences

Capacitors need to be installed not on the PCB but near the LED matrices.

## See also

- [16x16 LED Matrix Connections](Connections.md)
- [5x72 LED Strips Capacitors DD](../5x72LedStrips/CapacitorsDD.md)
- [LED MATRICES CURRENT CONSUMPTION](../CurrentConsumptionDD.md)
- [POWER ADAPTER](../../../MainPower/PowerAdapterCurrentUsage.md)

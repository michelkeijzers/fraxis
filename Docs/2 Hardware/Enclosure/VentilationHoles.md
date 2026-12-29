# ENCLOSURE VENTILATION HOLES DD

## Goal

Finding out places/sizes of ventilation holes.

## Background

Mostly the power adapter, but also the MAX98357A amplifier and ESP32 can generate some heat.

## Options

Flexible

## Pros and Cons

N.a.

## Decision

Heat rises, so not only holes on the bottom should be used.
Also, holes in the top plate also is not wanted, because it is gathers dust and moisture easier.

Therefore holes will be drilled in:
- Bottom plate:
    - 20 Holes on various locations, where 10 holes will be beneath the power supply. 
    - Because the air needs to be able to reach it, the device will be put on rubber feet (Dutch: rubbervoetjes) of around 5-10 mm.
- Sides
    - 24 holes in total across the two long sides (12 per side):
        - 3 Holes on the long sides near the power adapter on both sides, both low and high (so 12 in total)
        - Other 6 are spread around the remaining long sides of the enclosure.

## Consequences

- The system will be about 1 cm higher due to the rubber feet.
- A fan is not needed.

## See also

- [ENCLOSURE TOP VIEW](TopView.md)
- [Main Power Board PCB](../MainPower/BoardPcb.md)
- [POWER ADAPTER](../MainPower/PowerAdapterCurrentUsage.md)

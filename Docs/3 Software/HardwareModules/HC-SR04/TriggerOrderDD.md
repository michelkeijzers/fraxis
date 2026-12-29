# HC-SR04 TRIGGER ORDER DD

## Goal

Find the best trigger order.

## Background

The HC-SR04 modules will be placed on the long sides near the left and right edge.
The opposite sides will not collide with reflections.

Because triggers are in opposite sides of the system, two modules on opposite sides can be triggered at the same time.

![alt text](image.png)

1: Player 2 Right
2: Player 2 Left
3: Player 1 Left
4: Player 1 Right

## Options

1. Trigger left of each player first (diagonal, thus positions 2 and 3), than right modules of each player (diagonal, thus positions 1 and 4)
2. Trigger One side of each player first (opposite, thus positions 1 and 3), than right modules of each player (opposite, thus positions 2 and 4)

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Collision prevention | ++++ | ++ |

## Decision

Option 1.
Main reason:
- Assuming the system is standing next to a wall, than the sensors at the wall side triggering simultaneously have a higher chance to collide with each other.

## Consequences

None.

## See also

- [HC-SR04 MODULES](Modules.md)
- [HC-SR04 ENCLOSURE LOCATION](../../../2%20Hardware/Modules/HC-SR04/EnclosureLocation.md)
- [ESP32 S3 PIN SELECTIONS](../../../2%20Hardware/CorePcb/MicroController/PinSelection.md)

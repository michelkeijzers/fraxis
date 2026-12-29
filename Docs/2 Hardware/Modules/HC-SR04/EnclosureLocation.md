# HC-SR04 ENCLOSURE LOCATION

## Goal

Finding the best location for the four HC-SR04 modules.

## Background

There are four HC-SR04 modules to be installed, 2 for each player.

## Options

1. Long side, horizontal
2. Long side, vertical

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Ghost measurement prevention | +++++ | ++ |  *1
| Reflections prevention | +++++ | ++ |  *1
| Horizontal distance | +++ | +++++ | *2

*1: When the module is too low above the table, like less than 5 cm, there is a high chance of reflections/ghost measurements.
*2: More horizontal distance results in better gesture information as the sensors are further apart.

## Decision

Option 1, as the prevention for reflections and ghost measurements is more important.

Because of the pin header, there is only one orientation to place the HC-SR04.
Place the HC-SR04 modules as high as possible (meaning directly underneath the top plate).

The modules will be placed as far as possible apart.

## Consequences

- Along the edges, make modules visible on the top plate not too close to the edge to prevent collision with the HC-SR04 modules.

## See also

- [HC-SR04 VOLTAGE DIVIDER](VoltageDivider.md)
- [ENCLOSURE TOP VIEW](../../Enclosure/TopView.md)
- [HC-SR04 MODULES](../../../3%20Software/HardwareModules/HC-SR04/Modules.md)
- [HC-SR04 TRIGGER ORDER DD](../../../3%20Software/HardwareModules/HC-SR04/TriggerOrderDD.md)

# EDGE PADS OR TERMINAL BLOCKS

## Goal

Selecting the connections on the power PCB.

## Background

For the following signals, connection types need to be found including wiring:

- 5V/GND from AC to 5V adapter
- 5V/GND to led strip matrices
- 5V/GND to external components
- 5V/GND to Core PCB
- 3.3V/GND to Core PCB

## Options

1. Terminal Blocks
2. Edge Pads + copper strip

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Current Handling | +++++ | +++++ | 5mm 2 pads for 10A will be better
| Safety | +++++ | +++++ | 5V 10A can be touched by hands
| PCB space | ++ | +++++ | Protoboard already has edge pads

## Decision

Option 2

For all signals, including 5V/10A edge pads will be good, as long there is a strip/copper wire soldered over the edge pads.

## Consequences

Copper wires need to be soldered over the edge pads, at least for the 5V/GND from the power adapter and LED matrices.

## See also

- [Main Power Board PCB](BoardPcb.md)
- [CORE PCB CONNECTORS](../CorePcb/Connectors.md)
- [ESP32 S3 PIN SELECTIONS](../CorePcb/MicroController/PinSelection.md)

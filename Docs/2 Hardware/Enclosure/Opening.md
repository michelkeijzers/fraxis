# ENCLOSURE OPENING

## Goal

How to open the bottom plate?

## Background

When the device needs to be connected to a PC or opened up for maintenance/debugging or other reasons, the bottom plate should be openable.

## Options

1. Sliding plate/openings
2. Rotatable opening
3. Bottom plate removal

## Pros and Cons

| Property | Option 1 | Option 2 | Option 3 | Comment |
| -- | -- | -- | -- | --
| Manufacturing easiness | + | ++ | +++++ 
| Cost | ++ | +++ | +++++

## Decision

Option 3 is selected.
Option 1 is hard to create.
Option 2 needs metallic rotating parts.
Option 3 needs just screws or other ways like magnets.

However, magnets are a bit flimsy, so screws are used. Because of MDF, washers will be needed. This will not be an issue, as the device stands on rubber feet so the washers will not touch the table it stands on.

## Consequences

Because the bottom plate is fully removable, installing components on the bottom plate would cause issues:

- The bottom plate would carry more weight (power adapter).
- All wiring from the ESP32 and/or power adapter would need to span from the fixed top plate to the removable bottom plate.
- Creating longer wires means more wear, more noise and other electric issues.

Therefore, all components will be placed upside down on the bottom side of the top plate of the enclosure. This means all wires will be solid and can be as short as possible, without the need for moving space.

## See also

- [ENCLOSURE TOP VIEW](TopView.md)
- [Main Power Board PCB](../MainPower/BoardPcb.md)
- [ENCLOSURE CONSTRUCTION MATERIALS DD](ConstructionMaterialsDD.md)

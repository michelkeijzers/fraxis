# 5x72 LED STRIPS LAYOUT ORDER DD

## Goal

Check how the led strips will be laid out.

## Background

-

## Options

Options:
1: Left to right
2: Zig Zag

## Pros/Cons

| Property | Option 1 | Option 2 | Remarks
| -- | -- | -- | -- 
| Shortest path | + | +++++ | 

## Decision

Zig zag is best, meaning the end of each led strip has the shortest route to the beginning of the next led strip. Below is the layout:

```
DATA IN ──►  [Strip 1 Begin] ───── L E D   S T R I P   1 ───────► [Strip 1 End  ] ──┐
                                                                                    │
         ┌── [Strip 2 End  ] ◄──── L E D   S T R I P   2 ──────── [Strip 2 Begin] ◄─┘
         │
         └─► [Strip 3 Begin] ───── L E D   S T R I P   3 ───────► [Strip 3 End  ] ──┐
                                                                                    │
         ┌── [Strip 4 End  ] ◄──── L E D   S T R I P   4 ──────── [Strip 4 Begin] ◄─┘
         │
         └─► [Strip 5 Begin] ───── L E D   S T R I P   5 ───────► [Strip 5 End  ] ──► (DATA OUT/NC)
```

## Consequences

Software wise it is slightly more complicated as the even/uneven led strips have now different LED indices.

## See also

- [5x72 LED Strips Power DD](Power%20DD.md)
- [5x72 LED Strips Capacitors DD](CapacitorsDD.md)
- [LED MATRICES SELECTION DD](../../../../1%20System/LedMatricesSelectionDD.md)
- [ENCLOSURE TOP VIEW](../../../Enclosure/TopView.md)

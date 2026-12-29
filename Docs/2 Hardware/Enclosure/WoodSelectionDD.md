# ENCLOSURE WOOD SELECTION DD

## Goal

Finding good wood to construct the enclosure.

## Background

See [Construction Materials DD](ConstructionMaterialsDD.md).

## Options

1. Hard wood
2. MDF
3. Combination

## Pros and Cons

| Property | Option 1 | Option 2 | Option 3 | Comment |
| -- | -- | -- | -- | --
| Strength | +++++ | ++ | +++++ 
| Cost | + | +++++ | ++++

## Decision

Option 3.

MDF is cheap, but strong enough when used with so called rib cages.
These are needed as around 50 cm length will bent the MDF when pressed on hard. 
Also the MDF needs to be of certain thickness, around 10 mm.

## 9mm MDF

Availability 

| Shop | Length (mm) | Width (mm) | Thickness (mm) | Color | Properties | Price (€) | Link
| -- | -- | -- | -- | -- | -- | -- | --
| Praxis | 122 | 61 | 9 | Brown | Untreated | 6.49
| Karwei | 122 | 61 | 9 | Brown | Untreated | 7.29
| Hornbach | 122 | 61 | 9 | White | Primed | 9.50 | [Link](https://www.hornbach.nl/p/silva-mdf-prime-plaat-2-zijdig-wit-gegrond-122x61-cm-9-mm/12538834/)
| Praxis | 122 | 61 | 8 | White | Primed | 18.39
| Praxis | 244 | 122 | 9 | Brown | PEFC 70% mix, not primed | 19.79
| Karwei | 122 | 61 | 10 | White | Treated | 19.99
| Gamma | 122 | 61 | 10 | White | foiled, smooth, both sides | 19.99
| Gamma | 122 | 61 | 9 | White | foiled, smooth, both sides, primed | 20.50
| Karwei | 122 | 61 | 9 | White | Primed | 20.50

The third item from Hornbach seems best suitable.

## MDF Size

Is 61 x 122 cm enough? Total area: 7,442 cm²

| Location | Amount | Length (cm) | Width (cm) | Area (cm²) | Comments
| -- | -- | -- | -- | -- | --
| Top, Led Strips | 1 | 61 | 15 | 915 | Overlapping with next
| Top, Panel | 1 | 61 | 15 | 915 | 
| Long sides | 2 | 61 | 10 | 1,220 
| Short sides | 2 | 25 | 10 | 500
| Bottom | 1 | 61 | 25 | 1,525
| **Total** | | | | 5,075

So it should fit in 7,442 cm², but let's check the cuts:

```
│             61 cm              │
┌────────────────────────────────┤
│ Top, Led strips                │ 15 cm
├────────────────────────────────┤
│ Top Panel                      │ 15 cm
├────────────────────────────────┤
│ Long side, left                │ 10 cm
├────────────────────────────────┤
│ Long side, right               │ 10 cm
├────────────────────────────────┤
│ Short side, left + right       │ 10 cm
├────────────────────────────────┤
│ Bottom                         │ 25 cm
└────────────────────────────────┘
Total:                             85 cm
```

Total height: 85 cm out of 122 cm.
Conclusion: around 70% used.

Note that the length of the system is 61 cm, meaning no additional saw cuts are needed. The total height is still 85 cm.

## Ribs

Ribs (Dutch: verstevigingslat/panlat) need to be used as the construction will bent when pressed on. 

Grenen (English: pine) is preferred above vuren (English: spruce/whitewood/Norway spruce).

One example that could be used is:

| Shop | Length (mm) | Width (mm) | Thickness (mm) | Material | Properties | Price (€) | Link
| -- | -- | -- | -- | -- | -- | --  | --
| Hornbach | 2700 | 18 | 7 | Grenen | - | 2.15 | [Link](https://www.hornbach.nl/p/schaaflat-grenen-b-x-d-x-l-18-x-7-x-2700-mm/8740409/)

Especially the height of 69 mm can be beneficial to be used as (internal) height.

## Consequences

- The enclosure will be bigger as the MDF alone is already around 10 mm wide.
- Using glue is preferred above screws.
- When using screws (for the bottom plate), so called (flat/fender/penny) washers (Dutch: Sluitringen or carrosserieringen).
- When primed MDF is used, it is preferred to be sanded before ribs are glued on, otherwise the glue sticks to the primer instead of the wood.
- Length of the system becomes 61 cm (excluding side plates), thus 63 cm.

## See also

- [ENCLOSURE WOODWORKING MACHINES DD](WoodworkingMachinesDD.md)
- [ENCLOSURE PAINTING](PaintingDD.md)
- [ENCLOSURE TOP VIEW](TopView.md)
- [ENCLOSURE OPENING](Opening.md)

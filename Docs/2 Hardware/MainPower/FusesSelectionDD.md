# FUSES SELECTION

## Goal

Find a suitable way to protect the internal components against over-current.

## Background

There is already a fuse in the 220V IEC320 switch.
However, due to the 220V to 5V adapater, it is best to protect the other components too.

The best place would be on the Power PCB.

## Options

1. No fuse
2. One overall fuse
3. Multiple fuses

## Pros and Cons

| Property | Option 1 | Option 2 | Option 3 | Comment |
| -- | -- | -- | -- | -- 
| Protection | - | ++ | +++++
| Cost | +++++ | +++ | +
| PCB space | +++++ | +++ | + 

## Decision

Option 3. 
Despite higher cost and PCB space, the protection is more important. 

Since there will be several parts inside, there will be three fuses used:

1. 1 for the two 16x16 LED matrices
2. 1 for the 5x72 LED matrix
3. 1 for the ESP32/core PCB.

For the first two fuses 5A will suffice, for the third one a 1A fuse.

Since only fast blow fuses are present, those will be used. Slow blow fuses would be better, but a 5A fast blow should be ok.

### Inrush current of capacitors

Note that the inrush currents for the 2x1000 uf capacitors or the LED strips will not cause the current to go over 5A (for more than a few ms), at least not within 10 ms which is longer than the led strips or capacitor charging.

The fuses are placed in fuse holders for easy replacement.

## Consequences

The following fuses will be installed on the power PCB:
- Two 5A fast blow fuses including fuse holders
- One 1A fast blow fuse including fuse holder

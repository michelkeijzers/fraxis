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

### Core fuse rail

The power PCB design uses fuse F3 between the 5 V supply and the 5V_LOW_CURRENT rail (edge pads J4 and J7). This rail feeds all low-current 5 V loads and the AMS1117 3.3 V regulator (J8), which feeds the 3.3 V loads:

| Component | Avg (mA) | Peak (mA) | Source |
| -- | --: | --: | -- |
| ESP32-S3 | 100 | 150 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| MicroSD card | 30 | 150 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| ICs (MCP23017, 74AHCT125) | 10 | 20 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| PCB | 10 | 10 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| 3x TM1637 | 90 | 150 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| LCD2004 | 50 | 80 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| Passive buzzer | 0 | 121 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| 4x HC-SR04 | 30 | 64 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| 3W 4R speaker (MAX98357A) | 250 | 1,000 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| 5x 3 mm LEDs | 25 | 50 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| GY-521 gyroscope | 6 | 6 | [3V3 Power](3V3Power.md) |
| DS3231 RTC | 0.3 | 0.3 | [3V3 Power](3V3Power.md) |
| INMP441 microphone | 2.2 | 2.5 | [3V3 Power](3V3Power.md) |
| **Total** | **603.5** | **1,803.8** | |

The average load is about 0.60 A. The peak is about 1.80 A, mostly from the 1 A peak of the 3W speaker amplifier. The hardware design uses a **2 A** fast blow fuse (F3). A 1 A fuse is too small because the peak is above 1 A.

For the first two fuses 5A will suffice, for the third one a 2A fuse.

Since only fast blow fuses are present, those will be used. Slow blow fuses would be better, but a 5A fast blow should be ok.

### Inrush current of capacitors

Note that the inrush currents for the 2x1000 uf capacitors or the LED strips will not cause the current to go over 5A (for more than a few ms), at least not within 10 ms which is longer than the led strips or capacitor charging.

The fuses are placed in fuse holders for easy replacement.

## Consequences

The following fuses will be installed on the power PCB:
- Two 5A fast blow fuses including fuse holders
- One 2A fast blow fuse including fuse holder

## See also

- [Main Power Board PCB](BoardPcb.md)
- [POLARITY PROTECTION](PolarityProtection.md)
- [POWER ADAPTER](PowerAdapterCurrentUsage.md)
- [POWER ADAPTER SELECTION](PowerAdapterSelection.md)

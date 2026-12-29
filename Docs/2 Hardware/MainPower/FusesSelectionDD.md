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

The third fuse feeds the ESP32 and the components on the core PCB:

| Component | Avg (mA) | Peak (mA) | Source |
| -- | --: | --: | -- |
| ESP32-S3 | 100 | 150 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| MicroSD card | 30 | 150 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| ICs (MCP23017, 74AHCT125) | 10 | 20 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| PCB | 10 | 10 | [Power Adapter Current Usage](PowerAdapterCurrentUsage.md) |
| GY-521 gyroscope | 6 | 6 | [3V3 Power](3V3Power.md) |
| DS3231 RTC | 0.3 | 0.3 | [3V3 Power](3V3Power.md) |
| **Total** | **156.3** | **336.3** | |

The total peak is about 0.34 A. A 1 A fast blow fuse gives enough margin. If the 3.3 V LDO is fed from this rail, add the 3.3 V loads from [3V3 Power](3V3Power.md) (less than 170 mA average); the total is still below 1 A.

The I2S amplifier, displays, buzzer, HC-SR04 sensors and 5x 3 mm LEDs are not on this fuse. If they are moved to this rail, the peak becomes about 1.8 A and a 2 A fuse is needed.

For the first two fuses 5A will suffice, for the third one a 1A fuse.

Since only fast blow fuses are present, those will be used. Slow blow fuses would be better, but a 5A fast blow should be ok.

### Inrush current of capacitors

Note that the inrush currents for the 2x1000 uf capacitors or the LED strips will not cause the current to go over 5A (for more than a few ms), at least not within 10 ms which is longer than the led strips or capacitor charging.

The fuses are placed in fuse holders for easy replacement.

## Consequences

The following fuses will be installed on the power PCB:
- Two 5A fast blow fuses including fuse holders
- One 1A fast blow fuse including fuse holder

## See also

- [Main Power Board PCB](BoardPcb.md)
- [POLARITY PROTECTION](PolarityProtection.md)
- [POWER ADAPTER](PowerAdapterCurrentUsage.md)
- [POWER ADAPTER SELECTION](PowerAdapterSelection.md)

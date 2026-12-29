# PASSIVE BUZZER LOCATION DD

## Goal

Decide where to place the passive buzzer.

## Background

No remarks.

## Options

1. On the PCB
2. On the enclosure top

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Easiness | +++++ | ++ |
| Audio | +++ | +++++ 
| Manufacture easiness | +++++ | ++ 
| PCB space | ++ | +++++ |
| Enclosure space | +++++ | ++

## Decision

Option 1

The volume reduction is about 3 to 6 dB due to resonance muffling, vibration damping and inside the enclosure. 

Audio quality/volume is not that important as the I2S takes care of the music/audio quality.
The buzzer is mainly used for simple UI notifications.

## Consequences

## See also

- [Passive Buzzer (hardware selection)](PassiveBuzzer.md)
- [ENCLOSURE TOP VIEW](../../Enclosure/TopView.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)
- [Passive Buzzer (software)](../../../3%20Software/HardwareModules/PassiveBuzzer/PassiveBuzzer.md)

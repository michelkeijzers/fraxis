# PASSIVE BUZZER

## Goal

Finding out what additional components to use with a passive buzzer.

## Background

A passive buzzer is best driven by a 5V signal, for higher volume. 
Also, otherwise it would be less audible compared to the I2S speaker. 
Therefore, a transistor is needed. 

| Source | Assumptions | dB @ 10 cm | Approx SPL @ 30 cm |
| --- | --- | --- | --- |
| **MAX98357A + 3 W / 4 Ω speaker** | ~86 dB @ 1 W / 1 m, driven near 3 W @ 5 V (+4.8 dB power gain → ~90.8 dB @ 1 m) | ~111 dB (theoretical) / ~100–106 dB (realistic) | ~101 dB (theoretical) / ~91–97 dB (realistic) |
| **Passive buzzer @ 3.3 V** | Typical small magnetic buzzer (often rated ~75 dB @ 10 cm) | 75 dB | ~65.5 dB |
| **Passive buzzer @ 5 V** | +3.6 dB vs 3.3 V (20 × log10(5 / 3.3) ≈ 3.6 dB) | ~78.6 dB | ~69 dB |

For protection, a flyback diode is needed.

## Passive Buzzer

A passive buzzer is capable of generating tones on different frequencies.

The internal coil is typically 41.3 Ω at 5V. This resistance is measured with a multimeter.

The peak current (on-pulse) is 121 mA (5V / 41.3 Ω).

The average current at 50% PWM duty cycle is around 60 mA.

## Transistor

Typically a 2N2222 is used. However this is not a basic part at JLCPCB, therefore a (S)S9013 is used. 
S9013 JLCPCB part number: C2146, SOT-23.

Both transistors need (as does a 2N2222) a 1 kΩ base current limiter.

## Flyback Diode

A 1N4148 flyback diode is placed across the buzzer. 
Alternatives are 1N400X or a Schottky diode like 1N5819.

## See also

- [PASSIVE BUZZER LOCATION DD](PassiveBuzzerLocationDD.md)
- [SOUND](../../../1%20System/Sound.md)
- [Passive Buzzer (software)](../../../3%20Software/HardwareModules/PassiveBuzzer/PassiveBuzzer.md)
- [Passive Buzzer (software module)](../../../3%20Software/SoftwareModules/PassiveBuzzer.md)
- [POWER ADAPTER](../../MainPower/PowerAdapterCurrentUsage.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)

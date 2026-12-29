# I2S MICROPHONE SELECTION

## Goal

Select the I2S microphone for the FRAXIS system.

## Background

The [Sound](../../../1%20System/Sound.md) decision selects I2S for both sound output and microphone input. The microphone is used as an extra input for demos, games and tools, for example for volume-reactive effects.

An I2S microphone gives a digital audio signal. It connects to the I2S bus of the ESP32-S3 and does not need an external analog amplifier or ADC.

The microphone is placed in the centre panel of the enclosure, behind a small grille. See [Top View](../../Enclosure/TopView.md).

## Options

1. INMP441 I2S MEMS microphone module
2. Analog microphone module with external ADC

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Interface | +++++ | ++ | Option 1 uses the I2S bus directly |
| Component count | +++++ | ++ | Option 2 needs an extra ADC or amplifier |
| Noise sensitivity | +++++ | +++ | A digital I2S signal is less sensitive to noise on the PCB |
| Availability | +++++ | +++ | The INMP441 is a common module |
| PCB space | +++++ | +++ | The layout space for the module is about 2 x 2 cm |

## Decision

Option 1 is selected: the INMP441 I2S microphone module.

Reasons:
- It is a digital I2S microphone and uses the I2S interface that the system already has for the speaker.
- It needs no external analog amplifier or ADC.
- It is a common and small module.

## Specifications

The INMP441 is an omnidirectional MEMS microphone with an I2S digital output. These facts come from the INMP441 datasheet (InvenSense/TDK DS-INMP441-00).
- Supply voltage: 1.62 to 3.63 V (3.3 V is used in this design), see [3V3 Power](../../MainPower/3V3Power.md)
- Supply current at 3.3 V: 2.2 mA typical, 2.5 mA maximum
- Output data: 24-bit two's complement I2S, 64 SCK cycles per stereo frame
- Sample rate (WS): 7.8 to 50 kHz (the system uses 16 kHz)
- Sensitivity: -26 dBFS typical at 94 dB SPL, 1 kHz
- Signal-to-noise ratio: 61 dBA typical
- Frequency response: 60 Hz to 15 kHz (-3 dB points)
- System audio format: 16 bit, 16 kHz, mono (the microphone gives 24-bit data), see [RTOS](../../../3%20Software/Framework/Rtos.md) and [SRAM usage](../../../3%20Software/Framework/SramUsage.md)
- Mono use: the L/R channel select pin is tied to GND to select the left channel. Only one channel is used.
- Enclosure footprint: about 2 x 2 cm, see [Top View](../../Enclosure/TopView.md)

## Connections

| I2S signal | ESP32-S3 pin |
| -- | -- |
| I2S_WS / LRCLK | GPIO0 |
| I2S_BCLK | GPIO16 |
| I2S_INMP441_DIN | GPIO39 |
| L/R channel select | GND (left channel) |
| VDD | 3.3 V |
| GND | GND |

The microphone shares the I2S clock and word-select lines with the MAX98357A amplifier. The microphone data line is a separate input. See [Pin Selection](../../CorePcb/MicroController/PinSelection.md).

## Consequences

- A 2 x 2 cm opening with a small grille is needed in the centre panel of the enclosure, see [Top View](../../Enclosure/TopView.md).
- The microphone uses a 3.3 V supply (within its 1.62 to 3.63 V range), see [3V3 Power](../../MainPower/3V3Power.md).
- Audio input uses the I2S bus together with the amplifier.
- A microphone volume setting is stored in permanent storage, see [Permanent Storage](../../../3%20Software/Framework/PermanentStorage.md).

## See also

- [I2S AMPLIFIER SELECTIONS](AmplifierSelection.md)
- [I2S SPEAKER SELECTION DD](SpeakerSelectionDD.md)
- [MONO OR STEREO DD](MonoOrStereoDD.md)
- [I2S SPEAKER BOX DESIGN DD](SpeakerBoxDesignDD.md)
- [SOUND](../../../1%20System/Sound.md)
- [3V3 Power](../../MainPower/3V3Power.md)
- [ENCLOSURE TOP VIEW](../../Enclosure/TopView.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)
- [RTOS](../../../3%20Software/Framework/Rtos.md)
- [Permanent Storage](../../../3%20Software/Framework/PermanentStorage.md)

# PASSIVE BUZZER (SOFTWARE MODULE)

## Goal

Describe the software side of the passive buzzer.

## Background

The system has a passive buzzer for simple beeps, in addition to the I2S speaker. See [Sound](../../1%20System/Sound.md) and the hardware documents listed below.

- Hardware selection: [Passive Buzzer (hardware selection)](../../2%20Hardware/Modules/PassiveBuzzer/PassiveBuzzer.md)
- Location: [Passive Buzzer Location DD](../../2%20Hardware/Modules/PassiveBuzzer/PassiveBuzzerLocationDD.md)
- Frequency range: [PASSIVE BUZZER](../HardwareModules/PassiveBuzzer/PassiveBuzzer.md)

## Functionality

- Generate single tones at a selected frequency and for a selected time.
- Use frequencies around the resonance spot of the buzzer (about 2.4 kHz) for the best volume.
- Play short beeps for start-up, menu feedback and simple retro game effects.
- The buzzer is switched on and off with a PWM signal. The hardware uses an S9013 transistor driver and a flyback diode.
- Only one tone can play at a time.
- Sound must stop when an application stops.

## Notes

- The buzzer is not used for music or speech. Those use the I2S speaker.
- The software layers for this module follow [Modules.md](../Framework/Modules.md). The planned work per layer is listed in [TodoList.md](../../4%20ProjectAdministration/TodoList.md).

## See also

- [PASSIVE BUZZER](../HardwareModules/PassiveBuzzer/PassiveBuzzer.md)
- [Passive Buzzer (hardware selection)](../../2%20Hardware/Modules/PassiveBuzzer/PassiveBuzzer.md)
- [Passive Buzzer Location DD](../../2%20Hardware/Modules/PassiveBuzzer/PassiveBuzzerLocationDD.md)
- [SOUND](../../1%20System/Sound.md)
- [RTOS](../Framework/Rtos.md)
- [Modules](../Framework/Modules.md)
- [ESP32 S3 PIN SELECTIONS](../../2%20Hardware/CorePcb/MicroController/PinSelection.md)
- [SHORT TERM](../../4%20ProjectAdministration/TodoList.md)

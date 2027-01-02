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
- Set the duty cycle as a volume control. 50% is the loudest. The valid range is 0% to 50%; higher values do not make the tone louder.
- Use frequencies around the resonance spot of the buzzer (about 2.4 kHz) for the best volume.
- Play short beeps for start-up, menu feedback and simple retro game effects.
- The buzzer is switched on and off with a PWM signal. The hardware uses an S9013 transistor driver and a flyback diode.
- Only one tone can play at a time.
- Sound must stop when an application stops.

## Implementation

- An application sends `SetFrequency`, `Play` or `Stop` messages to the passive buzzer queue. For example, Pong uses 880 Hz for bounces and hits and 440 Hz for points and the end of a game. The system setting `Buzzer Volume` and the active application `Volume` factor set the duty cycle for all buzzer sounds. An application does not send its own duty cycle.
- `PassiveBuzzerQueueReader` reads the queue and updates `PassiveBuzzerDomainModel`.
- `PassiveBuzzerQueueWriter::SendDutyCycle()` and `Send::BuzzerDutyCycle()` send a `SetDutyCycle` message. `ApplicationsManager` applies it at start-up, when a system setting changes, when an application starts or resumes, and when it stops (back to the system value). The effective duty cycle is `round(Buzzer Volume * Volume factor / 100)`, clamped to 0..50%. It is 0 when system `Sound Enabled` or application `Sound Enabled` is Off. The default system duty cycle is 50%.
- `PassiveBuzzerTaskBuilder` connects the shared PWM service, device model, domain model, device driver and task delegate. The driver uses pin 4 (`DeviceSettings::PIN_PASSIVE_BUZZER`).
- `PassiveBuzzerContext::Initialize()` initializes the device model, the driver and the delegate. This runs before the task starts.
- `PassiveBuzzerDeviceDriver::Initialize()` configures the PWM service with the buzzer pin and the default duty cycle. The driver starts and stops the PWM output and changes its frequency and duty cycle.
- `PassiveBuzzerTaskDeviceDriversDelegate::Run()` compares the domain model with the device model and calls the driver for frequency and duty cycle changes, start and stop. It then writes the applied state to the device model.
- Frequency 0 stops the tone. A play request only starts the output when the frequency is above 0.
- On the ESP32 the PWM signal comes from `EspPwmService`, which uses the LEDC timer and channel. Both simulators use `HostPwmService`, which has no hardware output.
- In the shared simulator (M72), `SimPassiveBuzzer` shows the state as a small square. A vertical line moves with the pitch. The brightness and thickness of the line show the duty cycle. The text below the square shows ON or OFF and the duty cycle percentage. Both the Windows simulator (M70) and the Android simulator (M71) use this component.
- In the shared simulator (M72), `SimBuzzerAudio` makes the passive buzzer audible. It plays a continuous 16-bit mono square wave of 44.1 kHz. The frequency and duty cycle follow the PWM service. `PassiveBuzzerWaveform` generates the samples with a phase accumulator so blocks continue without a gap. The tone stops when the PWM output stops or the duty cycle is 0%. On Windows, `WindowsAudioOutput` plays the samples with `waveOut` (WinMM) on the default playback device and does not use the PC buzzer (`Beep` or `MessageBeep`). The Windows volume mixer sets the final volume. On Android, `AndroidAudioOutput` plays the samples with AAudio.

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

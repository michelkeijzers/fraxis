# SOUND

## Goal

What sound/music capabilities to be used?

## Background

Every arcade game needs sound, but for tools better quality music can be also necessary.

## Options

1. Passive Buzzer
2. Sound/Synthesizer IC
3. I2S/Samples

An active buzzer is not considered as it cannot generate different frequencies, making it too inflexible to use.

## Pros and Cons

| Property | Passive Buzzer | Sound/Syntesizer IC | I2S/Samples |
| -- | -- | -- | -- |
| Hardware Easiness | +++++ | + | +++
| Software Easiness | +++++ | + | + 
| Sound quality | + | +++ | +++++ 
| Flexibility | + | +++ | +++++

## Decision

Option 1 and 3. 

Option 2 will take a lot of effort, both hardware wise and software wise.
A passive buzzer is easy but produces bad sound quality but beeps can fit with certain retro games.
I2S is very versatile, having both a speaker and microphone possibility.

## Consequences

Because of using I2S some additional decisions need to be made:
- I2S settings
- Amplifier selection
- Microphone selection
- Samples storage facility selection

## See also

- [Passive Buzzer (hardware selection)](../2%20Hardware/Modules/PassiveBuzzer/PassiveBuzzer.md)
- [Passive Buzzer (software)](../3%20Software/HardwareModules/PassiveBuzzer/PassiveBuzzer.md)
- [I2S AMPLIFIER SELECTIONS](../2%20Hardware/Modules/I2s/AmplifierSelection.md)
- [I2S SPEAKER SELECTION DD](../2%20Hardware/Modules/I2s/SpeakerSelectionDD.md)
- [I2S MICROPHONE SELECTION](../2%20Hardware/Modules/I2s/MicrophoneSelection.md)
- [STORAGE](StorageDD.md)

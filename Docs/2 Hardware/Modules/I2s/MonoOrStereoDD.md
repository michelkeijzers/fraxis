# MONO OR STEREO DD

## Goal

Decide to use mono or stereo.

## Background

This is only needed for the amplifier.

## Options

1. Mono
2. Stereo

## Pros and Cons

| Property | Option 1 | Option 2 | Comments
| -- | -- | -- | --
| Enclosure space | +++++ | +++ | Two speakers / speaker boxes needed
| Manufacturing time | +++++ | +++ 
| Cost | +++++ | +++ |
| PCB space | +++++ | +++ | 
| Audio quality | +++ | +++++ 
| Power consumption | +++++ | +++
| Stereo perception | + | ++ 

## Decision

Option 1. 
Reasons:
- Power consumption: The 10A power adapter is already on its limit at 7A. Peaks from a MAX98357A can be up to 1A. For stereo this could be up to 2A.
- PCB space is iomportant
- Manufacturing, enclosure space and cost also are less high with a mono solution.
- For vertical oriented applications, a stereo solution will not add much anyway when the speakers are in one line from the ears of the player(s).

## Consequences

None.

## See also

- [I2S AMPLIFIER SELECTIONS](AmplifierSelection.md)
- [I2S SPEAKER SELECTION DD](SpeakerSelectionDD.md)
- [I2S SPEAKER BOX DESIGN DD](SpeakerBoxDesignDD.md)
- [POWER ADAPTER](../../MainPower/PowerAdapterCurrentUsage.md)

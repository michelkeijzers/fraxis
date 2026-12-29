# I2S SPEAKER SELECTION DD

## Goal

Select I2S speaker used for MAX98357A amplifier.

## Background

In [Amplifier Selection](AmplifierSelection.md) the amplifier has been selected.

For this amplifier, a 4Ω speaker gives the best power. 

## Options

1. 50 mm 3W 4Ω
2. 40 mm 3W 4Ω

## Pros and Cons

| Property | Option 1 | Option 2 | Comments
| -- | -- | -- | --
| Space | +++ | +++++ |
| Cost | +++ | +++++ |
| Acoustic Quality | +++++ | +++

## Decision

Option 1 is selected, as there is enough enclosure space and acoustic quality is important.

## Consequences

A speaker box need to be installed in the enclosure, see [Speaker Box Selection](SpeakerBoxDesignDD.md).

Also, it is needed to use a grill to cover the vulnerable speaker membrane as it is pointing upwards.

## See also

- [MONO OR STEREO DD](MonoOrStereoDD.md)
- [ENCLOSURE TOP VIEW](../../Enclosure/TopView.md)

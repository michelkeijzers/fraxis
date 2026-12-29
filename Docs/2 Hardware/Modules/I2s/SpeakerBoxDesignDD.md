# I2S SPEAKER BOX DESIGN DD

## Goal

Design of the speaker box.

## Background

A speaker has been selected in [Speaker Selection](SpeakerSelectionDD.md).
The speaker has a diameter of 50 mm.

## Options

1. MDF speaker box
2. Plastic PVC speaker box

## Pros and Cons

| Property | Option 1 | Option 2 | Comments
| -- | -- | -- | --
| Space | +++ | +++++ | Less thick
| Audio Quality | +++ | +++++ |
| Cost | +++++ | +++ | MDF already present
| Manufacturing easiness | ++ | +++++ 
| Making airtight | ++ | +++++ 

## Decision

Option 2 is selected, despite the marginal additional cost. 

Typically the inner diameter of a 50 mm PVC pipe is 44-46 mm. 

However, the end of the speaker is gradually going inwards, making it easy to slide over the side and use glue.

## Speaker Box Dimensions

Diameter: 44 - 46 mm
Height: From the top enclosure (just under the protection grill) to the bottom of the enclosure, which is around 50 mm.

This means the volume is π * r² * h = (π * 2.2 cm)² * 5 cm² ≃ 76 cm².

This is not big, but prevent acoustics shortcuts and gives a strong boxy arcade sound, but not much deep/low.

## Consequences

To add dampening to get better acoustic, close the speaker box air tight.

Also add a bit of white cotton wool/balls (or better: synthetic polyfill/fiberfill), place it loosely. This speaker box then sounds 15-20% bigger, also it prevents less hollow sound and less distortion at short peaks. 

## See also

- [I2S AMPLIFIER SELECTIONS](AmplifierSelection.md)
- [MONO OR STEREO DD](MonoOrStereoDD.md)
- [ENCLOSURE TOP VIEW](../../Enclosure/TopView.md)

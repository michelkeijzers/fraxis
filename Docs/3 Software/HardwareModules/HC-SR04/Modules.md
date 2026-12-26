# HC-SR04 MODULES

This page shows more information about the modules.

## Interval Times

It is advised not to trigger faster than 60 ms intervals (according to the data sheet of the HC-SR04).

It could occur that an echo has not returned within this time, e.g. when reflected. 

## Processing Times

This depends on the so called 'working' area:

| Distance (m) | Time (ms)
| -- | --
| 1 | 5.8 
| 2 | 11.7 
| 4 | 23.3

However, reflective pulses can take longer.

## Interrupts

It is best to use interrupts, but with a timeout.

## Median Filter

Only when spikes are detected, built in a median filter over around 3 measurements. However, due to the slow triggering, it will delay reactions.

## Uneven measurements

Echoes come on different times, store te time stamp and use it for calculations. Calculate only when the timestamps of a left and right measurement are within a time range.

 ## Gestures
 
 The HC-SR04 is not very suitable for gestures.
 The following gestures are possible:
 - Detection/zone detection (hand in range yes/no or far/close) 
 - Hover (steady hand, not moving)
 - Left/Right presence
 - Left/Right movement (with limitations)
 - Distance measurement (with limitations)
 - Slowly moving backwards/forwards

 The following gestures are low quality or impossible:
 - Left/right swipes, because a fast swipe takes 100-250 ms. At 120 ms these are only two measurements.
 - Speed check or angle estimation: too less samples per movement
 - Any complex gesture

# I2S AMPLIFIER SELECTIONS

## Goal

Select I2S amplifier.

## Background

-

## Amplifier

The most common/trivial choice to use is a MAX98357A.

Specifications: 
- Filterless Mono Class D (BTL/bridge-tied load output, neither speaker terminal connects to GND).
- Voltage: 2.5 to 5.5V, 2.4 mA quiescent.
- Output power: 
  - 4Ω load: 3.2W (@ 10% THD+N) / 2.5W (@ 1% THD+N)
  - 8Ω load: 1.8W (@ 10% THD+N) / 1.4W (@ 1% THD+N)
- Efficiency: up to 92% (8Ω, 1W)
- Switching frequency: 330 kHz PWM 
- Digital audio interface: standard I2S (8 channel TDM), 8 kHz - 96 kHz sample rate, 16/24/32 bit, no MCLK required
- Selectable Gain
- Channel Select (Left, Right, Mono mix) 
- Protection: Built-in short-circuit, thermal shutdown, and click-and-pop suppression   
- Noise / Distortion: ~0.013%–0.02% THD+N (1 kHz, 1W / 0.5W), 77 dB PSRR

## Power

To get the most power, the MAX98357A will be powered with 5V.

## I2S Signals

It is not needed to level shift the I2S signals, even when the MAX98357A is powered at 5V, as the signals are already recognized as high from 1.3V.

## Mono/Stereo 

Default the module is set to 0.45 V via an on-board 105 resistor /voltage divider.

| Voltage Range | Meaning |
| -- | -- 
| < 0.16 V | Shutdown (off)
| 0.16 V – 0.77 V | (L+R)/2 (mono-mix of both channels) 
| 0.77 V – 1.4 V | Right 
| > 1.4 V | Left   

## Consequences

TODO: Use a multimeter to check the voltage.

A separate speaker is needed, see [Speaker Selection](SpeakerSelectionDD.md).

## See also

- [I2S SPEAKER BOX DESIGN DD](SpeakerBoxDesignDD.md)
- [MONO OR STEREO DD](MonoOrStereoDD.md)
- [POWER ADAPTER](../../MainPower/PowerAdapterCurrentUsage.md)
- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)

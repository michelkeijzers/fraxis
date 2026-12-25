# I2S SPEAKER SELECTION

## Goal

Select I2S speaker used for MAX53987A amplifier.

## Background

In [Amplifier Selection](AmplifierSelection.md) the amplifier has been selected.

## Amplifier

The most common/trivial choice to use is a MAX598357A.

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

## Speake
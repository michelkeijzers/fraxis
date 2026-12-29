# LED MATRICES CURRENT CONSUMPTION

## Goal

Calculate the current consumption for the 16x16 LED matrices and 5x72 LED strips.

## Background

The LEDs should not be set to full brightness for the following reasons:
- A single LED can blind a player. It is irrelevant how many LEDs are on full power. 
- Even if blinding a player would not be an issue, the total current consumption would be ridiculously high anyway.

It is assumed, no diffusers are used.

## Decision

Blinding prevention means without a diffuser means a value of an RGB of around 25 out of 255

This means a brightness ratio of 10%.

Since one led normally consumes 3 * 20 = 60 mA, it would result in 6 mA/led.

For the intended led strips the total current usage would become:

| Matrix | #Leds | Current Usage
| -- | -- | --
| 16x16 | 256 | 1.536 A
| 16x16 | 256 | 1.536 A
| 5x72 | 360 | 2.160 A
| Total | 872 | 5.232 A

## Single Matrix/LED strips ON

Suppose only one of the three LED matrices/strips will be on, e.g. for an application where only one of the three is used and more brightness is needed. 

In this case, and when the player cannot be blinded, the calculation is different. 

Instead, the maximum consumption is measured and should be limited by software. 

The calculation is:

Current consumption = (sum of all LED RGB values) / (256 * 3 (RGB) * #LEDs) * 60 mA.

Note that because of a 'rest' current for WS2812 LEDs, which is around 0.5-1 mA per LED, thus 0.44-0.87 A for 872 LEDs, resulting in 5.7-6.1 A.

## See also

- [POWER ADAPTER](../../MainPower/PowerAdapterCurrentUsage.md)
- [POWER ADAPTER SELECTION](../../MainPower/PowerAdapterSelection.md)
- [5x72 LED Strips Power DD](5x72LedStrips/Power%20DD.md)
- [16x16 LED Matrix Capacitors DD](16x16LedMatrix/CapacitorsDD.md)
- [5x72 LED Strips Capacitors DD](5x72LedStrips/CapacitorsDD.md)
- [LED MATRICES SELECTION DD](../../../1%20System/LedMatricesSelectionDD.md)

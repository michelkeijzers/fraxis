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
| 5x72 | 380 | 2.160 A
| Total | 892 | 5.232 A

## Single Matrix/LED strips ON

Suppose only one of the three LED matrices/strips will be on, e.g. for an application where only one of the three is used and more brightness is needed. 

In this case, and when the player cannot be blinded, the calculation is different. 

Instead, the maximum consumption is measured and should be limited by software. 

The calculation is:

Current consumption = (sum of all LED RGB values) / (256 * 3 (RGB) * #LEDs) * 60 mA.

Note that because of a 'rest' current for WS2812 LEDs, which is around 0.5-1 mA per LED, thus 0.26A for 256 LEDs, resulting to 5.1-5.2A.

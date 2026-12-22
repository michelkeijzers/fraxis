# POWER ADAPTER SELECTION

## Goal

A decent power adapter needs to be selected.

## Background

The main needs are the LED strips being supported, 2 times 16x16 and 5 50 cm led strips. 

Although the current usage would be huge, to look directly into a led, only 

## Current needs

It is not so important for the human eye to be blinded about the amount of pixels but the intensity of one pixel.

One pixel can blind without a duffuser at around value 25 out of 255. 
This means a brightness ratio of 10%.
Since one led normally consumes 3 * 20 = 60 mA, it would result in 6 mA/led.

For the intended led strips the total current usage would become:

| Matrix | #Leds | Current Usage
| -- | -- | --
| 16x16 | 256 | 1.5 A
| 16x16 | 256 | 1.5 A
| 5x72 | 380 | 2.2 A
| Total | 892 | 5.2 A

For additional components, another 1 A should suffice. 

Thus a 10A would be plenty. Also note that cheaper power supplies are best to operate below 70% of their capacity.

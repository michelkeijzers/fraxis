# PASSIVE BUZZER

## Goal

Finding out what additional components to use with a passive buzzer.

## Description

A passive buzzer is best driven by a 5V signal, for higher volume. 
Therefore, a transistor is needed. 
For protection, a flyback diode is needed.

## Passive Buzzer

A passive buzzer is capable of generating tones on different frequencies.

The internal coil is typically 41.3 Ω at 5V. This resistance is measured with a multimeter.

The peak current (on-pulse) is 121 mA (5V / 41.3 Ω.

The average current at 50% PWM duty cycle is around 60 mA.

## Transistor

Typically a 7N2222 is used. However this is not a basic part at JLCPCB, therefore a S9013 is used. 
S9013 JLCPCB part number: C2146, SOT-23.

Both transistors need (as does a 7N2222) a 1 kΩ base/gate transistor to pull down to GND. 

## Flyback Diode

A 1N4148 flyback mode is placed across the buzzer. 
Alternatives are 1N400X or a Schottky diode like 1N5819.

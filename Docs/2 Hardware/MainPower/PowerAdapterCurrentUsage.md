# POWER ADAPTER

## Specs

A 5 V 10 A power adapter will be used (metal cased).

## Current Division

| Item | Current (A) | Description |
| -- | -- | -- |
| Led strip central panel, 72x5 | 2500 *2 | 360 leds, software limited
| Led strip player 1, 16x16 | 1750 *2 | 256 leds, software limited |
| Led strip player 2, 16x16 | 1750 *2 | 256 leds, software limited |
| ESP32-S3 | 100 | No wifi, otherwise 350 mA peak *1 |
| ICs | 10 | Negligible, e.g. MC23017, 74AHCT125
| MicroSd | 150 | Peak
| PCB except ESP32-S3 | 10 | 
| 3 x TM1637 | 240 | 60 - 105 mA average| 
| LCD2004 | 80 | Likely less | 
| Passive Buzzer | 10 | 
| 4 x HC-SR04 | 64 | Only two are active simultaneously
| 3W 4R speaker | 1000 | 670 mA = 3 W / (5 V * 0.90), 90% efficiency, however peaks can be upto 1000 mA | 
| 5 LEDs, 3mm | 50 | 10 mA limited |
| TOTAL | 7634 | | 

*1 ESP32 WIFI will not be active when led strips are enabled.

*2 Note that this is slightly higher than calculated in (Power Adapter Selection)[PowerAdapterSelection.md].
If 6 mA per LED will be used 0.7A can be deducted.

Typically, a cheap 10A is advised not to use more than 7A, however, most of the values in the table are higher than average, so the average will be mostly well below 7 A.

## V-ADJ

The V-Adjust can be set to 5.0V, as the voltage drop is negligible within the enclosure. 

The led strips power wires are max. 40 cm and when using AWG 18 wires, the voltage drop is less than 0.1 V.
Three different wires will be used for 5 V, one for each of the led strips.

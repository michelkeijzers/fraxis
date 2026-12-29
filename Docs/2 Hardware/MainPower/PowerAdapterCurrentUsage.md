# POWER ADAPTER

## Specs

A 5 V 10 A power adapter will be used (metal cased).

## Current Division

| Item | Avg (mA) | Peak (mA) | Notes / Basis |
| :--- | ---: | ---: | :--- |
| LEDs (5x72 + 2x 16x16) — effect cap | 5,200 | 5,200 | Software-limited total across all 872 LEDs |
| LED quiescent current (872x WS2812B) | 700 | 870 | ~0.8 mA avg / ~1.0 mA worst-case per IC |
| ESP32-S3 | 100 | 150 | Avg without Wi-Fi; Wi-Fi TX burst peak *1 |
| ICs (MCP23017, 74AHCT125) | 10 | 20 | Logic + level/bus buffers |
| MicroSD | 30 | 150 | Idle/read avg; write burst peak |
| PCB (excl. ESP32-S3) | 10 | 10 | Passive / minor overhead |
| 3x TM1637 | 90 | 150 | Aligned with 60–105 mA avg; full-brightness peak |
| LCD2004 (5V) | 50 | 80 | Backlight on; brief peak |
| Passive buzzer | 0 | 20 | Intermittent via S9013 driver |
| 4x HC-SR04 | 30 | 64 | Max 2 active concurrently; trigger burst |
| 3W 4R speaker (MAX98357A) | 250 | 1,000 | Typical audio/SFX; short bass transient peak |
| 5x 3mm LEDs | 25 | 50 | 10 mA max each; ~50% duty avg |
| **Total** | **6,495** | **7,864** | |
*1 ESP32 WIFI will not be active when led strips are enabled. Otherwise the peak would be 350  mA.

Typically, a cheap 10A is advised not to use more than 7A. The peak can reach slightly higher, so 10A is on the edge.

## V-ADJ

The V-Adjust can be set to 5.0V, as the voltage drop is negligible within the enclosure. 

The led strips power wires are max. 40 cm and when using AWG 18 wires, the voltage drop is less than 0.1 V.
Three different wires will be used for 5 V, one for each of the led strips.

## CONSEQUENCES

Never turn on WiFi on the ESP with LED matrices/led strips on.
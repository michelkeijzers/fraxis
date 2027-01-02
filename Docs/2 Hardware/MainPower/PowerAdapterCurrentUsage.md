# POWER ADAPTER

## Specs

A 5 V 10 A power adapter will be used (metal cased).

## Current Division

| Item | Avg (mA) | Peak (mA) | Notes / Basis |
| :--- | ---: | ---: | :--- |
| LEDs (5x72 + 2x 16x16) — effect cap | 5,000 | 5,000 | Software-limited total across all 872 LEDs (2000 + 1500 + 1500 mA) |
| LED quiescent current (872x WS2812B) | 700 | 870 | ~0.8 mA avg / ~1.0 mA worst-case per IC |
| ESP32-S3 | 100 | 150 | Avg without Wi-Fi; Wi-Fi TX burst peak *1 |
| ICs (MCP23017, 74AHCT125) | 10 | 20 | Logic + level/bus buffers |
| MicroSD | 30 | 150 | Idle/read avg; write burst peak |
| PCB (excl. ESP32-S3) | 10 | 10 | Passive / minor overhead |
| 3x TM1637 | 90 | 150 | Aligned with 60–105 mA avg; full-brightness peak |
| LCD2004 (5V) | 50 | 80 | Backlight on; brief peak |
| Passive buzzer | 0 | 121 | Intermittent via S9013 driver (5 V / 41.3 Ω peak) |
| 4x HC-SR04 | 30 | 64 | Max 2 active concurrently; trigger burst |
| 3W 4R speaker (MAX98357A) | 250 | 1,000 | Typical audio/SFX; short bass transient peak |
| 5x 3mm LEDs | 25 | 50 | 10 mA max each; ~50% duty avg |
| **Total** | **6,295** | **7,665** | |
*1 ESP32 WIFI will not be active when led strips are enabled. Otherwise the peak would be 350  mA.

Typically, a cheap 10A supply is advised not to be used above 7A. The peak is about 7.7A, so it is above that limit. A 10A supply works, but the margin is small.

## V-ADJ

The V-Adjust must be set to 5.2 V. The high current 5 V lines (LED matrices) use MOSFETs with a negligible voltage drop. The low current 5 V lines use 1N5819 diodes with a drop of 0.2-0.4 V, see [Polarity Protection](PolarityProtection.md) and [Main Power Board PCB](BoardPcb.md). 

The led strips power wires are around 30 cm and max. 40 cm. When using AWG 18 wires, the voltage drop is less than 0.1 V.
Each of the five LED strips gets its own 5 V and GND wire pair (18 AWG).

## CONSEQUENCES

Never turn on WiFi on the ESP with LED matrices/led strips on.

## See also

- [POWER ADAPTER SELECTION](PowerAdapterSelection.md)
- [Main Power Board PCB](BoardPcb.md)
- [FUSES SELECTION](FusesSelectionDD.md)
- [LED MATRICES CURRENT CONSUMPTION](../Modules/LED%20Matrices/CurrentConsumptionDD.md)
- [5x72 LED Strips Power DD](../Modules/LED%20Matrices/5x72LedStrips/Power%20DD.md)
- [Passive Buzzer (hardware selection)](../Modules/PassiveBuzzer/PassiveBuzzer.md)

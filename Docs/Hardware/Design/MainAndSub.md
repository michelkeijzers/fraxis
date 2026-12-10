# MAIN AND SUB

## Goal

Deciding the division of all needed components (and related properties such as power). 

## Decisions

Current consumption and division where to place what feature.

Feature | Implementation | Main | Sub | 
--      | --             | --   | --  | 
Power | 5V 10A Power Adapter | x | 
First Led Matrix | 16 x 16 WS2812 | 3000 
Second Led Matrix | 72 x 5 WS2812 | | 3000
LED Matrix Buffer | 74AHCT125 | 25 | 25
Menu | LCD2024 | 120 | 
Time Display | 4 Digit TM1637 | 40 |
Scores Display | 2 x 6 Digit TM1637 | 160 
Buttons | Select, Pause, Set, System, Notifications(?) | 50 | 20
Microphone | INMP441 | | 2
Stereo Sound | 2 x Max98357A + 3W 4A speakers | | 1500
Buzzer | Passive Buzzer | 10 | 
Distance Sensors | 4 x HC-SR04 | | 64
Processing | 2 x ESP S3 | 70 | 70
3.3V | 2 x AMS1117 | 13 | 13
Storage | 2 x Micro SD Card | 150 | 150
Communication | UART | x | x
Total | | 3638 | 4844

* Only 2 will be active at the same time (30 mA when active, <2 when inactive).

Caution: In case of WIFI, Led Matrices will be off.

The following parts are negligible related to current consumption:

- MCP23017
- Level shifters (BSS138)

## USB Cable 

There will be no separate USB plug in the enclosures (both main and sub). Instead, a USB-C cable will be used for uploading new firmware and for debugging. 

Important: Keep enough free space on the PCB for plugging in and out a USB-C cable. The USB-C cable will be used for both Main and Sub.

## Power Adapter

The total current is 3638 + 4844 = 8482 mA which is below the 10A power adapter.

The power adapter will be placed in the Main enclosure and transferred via a GX-16-8 connector to the Sub enclosure.

## AMS1117 

For both Main and Sub, an AMS1117 is needed for 3.3V power.
This power is needed for:

- ESP32-S3: 350 mA (peaks during WIFI sends)
- Micro SD Card: 150 mA (peaks)
- INMP441 (current negligible)

Assuming The ESP32-S3 is sending via WIFI while the Micro SD Card is used, the consumption is 500 mA.

The AMS1117 can barely handle this, but both are peak currents. 
The thermal dissipation is P = (5V - 3.3V) * 0.5A = 0.85W

CAUTION: PREFERABLY DO NOT USE WIFI WITH AN AMS1117. Use a decent buck converter 5V->3.3V instead.

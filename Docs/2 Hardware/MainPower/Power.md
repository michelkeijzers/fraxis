
## USB Cable 

There will be no separate USB plug in the enclosures (both main and sub). Instead, a USB-C cable will be used for uploading new firmware and for debugging. 

Important: Keep enough free space on the PCB for plugging in and out a USB-C cable. The USB-C cable will be used for both Main and Sub.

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

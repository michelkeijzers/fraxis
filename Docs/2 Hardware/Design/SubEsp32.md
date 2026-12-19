# SUB ESP32

## Goal

Decisions about the ESP32 inside the Sub enclosure.

## Design Decisions about

1. Pins
2. RTOS tasks
3. Applications
4. Future additions
5. ESP model.

## Decisions

### Pins

The following items are needed:

- WS2812 data pin 
- 4 x HC-SR04 echo pins
- 2 x HC-SR04 trigger pins (see Sub.md why only two are needed)
- MicroSD (SPI)
- 1 x I2s mic
- 2 x MAX98357A with speaker
- UART
- Optionally, a few LEDs.

### WS2812 data pin

Trivial.

### HC-SR04 pins

Trivial.

### UART

Next to the normal UART, printf should work, but this is handled in standard USB connection.
This means the Sub enclosure should have an USB connection.

Regarding the protocol, see the separate document, UART protocol.

### LEDs

Depending if there are pins left.

## RTOS Tasks

Separate tasks will be created for 

- System
- LedStrips
- DistanceSensors
- UART 
- Applications
- Spi (for Micro SD Card)
- I2s task (later for I2s microphone/speaker)

## Applications

To prevent having the Main ESP sending everything through the UART, like 30 or 60 fps led strip data, it is better to have the rendering of the 5x72 led strips array on the Sub.

This means that for every application, the rendering needs to be implemented (also) inside the Sub, splitting the code base for each app.

## ESP Model

An ESP-S3 will be used (same as Main), because the number of pins is too low for the super mini.

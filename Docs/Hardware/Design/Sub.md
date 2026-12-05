# SUB

## Goal

Design of the contents/capabilities of the Sub.

## Design Decisions about

1. ESP32
2. WS2812 5x72 matrix.
3. 4 x HC-SR04 Distance sensors
4. Micro SD card.
5. Optionally a few LEDs
6. GX16-8 connector
7. USB connector

## Decisions

### ESP32 inside Sub

The reasons for having an ESP32 in the Sub, are:

- Many wires are needed between the Main and Sub, mostly because of the distance sensors, in future I2s wires. More than 8 wires are needed, resulting in multiple GX or combinations of a GX and power cable would be needed.
- The WS2812 would have a long wire, resulting in current loss. 
- WS2812 data and I2s data would be sent though the wires resulting due to long lines in possible loss/bit issues.
- The UART speed would be dangerously high.

For the ESP design, a separate file SubEsp32.md is created.

### 5x72 Matrix 

The reason for having the 5x72 matrix instead of 16x16 matrix on the Sub, is that it is easier to rotate the Sub compared to the Main. If the Main is rotated, the time/scores are only visible upside down for one player.

The matrix needs to be current limited. The main power comes from the Main enclosure and about 4A is reserved for the Sub. This results in about 3A for the matrix.
This results also in the need for multiple GX16-8 pins (see that chapter).

The brightness ratio is 4000 / (5 x 72 x 60) = 18.5%

### Distance Sensors

The distance sensors are allowed to be further apart on the 72x5 enclosure.

Since two sensors can be on each side (for each player both left/right), the distance is far apart which is favorable.

To prevent dead spots, possibly the distance sensors have to be angled inwards slightly, this has to be measured.

Also, only two trigger pins are needed as two sensors can be triggered at the same time (e.g. both left for both player, followed by both right for both players).

### Micro SD Card

A Micro SD Card will be use to store sound (samples to play back, optionally microphone recordings).

### Few LEDs

As there is an internal ESP32 anyway, it is easy to add some LEDs, especially in case there pins free. See SubEsp32.md for more info.

### GX16-8 connectors

Since GX16-8 connectors are already present, these are preferred.

The following pins will be used:

- 3 pins for 5V
- 3 pins for GND
- 1 pin for UART TX
- 1 pin for UART RX

It would be best if the UART pins never are next to a 5V pin/wire but this is impossible. 
However, only 1 TX/RX needs to be next to a 5V pin. 

The risk is when a 5V pin touches a RX/TX pin, the ESP32 could be damaged. 
To prevent this:

- Use a 330 ohm or 1 KOhm resistor on the RX/TX lines. This minimizes the current.
- Use 'krimpkous'.

For wiring, AWG16 (speaker cable) is used for:
- 5V (soldered to 3 pins of the GX16-8)
- GND (soldered to 3 pins of the GX16-8)
- TX 
- RX

TX and RX will be twisted and around the 4 AWG18 wires a cable shrink is placed to keep the two double pairs together.

Three wires (5V/GnD) can handle the needed 4.8A (see MainAndSub.md). 

In case of a 100 cm cable, the voltage reduction will be around 0.067 V, which is negligible.

### USB Connector

Because of firmware upload and diagnostics (printf) an USB connector is needed.

CAUTION: A cable without power should be supplied to prevent double powering via the GX16 cable.

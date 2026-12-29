# MICRO CONTROLLER SELECTION DD

## Goal

Select the best suitable micro controller.

## Background

The following features are needed:

- SRAM 
  - driving several LED matrices/led strips
  - programming many applications
  - sample support
- Peripherals
  - LED matrices and led strips
  - Various displays
  - I2C for various modules
  - I2S for sound
- RTOS support
  - Yes
- Processing speed
  - Applications, many tasks
- WiFi capability for future needs
- Library support

## Options

1. STM32 based
2. Arduino based
3. ESP32 C3
4. ESP32 S3

## Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| SRAM | +++ | + | +++ | +++++ 
| Peripherals | +++ | + | +++++ | +++++
| RTOS | +++++ | + | +++++ | +++++
| CPU speed | +++ | + | ++++ | +++++
| RTOS support | +++++ | + | +++++ | +++++
| Library support | + | +++++ | +++ | +++ 
| WiFi support | + | + | +++++ | +++++
| Cost | +++++ | +++ | +++ | +++

## Decision

Option 4.
Reasons:
- ESP S3 has more processing power
- ESP S3 has PSRAM, usable for samples

The alternative STM32 has less library support, and no PSRAM and Wifi.

## Consequences

## See also

- [ESP32 S3 PIN SELECTIONS](PinSelection.md)
- [ESP32 Pin Management](../../../3%20Software/Framework/Esp32S3PinMapping.md)
- [CORE PCB CONNECTORS](../Connectors.md)

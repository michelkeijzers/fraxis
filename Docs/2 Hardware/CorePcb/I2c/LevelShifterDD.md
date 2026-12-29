# I2C Level Shifter

## Goal

Finding out how to level shift I2C.

## Background

An ESP32 uses 3.3V.
The LCD2004 needs 5V I2C signals.

##  Options Considered

1. Basic components
2. BSS138 module level converter

##  Pros and Cons

| Property | Option 1 | Option 2 | Comment |
| -- | -- | -- | -- |
| Soldering easiness | +++++ | +++ |  Alternative 1 via PCBA
| Cost | +++ | +++ | Alternative 1 all basic components at JLCPCB
| PCB space | +++ | +++ | Alternative 1 more components but small
| PCB pin layout | +++ | ++ | Alternative 1 can be laid out freely

## Decision

Option 1

All pros for option 1.

## Consequences

### Basic components 

To recreate an I2C level shifter with basic components a transistor and pull-up resistors are needed. 

The resistors are depending on the internal pull-up resistors of the modules and the need for 5V or 3.3V and wire lengths.

| Component | Voltage | Internal pull-ups | Wire Lengths 
|-----------|---------|----------| -------------
| MCP23017  | 3.3 V   | 10 kΩ    | GPIO pin wires: 60 cm
| LCD2004   | 5 V     | 4.7 kΩ   | 20 cm
| DS3231    | 3.3 V   | 4.3 kΩ   | <10 cm
| GY521     | 3.3 V   | 2.2 kΩ   | < 10 cm

### 3.3V side

- Parallel resistance is 1 / (1/10 kΩ + 1/4.3 KΩ + 1/2.2 KΩ) = 1.27 kΩ. 
- Sink current at LOW (3.3 V/ 1.27 kΩ) is around 2.6 mA.

No additional pull-ups are needed for the 3.3V lines for SDA and SCL.
The sink current is just below the 3mA for standard I2c limits, but margin is low.

### 5V side

- Parallel resistance is 4.7 kΩ.
- Sink current at LOW ( 5V / 4.7 kΩ) is around 1.06 mA.

No additional pull-ups are needed for the 5V lines for SDA and SCL.

See [I2C Level Shifter Transistor DD](LevelShifterTransistorDD.md) for the transistor selection.

## See also

- [I2C Channel Collision](Channels.md)
- [ESP32 S3 PIN SELECTIONS](../MicroController/PinSelection.md)

# I2C Level Shifter

## Goal

Finding out how to level shift I2C.

## Description

An ESP32 uses 3.3V.
The LCD2004 needs 5V I2C signals.

## Alternatives

1. Basic components
2. BSS138 module level converter

## Pro/Cons

| Property | Alternative 1 | Alternative 2 | Comment |
| -- | -- | -- | -- |
| Soldering easyness | +++++ | +++ |  Alternative 1 via PCBA
| Cost | +++ | +++ | Alternative 1 all basic components at JLCPCB
| PCB space | +++ | +++ | Alternative 1 more components but small
| PCB pin layout | +++ | ++ | Alternative 1 can be laid out freely

## Decision

Alternative 1

## Reasons

All pros for alternative 1.

## I2c components

The following components are used on the I2c bus:

| Component | I2c Address | Voltage | Internal Pullups | Wire Lengths 
|-----------|-------------|---------|----------| -------------
| BSS138    | N/A         | 3.3 V   | 10 kΩ    | <10 cm
| MCP23017  | 0x20        | 3.3 V   | 10 kΩ    | GPIO pin wires: 60 cm
| DS3231    | 0x68        | 3.3 V   | 4.3 kΩ   | <10 cm|
| LCD2004   | 0x27        | 5 V     | 4.7 kΩ   | 20 cm

For the 3.3V side, the parallel resistance is 1 / (1/10K + 1/10K + 1/4.3K) = 2.31 kΩ. 
For the 5V side, the parallel resistance is 1 / (1/10K + 1/4.7K) = 3.2 kΩ.

No additional pullup resistors are needed for both 5V and 3.3V sides. 

### Alternative BSS138 -> 7N002

Currently, the BSS138 transistor is a promotional extended part. In case it will be non promotional, replace it with a 7N002 transistor which is a basic part at JLCPCB.

### Resistor Arrays/Networks

Instead of 4.7 kΩ resistors, arrays/networks will be used. 
Note that at JLCPCB, the following values are basic parts: 1 kΩ, 4.7 kΩ, 10 kΩ.

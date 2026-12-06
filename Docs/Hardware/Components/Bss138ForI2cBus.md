# BSS138 for I2c Bus

## Level converter

A BSS138 level convert will be used. 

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

No additional pullups are needed for both 5V and 3.3V sides. 

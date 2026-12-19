# I2C Pull-up Resistors

## Goal

Finding out how what pull-up resistors to use for the I2C components and the components connected.

## Description

### Components list

The following components are used on the I2c bus:

| Component |  Voltage | Internal Pull-up Resistor | External Pull-up Resistors | Wire Lengths  
|-----------|-------------|----------| ------------- | -- |
| BSS138    |  3.3 V   | 10 kΩ    | - | <10 cm trace
| MCP23017  |  3.3 V   | 10 kΩ    | - | +/- 20-40 cm trace 
| Joysticks |  | | 4.7 of 10 kΩ | 10 cm trace + 100 cm (joystick cables)
| System Button | | | 10 kΩ | 10 cm trace + 20-30 cm wire |
| DS3231    |  3.3 V   | 4.3 kΩ   | - | <10 cm trace |
| LCD2004   |  5 V     | 4.7 kΩ   | - | +/- 20-40 cm trace + wire

### Pull-up resistors for main components

For the 3.3V side, the parallel resistance is 1 / (1/10K + 1/10K + 1/4.3K) = 2.31 kΩ. 
For the 5V side, the parallel resistance is 1 / (1/10K + 1/4.7K) = 3.2 kΩ.

No additional pull-up resistors are needed for both 5V and 3.3V sides for the components themselves.

### Pull-up resistors for inputs connected to MCP23017

However, because the wire lengths for the joystick wires connected to the MCP23017 are substantial and the internal pull up resistors of the MCP23017 are only 100 kΩ, additional external pull up resistors are needed. The values need to be **4.7 kΩ** or **10 kΩ** for the joystick inputs.

4.7 kΩ is more robust than 10 kΩ.
The resistors for the system button is not absolutely necessary but more robust.

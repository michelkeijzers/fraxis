# I2C Channel Collision

## Goal

Finding out if there are channel collisions.

## Background

The following components are used on the I2c bus:

| Module| I2C Address | Range
|-----------|-------------|---------
| MCP23017  | 0x20        | 
| LCD2004   | 0x27        | 
| DS3231    | 0x68        | 
| GY521     | 0x69        | 0x68-0x69

The GY-521 module needs to be changed to address 0x69, see [GY-521 Pinout](../../Modules/Gy521Gyroscope/Pinout.md)

## See also

- [I2C Level Shifter DD](LevelShifterDD.md)
- [I2C Level Shifter Transistor DD](LevelShifterTransistorDD.md)
- [LCD2004 LCD Selection](../../Modules/Lcd2004/Selection.md)
- [ESP32 S3 PIN SELECTIONS](../MicroController/PinSelection.md)

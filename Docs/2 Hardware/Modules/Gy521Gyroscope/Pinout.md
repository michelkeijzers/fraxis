# GY-521 PIN OUIT

## Pins

The GY-521/MPU6050 module has the following pins:

| Pin | Meaning | Value/Connection | Comment 
| -- | -- | -- | -- |
| 1 | VCC | 3.3V 
| 2 | GND | GND | 
| 3 | SCL | I2C SCL 3.3V |
| 4 | SDA | I2C SDA 3.3V |
| 5 | XDA | Floating | Auxiliary I2c data (optional external sensor; floating as it is unused)
| 6 | XSL | Floating | Auxiliary I2c data (optional external sensor; floating as it is unused)
| 7 | AD0 | 3.3V | 0 = I2C Address 0x68, 1 = I2C Address 0x69, see [I2C Channels](../../CorePcb/I2c/Channels.md)

## See also

- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)

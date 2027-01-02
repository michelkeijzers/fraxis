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

## Note: connecting the MPU6050 on SPI later

The GY-521 module is connected on I2C now. If the MPU6050 is connected on the SPI bus
in the future, it must share the bus with the micro SD card:

- The micro SD card driver is the only SPI bus owner now (`esp_vfs_fat_sdspi_mount` sets up
  port SPI2 with the pins from `DeviceSettings`).
- `EspSpiService` (M80) can handle only one device per port now: `ParamConfig()` does both
  `spi_bus_initialize()` and `spi_bus_add_device()`, and fails when the bus already exists.
- Needed later: let `EspSpiService` initialize the bus once, add each device with its own CS pin
  and clock speed, store one handle per device, and move the SD card to that shared service.
- Then the MPU6050 uses the same port (SPI2) with another CS pin.

This is not built yet. See [SPI](../../SPI/Spi.md) for details.

## See also

- [ESP32 S3 PIN SELECTIONS](../../CorePcb/MicroController/PinSelection.md)
- [SPI](../../SPI/Spi.md)

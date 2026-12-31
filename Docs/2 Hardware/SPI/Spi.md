# SPI 

## Modules/components

The SPI bus only will have the MicroSD Card module.

The CS line need to be used even though there is only one module on the SPI bus.

## SPI Conflicts

Not relevant as there is only one module.

## Note: a second SPI device later (for example an MPU6050)

At the moment the micro SD card driver is the only owner of the SPI bus.
`MicroSdCardDeviceModel` mounts the card with `esp_vfs_fat_sdspi_mount`, and that function
sets up the SPI bus (port SPI2, pins from `DeviceSettings`).
`SpiContext::Initialize()` does not initialize the loose `SpiDeviceDriver` for the SD card.

`SpiService` (M80) is the low-level ESP-IDF SPI master layer, with `SpiDeviceDriver` (M60) as its
wrapper. It supports only one device per port right now:

- `EspSpiService::ParamConfig()` calls both `spi_bus_initialize()` and `spi_bus_add_device()`
  in one step, and stores one handle per port.
- If the bus is already initialized (by the SD card), that call fails.

To add a second device on the same bus later:

1. Let `EspSpiService` initialize the bus once, then add each device with its own CS pin and
   clock speed (`spi_bus_add_device()`), and keep one handle per device.
2. Move the SD card to that shared service, so the card no longer calls
   `spi_bus_initialize()` itself.
3. Connect the new device (for example the MPU6050) to the same port (SPI2) with another CS pin.

This is not built yet. It is a note for later.

## See also

- [ESP32 S3 PIN SELECTIONS](../CorePcb/MicroController/PinSelection.md)
- [STORAGE](../../1%20System/StorageDD.md)
- [Permanent Storage](../../3%20Software/Framework/PermanentStorage.md)

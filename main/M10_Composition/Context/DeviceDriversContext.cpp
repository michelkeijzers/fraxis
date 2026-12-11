#include "DeviceDriversContext.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include <memory>

DeviceDriversContext::DeviceDriversContext(
    M90::Assert::IAssert& assert)
:
    _i2cDeviceDriver(nullptr),
    _spiDeviceDriver(nullptr),
    _lcd2004DeviceDriver(nullptr),
    _mcp23017DeviceDriver(nullptr),
    _microSdCardDeviceDriver(nullptr),
    _ds3231DeviceDriver(nullptr),
    _assert(assert)
{
    // No actions required.
}

void DeviceDriversContext::SetI2cDeviceDriver(
    std::unique_ptr<M60::I2c::I2cDeviceDriver> i2cDeviceDriver)
{
    _i2cDeviceDriver = std::move(i2cDeviceDriver);
}

void DeviceDriversContext::SetSpiDeviceDriver(
    std::unique_ptr<M60::Spi::SpiDeviceDriver> spiDeviceDriver)
{
    auto* realDriver = static_cast<M60::Spi::SpiDeviceDriver*>(spiDeviceDriver.release());
    _spiDeviceDriver = std::unique_ptr<M60::Spi::SpiDeviceDriver>(realDriver);
}

void DeviceDriversContext::SetLcd2004DeviceDriver(
    std::unique_ptr<M60::I2c::Lcd2004DeviceDriver> lcd2004DeviceDriver)
{
    _lcd2004DeviceDriver = std::move(lcd2004DeviceDriver);
}

void DeviceDriversContext::SetMcp23017DeviceDriver(
    std::unique_ptr<M60::I2c::Mcp23017DeviceDriver> mcp23017DeviceDriver)
{
    _mcp23017DeviceDriver = std::move(mcp23017DeviceDriver);
}

void DeviceDriversContext::SetMicroSdCardDeviceDriver(
    std::unique_ptr<M60::Spi::MicroSdCardDeviceDriver> microSdCardDeviceDriver)
{
    _microSdCardDeviceDriver = std::move(microSdCardDeviceDriver);
}

void DeviceDriversContext::SetDs3231DeviceDriver(
    std::unique_ptr<M60::I2c::Ds3231DeviceDriver> ds3231DeviceDriver)
{
    _ds3231DeviceDriver = std::move(ds3231DeviceDriver);
}

M60::I2c::II2cDeviceDriver& DeviceDriversContext::GetI2cTypedI2cDeviceDriver()
{
    return *_i2cDeviceDriver;
}

M60::Spi::ISpiDeviceDriver& DeviceDriversContext::GetSpiTypedSpiDeviceDriver()
{
    return *_spiDeviceDriver;
}

M60::I2c::ILcd2004DeviceDriver& DeviceDriversContext::GetSpecificTypedLcd2004DeviceDriver()
{
    return *_lcd2004DeviceDriver;
}

M60::IDeviceDriver& DeviceDriversContext::GetLcd2004DeviceDriver()
{
    return *_lcd2004DeviceDriver;
}

M60::I2c::IMcp23017DeviceDriver& DeviceDriversContext::GetSpecificTypedMcp23017DeviceDriver()
{
    return *_mcp23017DeviceDriver;
}

M60::IDeviceDriver& DeviceDriversContext::GetMcp23017DeviceDriver()
{
    return *_mcp23017DeviceDriver;
}

M60::Spi::IMicroSdCardDeviceDriver& DeviceDriversContext::GetSpecificTypedMicroSdCardDeviceDriver()
{
    return *_microSdCardDeviceDriver;
}

M60::IDeviceDriver& DeviceDriversContext::GetMicroSdCardDeviceDriver()
{
    return *_microSdCardDeviceDriver;
}

M60::I2c::IDs3231DeviceDriver& DeviceDriversContext::GetSpecificTypedDs3231DeviceDriver()
{
    return *_ds3231DeviceDriver;
}

M60::IDeviceDriver& DeviceDriversContext::GetDs3231DeviceDriver()
{
    return *_ds3231DeviceDriver;
}

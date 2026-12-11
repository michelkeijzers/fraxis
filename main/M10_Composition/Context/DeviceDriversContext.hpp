#pragma once

#include <memory>

#include "../../M30_Messages/Types.hpp"
#include "../../M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Spi/SpiDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"


namespace M60
{
    class IDeviceDriver;

    namespace I2c
    {
        class II2cDeviceDriver;
        class IMcp23017DeviceDriver;
        class ILcd2004DeviceDriver;
    }

    namespace Spi
    {
        class ISpiDeviceDriver;
    }

    namespace I2c
    {
        namespace DateTime
        {
            class Ds3231DeviceDriver;
        }
    }
}

namespace M90::Assert
{
    class IAssert;
}

class DeviceDriversContext
{
public:
    explicit DeviceDriversContext(
        M90::Assert::IAssert& assert);

    DeviceDriversContext(
        const DeviceDriversContext&) = delete;

    DeviceDriversContext& operator=(
        const DeviceDriversContext&) = delete;

    DeviceDriversContext(
        DeviceDriversContext&&) = delete;

    DeviceDriversContext& operator=(
        DeviceDriversContext&&) = delete;

    ~DeviceDriversContext() = default;

    void SetI2cDeviceDriver(
        std::unique_ptr<M60::I2c::I2cDeviceDriver> i2cDeviceDriver);

    void SetSpiDeviceDriver(
        std::unique_ptr<M60::Spi::SpiDeviceDriver> spiDeviceDriver);

    void SetLcd2004DeviceDriver(
        std::unique_ptr<M60::I2c::Lcd2004DeviceDriver> lcd2004DeviceDriver);

    void SetMcp23017DeviceDriver(
        std::unique_ptr<M60::I2c::Mcp23017DeviceDriver> mcp23017DeviceDriver);

    void SetTm1637CentralPanelDeviceDriver(
        std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver> 
            tm1637DeviceDriverCentralPanel);

    void SetTm1637Player1DeviceDriver(
        std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver> tm1637DeviceDriverPlayer1);

    void SetTm1637Player2DeviceDriver(
        std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver> tm1637DeviceDriverPlayer2);

    void SetMicroSdCardDeviceDriver(
        std::unique_ptr<M60::Spi::MicroSdCardDeviceDriver> microSdCardDeviceDriver);

    void SetDs3231DeviceDriver(
        std::unique_ptr<M60::I2c::Ds3231DeviceDriver> ds3231DeviceDriver);
    
    M60::I2c::II2cDeviceDriver& GetI2cTypedI2cDeviceDriver();

    M60::Spi::ISpiDeviceDriver& GetSpiTypedSpiDeviceDriver();

    M60::I2c::ILcd2004DeviceDriver& GetSpecificTypedLcd2004DeviceDriver();

    M60::IDeviceDriver& GetLcd2004DeviceDriver();

    M60::I2c::IMcp23017DeviceDriver& GetSpecificTypedMcp23017DeviceDriver();

    M60::IDeviceDriver& GetMcp23017DeviceDriver();

    M60::SevenSegmentsDisplays::ITm1637DeviceDriver&
        GetSpecificTypedTm1637DeviceDriverCentralPanel();

    M60::IDeviceDriver& GetTm1637DeviceDriverCentralPanel();

    M60::SevenSegmentsDisplays::ITm1637DeviceDriver&
        GetSpecificTypedTm1637DeviceDriverPlayer1();

    M60::IDeviceDriver& GetTm1637DeviceDriverPlayer1();

    M60::SevenSegmentsDisplays::ITm1637DeviceDriver&
        GetSpecificTypedTm1637DeviceDriverPlayer2();

    M60::IDeviceDriver& GetTm1637DeviceDriverPlayer2();
    
    M60::IDeviceDriver& GetTm1637DeviceDriverId(
        Types::ETm1637Id tm1637id);
    
    M60::Spi::IMicroSdCardDeviceDriver& GetSpecificTypedMicroSdCardDeviceDriver();
    
    M60::IDeviceDriver& GetMicroSdCardDeviceDriver();

    M60::IDeviceDriver& GetInmp1441DeviceDriver();
    
    M60::I2c::IDs3231DeviceDriver& GetSpecificTypedDs3231DeviceDriver();

    M60::IDeviceDriver& GetDs3231DeviceDriver();

private:
    std::unique_ptr<M60::I2c::I2cDeviceDriver> _i2cDeviceDriver;

    std::unique_ptr<M60::Spi::SpiDeviceDriver> _spiDeviceDriver;

    std::unique_ptr<M60::I2c::Lcd2004DeviceDriver> _lcd2004DeviceDriver;

    std::unique_ptr<M60::I2c::Mcp23017DeviceDriver> _mcp23017DeviceDriver;

    std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver> _tm1637DeviceDriverCentralPanel;

    std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver> _tm1637DeviceDriverPlayer1;

    std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver> _tm1637DeviceDriverPlayer2;

    std::unique_ptr<M60::Spi::MicroSdCardDeviceDriver> _microSdCardDeviceDriver;

    std::unique_ptr<M60::I2c::Ds3231DeviceDriver> _ds3231DeviceDriver;

    M90::Assert::IAssert &_assert;
};

#pragma once

#include <memory>

// Forward declarations of device models

namespace M50
{
    class IDeviceModel;
}

namespace M50::I2c
{
    class ILcd2004DeviceModel;
    class Lcd2004DeviceModel;
    class IMcp23017DeviceModel;
    class Mcp23017DeviceModel;
    class IDs3231DeviceModel;
    class Ds3231DeviceModel;
}

namespace M50::SevenSegmentsDisplays
{
    class ITm1637DeviceModel;
    class Tm1637DeviceModel;
}

namespace M50::Spi
{
    class IMicroSdCardDeviceModel;
    class MicroSdCardDeviceModel;
}

class DeviceModelsContext
{
public:
    // Do not make = default.
    DeviceModelsContext();

    DeviceModelsContext(
        const DeviceModelsContext&) = delete;

    DeviceModelsContext& operator=(
        const DeviceModelsContext&) = delete;

    DeviceModelsContext(
        DeviceModelsContext&&) = delete;

    DeviceModelsContext& operator=(
        DeviceModelsContext&&) = delete;

    // Do not make = default.
    ~DeviceModelsContext();

    void Set(
        std::unique_ptr<M50::I2c::Lcd2004DeviceModel> lcd2004DeviceModel,
        std::unique_ptr<M50::I2c::Mcp23017DeviceModel> mcp23017DeviceModel,
        std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> 
            tm1637DeviceModelCentralPanel,
        std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> 
            tm1637DeviceModelPlayer1,
        std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> 
            tm1637DeviceModelPlayer2,
        std::unique_ptr<M50::Spi::MicroSdCardDeviceModel> microSdCardDeviceModel,
        std::unique_ptr<M50::I2c::Ds3231DeviceModel> ds3231DeviceModel
    );

    M50::I2c::ILcd2004DeviceModel& GetSpecificTypedLcd2004DeviceModel();

    M50::IDeviceModel& GetLcd2004DeviceModel();

    M50::I2c::IMcp23017DeviceModel& GetSpecificTypedMcp23017DeviceModel();

    M50::IDeviceModel& GetMcp23017DeviceModel();

    M50::SevenSegmentsDisplays::ITm1637DeviceModel& GetSpecificTypedTm1637DeviceModelCentralPanel();

    M50::IDeviceModel& GetTm1637DeviceModelCentralPanel();

    M50::SevenSegmentsDisplays::ITm1637DeviceModel& GetSpecificTypedTm1637DeviceModelPlayer1();

    M50::IDeviceModel& GetTm1637DeviceModelPlayer1();

    M50::SevenSegmentsDisplays::ITm1637DeviceModel& GetSpecificTypedTm1637DeviceModelPlayer2();

    M50::IDeviceModel& GetTm1637DeviceModelPlayer2();

    M50::Spi::IMicroSdCardDeviceModel &GetSpecificTypedMicroSdCardDeviceModel();

    M50::IDeviceModel& GetMicroSdCardDeviceModel();

    M50::I2c::IDs3231DeviceModel& GetSpecificTypedDs3231DeviceModel();

    M50::IDeviceModel& GetDs3231DeviceModel();

private:
    std::unique_ptr<M50::I2c::Lcd2004DeviceModel> _lcd2004DeviceModel;

    std::unique_ptr<M50::I2c::Mcp23017DeviceModel> _mcp23017DeviceModel;

    std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> _tm1637DeviceModelCentralPanel;

    std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> _tm1637DeviceModelPlayer1;

    std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> _tm1637DeviceModelPlayer2;

    std::unique_ptr<M50::Spi::MicroSdCardDeviceModel> _microSdCardDeviceModel;

    std::unique_ptr<M50::I2c::Ds3231DeviceModel> _ds3231DeviceModel;
};

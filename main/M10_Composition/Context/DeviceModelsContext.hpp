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
    class IDateTimeDeviceModel;
    class DateTimeDeviceModel;
}

namespace M50::SevenSegmentsDisplays
{
    class ITm1637DeviceModel;
    class Tm1637DeviceModel;
}

namespace M50::Ws28xx
{
    class IWs28xxDeviceModel;
    class Ws28xxDeviceModel;
}

namespace M50::Spi
{
    class IMicroSdCardDeviceModel;
    class MicroSdCardDeviceModel;
}

namespace M50::I2s
{
    class II2sDeviceModel;
    class I2sDeviceModel;
    class IInmp1441DeviceModel;
    class Inmp1441DeviceModel;
    class IMax53987aDeviceModel;
    class Max53987aDeviceModel;
}

namespace M50::PassiveBuzzer
{
    class IPassiveBuzzerDeviceModel;
    class PassiveBuzzerDeviceModel;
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
        std::unique_ptr<M50::Ws28xx::Ws28xxDeviceModel> ws28xxDeviceModel,
        std::unique_ptr<M50::Spi::MicroSdCardDeviceModel> microSdCardDeviceModel,
        std::unique_ptr<M50::I2s::I2sDeviceModel> i2sDeviceModel,
        std::unique_ptr<M50::I2s::Inmp1441DeviceModel> inmp1441DeviceModel,
        std::unique_ptr<M50::I2s::Max53987aDeviceModel> max53987aDeviceModel,
        std::unique_ptr<M50::PassiveBuzzer::PassiveBuzzerDeviceModel> passiveBuzzerDeviceModel,
        std::unique_ptr<M50::I2c::DateTimeDeviceModel> dateTimeDeviceModel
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

    M50::Ws28xx::IWs28xxDeviceModel& GetSpecificTypedWs28xxDeviceModel();

    M50::IDeviceModel& GetWs28xxDeviceModel();

    M50::Spi::IMicroSdCardDeviceModel &GetSpecificTypedMicroSdCardDeviceModel();

    M50::IDeviceModel& GetMicroSdCardDeviceModel();

    M50::I2s::II2sDeviceModel& GetSpecificTypedI2sDeviceModel();

    M50::IDeviceModel& GetI2sDeviceModel();

    M50::I2s::IInmp1441DeviceModel& GetSpecificTypedInmp1441DeviceModel();

    M50::IDeviceModel& GetInmp1441DeviceModel();

    M50::I2s::IMax53987aDeviceModel& GetSpecificTypedMax53987aDeviceModel();

    M50::IDeviceModel& GetMax53987aDeviceModel();

    M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& GetSpecificTypedPassiveBuzzerDeviceModel();

    M50::IDeviceModel& GetPassiveBuzzerDeviceModel();

    M50::I2c::IDateTimeDeviceModel& GetSpecificTypedDateTimeDeviceModel();

    M50::IDeviceModel& GetDateTimeDeviceModel();

private:
    std::unique_ptr<M50::I2c::Lcd2004DeviceModel> _lcd2004DeviceModel;

    std::unique_ptr<M50::I2c::Mcp23017DeviceModel> _mcp23017DeviceModel;

    std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> _tm1637DeviceModelCentralPanel;

    std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> _tm1637DeviceModelPlayer1;

    std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> _tm1637DeviceModelPlayer2;

    std::unique_ptr<M50::Ws28xx::Ws28xxDeviceModel> _ws28xxDeviceModel;

    std::unique_ptr<M50::Spi::MicroSdCardDeviceModel> _microSdCardDeviceModel;

    std::unique_ptr<M50::I2s::I2sDeviceModel> _i2sDeviceModel;

    std::unique_ptr<M50::I2s::Inmp1441DeviceModel> _inmp1441DeviceModel;

    std::unique_ptr<M50::I2s::Max53987aDeviceModel> _max53987aDeviceModel;

    std::unique_ptr<M50::PassiveBuzzer::PassiveBuzzerDeviceModel> _passiveBuzzerDeviceModel;

    std::unique_ptr<M50::I2c::DateTimeDeviceModel> _dateTimeDeviceModel;
};

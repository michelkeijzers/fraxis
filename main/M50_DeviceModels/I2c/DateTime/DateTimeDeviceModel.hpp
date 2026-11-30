#pragma once

#include "IDateTimeDeviceModel.hpp"
#include "../../DeviceModel.hpp"
#include <cstdint>

namespace M60::I2c::DateTime
{
    class Ds3231DeviceDriver;
}

namespace M50::I2c
{
    class DateTimeDeviceModel : public DeviceModel, public IDateTimeDeviceModel
    {
    public:
        DateTimeDeviceModel(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        DateTimeDeviceModel(
            const DateTimeDeviceModel&) = delete;

        DateTimeDeviceModel& operator=(
            const DateTimeDeviceModel&) = delete;

        DateTimeDeviceModel(
            DateTimeDeviceModel&&) = delete;

        DateTimeDeviceModel& operator=(
            DateTimeDeviceModel&&) = delete;

        ~DateTimeDeviceModel() override;

        [[nodiscard]] uint8_t GetI2cAddress() const override;

        void SetI2cAddress(
            uint8_t i2cAddress) override;

        void Initialize() override;

        void SetDs3231DeviceDriver(
            M60::I2c::DateTime::Ds3231DeviceDriver& ds3231DeviceDriver);

        [[nodiscard]] DateTime GetDateTime() const override;

        void SetDateTime(
            const DateTime& dateTime) override;

        [[nodiscard]] float GetTemperature() const override;

    private:
        uint8_t _i2cAddress;
        DateTime _dateTime;
        float _temperature;
        M60::I2c::DateTime::Ds3231DeviceDriver* _ds3231DeviceDriver;
    };
}

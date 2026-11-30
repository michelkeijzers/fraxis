#pragma once

#include "../../DeviceDriver.hpp"
#include <cstdint>

namespace M50::I2c
{
    class IDateTimeDeviceModel;
}

namespace M60::I2c
{
    class I2cDeviceDriver;
}

namespace M81
{
    class IRtosTask;
}

namespace M60::I2c::DateTime
{
    class Ds3231DeviceDriver : public DeviceDriver
    {
    public:
        struct DateTime
        {
            uint16_t year;
            uint8_t month;
            uint8_t day;
            uint8_t hour;
            uint8_t minute;
            uint8_t second;
            uint8_t dayOfWeek; // 1-7 (Sunday = 1)
        };

        Ds3231DeviceDriver(
            M60::I2c::I2cDeviceDriver& i2cDeviceDriver,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        Ds3231DeviceDriver(
            const Ds3231DeviceDriver&) = delete;

        Ds3231DeviceDriver& operator=(
            const Ds3231DeviceDriver&) = delete;

        Ds3231DeviceDriver(
            Ds3231DeviceDriver&&) = delete;

        Ds3231DeviceDriver& operator=(
            Ds3231DeviceDriver&&) = delete;

        ~Ds3231DeviceDriver() override = default;

        void SetRtosTask(
            M81::IRtosTask& rtosTask);

        void SetI2cAddress(
            uint8_t i2cAddress);

        void SetDateTimeDeviceModel(
            M50::I2c::IDateTimeDeviceModel& dateTimeDeviceModel);

        void Initialize() override;

        void GetDateTime(
            DateTime& dateTime);

        void SetDateTime(
            const DateTime& dateTime);

        float GetTemperature();

    private:
        uint8_t _i2cAddress;
        M60::I2c::I2cDeviceDriver& _i2cDeviceDriver;
        M81::IRtosTask* _rtosTask;
        M90::Assert::IAssert& _assert;
        M90::Log::ILog& _log;
        M50::I2c::IDateTimeDeviceModel* _dateTimeDeviceModel;

        void ReadDateTimeRegisters(
            uint8_t* data);

        void WriteDateTimeRegisters(
            const uint8_t* data);

        uint8_t DecimalToBcd(
            uint8_t value);

        uint8_t BcdToDecimal(
            uint8_t value);
    };
}

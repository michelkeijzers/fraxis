#pragma once

#include "../../DeviceDriver.hpp"
#include <cstdint>

namespace M50::I2c
{
    class IDs3231DeviceModel;
}

namespace M60::I2c
{
    class II2cDeviceDriver;
}

namespace M81::RtosTask
{
    class IRtosTask;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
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
            M60::I2c::II2cDeviceDriver& i2cDeviceDriver,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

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
            M81::RtosTask::IRtosTask& rtosTask);

        void SetI2cAddress(
            uint8_t i2cAddress);

        void SetDs3231DeviceModel(
            M50::I2c::IDs3231DeviceModel& ds3231DeviceModel);

        void Initialize() override;

        void GetDateTime(
            DateTime& dateTime);

        void SetDateTime(
            const DateTime& dateTime);

        float GetTemperature();

    private:
        uint8_t _i2cAddress;
        M60::I2c::II2cDeviceDriver& _i2cDeviceDriver;
        M81::RtosTask::IRtosTask* _rtosTask;
        M90::Assert::IAssert& _assert;
        M90::Log::ILog& _log;
        M50::I2c::IDs3231DeviceModel* _ds3231DeviceModel;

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

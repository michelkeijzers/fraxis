// @file Ds3231DeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IDs3231DeviceDriver.hpp"
#include "../../DeviceDriver.hpp"
#include  "../../../M40_DomainModels/I2c/DateTime/IDateTimeDomainModel.hpp"
#include <cstdint>

namespace M50::I2c
{
    class IDs3231DeviceModel;
}

namespace M60::I2c
{
    class II2cDeviceDriver;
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

namespace M60::I2c
{
    class Ds3231DeviceDriver : public DeviceDriver, public IDs3231DeviceDriver
    {
    public:
        Ds3231DeviceDriver(
            uint8_t i2cAddress,
            M50::IDeviceModel& deviceModel,
            M50::I2c::IDs3231DeviceModel& ds3231DeviceModel,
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
            M81::RtosTask::IRtosTask& rtosTask) override;

        void Initialize() override;

        const M30::Types::DateTimeStamp GetDateTime() override;

        void SetDateTime(
            const M30::Types::DateTimeStamp dateTime) override;

        float GetTemperature() override;

    private:
        M50::I2c::IDs3231DeviceModel& _ds3231DeviceModel;

        uint8_t _i2cAddress;

        M60::I2c::II2cDeviceDriver& _i2cDeviceDriver;

        M30::Types::DateTimeStamp _dateTimeStamp;

        float _temperature;

        bool _errorLogged;

        M81::RtosTask::IRtosTask* _rtosTask;

        M90::Assert::IAssert& _assert;

        M90::Log::ILog& _log;

        bool ReadDateTimeRegisters(
            uint8_t* data);

        bool WriteDateTimeRegisters(
            const uint8_t* data);

        uint8_t DecimalToBcd(
            uint8_t value);

        uint8_t BcdToDecimal(
            uint8_t value);
    };
}

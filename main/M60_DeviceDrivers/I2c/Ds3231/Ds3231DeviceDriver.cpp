// @file Ds3231DeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Ds3231DeviceDriver.hpp"
#include "../../../M00_System/BuildFlags.hpp"
#include "../../../M40_DomainModels/I2c/DateTime/IDateTimeDomainModel.hpp"
#include "../../../M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../../../M90_Utilities/Log/ILog.hpp"
#include "../../I2c/I2cDeviceDriver.hpp"

namespace M60::I2c
{
Ds3231DeviceDriver::Ds3231DeviceDriver(
    uint8_t i2cAddress, M50::IDeviceModel &deviceModel,
    M50::I2c::IDs3231DeviceModel &ds3231DeviceModel,
    M60::I2c::II2cDeviceDriver &i2cDeviceDriver, M90::Assert::IAssert &assert,
    M90::Log::ILog &log, M90::String::IStringUtilities &stringUtilities)
    : DeviceDriver(deviceModel, assert, stringUtilities),
      _ds3231DeviceModel(ds3231DeviceModel), _i2cAddress(i2cAddress),
      _i2cDeviceDriver(i2cDeviceDriver), _dateTimeStamp(), _temperature(0.0f),
      _errorLogged(false), _rtosTask(nullptr), _assert(assert), _log(log)
{
    // No functionality required.
}

    void Ds3231DeviceDriver::SetRtosTask(
        M81::RtosTask::IRtosTask& rtosTask)
    {
        _rtosTask = &rtosTask;
    }

    void Ds3231DeviceDriver::Initialize()
    {
        // DS3231 initialization is minimal - just needs I2C to be initialized
        MarkInitialized();
    }

    const M30::Types::DateTimeStamp Ds3231DeviceDriver::GetDateTime()
    {
#if FRAXIS_DISABLE_DS3231
        return _dateTimeStamp;
#endif
        uint8_t data[7] = {};
        if (!ReadDateTimeRegisters(data))
        {
            if (!_errorLogged)
            {
                _log.Text(M30::Types::ETaskId::I2cTask, "DS3231 read failed",
                          M30::Types::ELogLevel::Error);
                _errorLogged = true;
            }
            return _dateTimeStamp;
        }

        _errorLogged = false;
        _dateTimeStamp.second = BcdToDecimal(data[0]);
        _dateTimeStamp.minute = BcdToDecimal(data[1]);
        _dateTimeStamp.hour = BcdToDecimal(data[2]);
        _dateTimeStamp.dayOfWeek = data[3];
        _dateTimeStamp.day = BcdToDecimal(data[4]);
        _dateTimeStamp.month = BcdToDecimal(data[5]);
        _dateTimeStamp.year = BcdToDecimal(data[6]) + 2000;
        return _dateTimeStamp;
    }

    void Ds3231DeviceDriver::SetDateTime(
        const M30::Types::DateTimeStamp dateTime)
    {
#if FRAXIS_DISABLE_DS3231
        (void)dateTime;
        return;
#endif
        uint8_t data[7];
        data[0] = DecimalToBcd(dateTime.second);
        data[1] = DecimalToBcd(dateTime.minute);
        data[2] = DecimalToBcd(dateTime.hour);
        data[3] = dateTime.dayOfWeek;
        data[4] = DecimalToBcd(dateTime.day);
        data[5] = DecimalToBcd(dateTime.month);
        data[6] = DecimalToBcd(static_cast<uint8_t>(dateTime.year - 2000));

        if (!WriteDateTimeRegisters(data))
        {
            _log.Text(M30::Types::ETaskId::I2cTask, "DS3231 write failed",
                      M30::Types::ELogLevel::Error);
        }
    }

    float Ds3231DeviceDriver::GetTemperature()
    {
#if FRAXIS_DISABLE_DS3231
        return _temperature;
#endif
        uint8_t data[2] = {};
        if (!_i2cDeviceDriver.ReadRegister(_i2cAddress, 0x11, data, 2))
        {
            if (!_errorLogged)
            {
                _log.Text(M30::Types::ETaskId::I2cTask,
                          "DS3231 temperature read failed",
                          M30::Types::ELogLevel::Error);
                _errorLogged = true;
            }
            return _temperature;
        }

        _errorLogged = false;
        const int16_t rawTemp = static_cast<int16_t>(
            (static_cast<uint16_t>(data[0]) << 8) | data[1]);
        _temperature = rawTemp / 256.0f;
        return _temperature;
    }

    bool Ds3231DeviceDriver::ReadDateTimeRegisters(uint8_t *data)
    {
        return _i2cDeviceDriver.ReadRegister(_i2cAddress, 0x00, data, 7);
    }

    bool Ds3231DeviceDriver::WriteDateTimeRegisters(const uint8_t *data)
    {
        return _i2cDeviceDriver.WriteRegister(_i2cAddress, 0x00, data, 7);
    }

    uint8_t Ds3231DeviceDriver::DecimalToBcd(
        uint8_t value)
    {
        return static_cast<uint8_t>(((value / 10) << 4) + (value % 10));
    }

    uint8_t Ds3231DeviceDriver::BcdToDecimal(
        uint8_t value)
    {
        return static_cast<uint8_t>(((value >> 4) * 10) + (value&  0x0F));
    }
}

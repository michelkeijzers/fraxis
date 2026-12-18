// @file Ds3231DeviceModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Ds3231DeviceModel.hpp"
#include "../../../M40_DomainModels/I2c/DateTime/IDateTimeDomainModel.hpp"
#include "../../../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"

namespace M50::I2c
{
    Ds3231DeviceModel::Ds3231DeviceModel(
        M60::I2c::IDs3231DeviceDriver& ds3231DeviceDriver,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    : 
        DeviceModel(assert, log, stringUtilities),
        _i2cAddress(0),
        _dateTimeStamp(),
        _temperature(0.0f),
        _ds3231DeviceDriver(ds3231DeviceDriver)
    {
        // No functionality required.
    }

    Ds3231DeviceModel::~Ds3231DeviceModel() = default;

    uint8_t Ds3231DeviceModel::GetI2cAddress() const
    {
        return _i2cAddress;
    }

    void Ds3231DeviceModel::Initialize()
    {
        // No functionality required.
    }

    M30::Types::DateTimeStamp Ds3231DeviceModel::GetDateTime()
    {
        _dateTimeStamp = _ds3231DeviceDriver.GetDateTime();
        return _dateTimeStamp;
    }

    void Ds3231DeviceModel::SetDateTime(
        const M30::Types::DateTimeStamp dateTime)
    {
        _dateTimeStamp.year = dateTime.year;
        _dateTimeStamp.month = dateTime.month;
        _dateTimeStamp.day = dateTime.day;
        _dateTimeStamp.hour = dateTime.hour;
        _dateTimeStamp.minute = dateTime.minute;
        _dateTimeStamp.second = dateTime.second;
        _dateTimeStamp.dayOfWeek = dateTime.dayOfWeek;

        M30::Types::DateTimeStamp dt;
        dt.year = dateTime.year;
        dt.month = dateTime.month;
        dt.day = dateTime.day;
        dt.hour = dateTime.hour;
        dt.minute = dateTime.minute;
        dt.second = dateTime.second;
        dt.dayOfWeek = dateTime.dayOfWeek;
        _ds3231DeviceDriver.SetDateTime(dt);
    }

    float Ds3231DeviceModel::GetTemperature()
    {
        _temperature = _ds3231DeviceDriver.GetTemperature();
        return _temperature;
    }
}
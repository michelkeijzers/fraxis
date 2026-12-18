// @file DateTimeDomainModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DateTimeDomainModel.hpp"
#include "../../../M50_DeviceModels/I2c/Ds3231/IDs3231DeviceModel.hpp"

namespace M40::I2c
{
    DateTimeDomainModel::DateTimeDomainModel(
        M50::IDeviceModel& deviceModel,
        M50::I2c::IDs3231DeviceModel& ds3231DeviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    : 
        DomainModel(deviceModel, assert, log),
        _ds3231DeviceModel(ds3231DeviceModel)
    {
        // No functionality required.
    }

    M50::I2c::IDs3231DeviceModel& DateTimeDomainModel::GetDs3231DeviceModel()
    {
        return _ds3231DeviceModel;
    }

    M30::Types::DateTimeStamp DateTimeDomainModel::GetDateTime() const
    {
        M30::Types::DateTimeStamp dateTimeStamp = _ds3231DeviceModel.GetDateTime();
        return dateTimeStamp;
    }

    void DateTimeDomainModel::SetDateTime(
        const M30::Types::DateTimeStamp dateTime)
    {
        M30::Types::DateTimeStamp dateTimeStamp;
        dateTimeStamp.year = dateTime.year;
        dateTimeStamp.month = dateTime.month;
        dateTimeStamp.day = dateTime.day;
        dateTimeStamp.hour = dateTime.hour;
        dateTimeStamp.minute = dateTime.minute;
        dateTimeStamp.second = dateTime.second;
        dateTimeStamp.dayOfWeek = dateTime.dayOfWeek;
        _ds3231DeviceModel.SetDateTime(dateTimeStamp);
    }

    float DateTimeDomainModel::GetTemperature() const
    {
        return _ds3231DeviceModel.GetTemperature();
    }
}

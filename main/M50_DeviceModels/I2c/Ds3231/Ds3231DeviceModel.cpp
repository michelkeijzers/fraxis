// @file Ds3231DeviceModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Ds3231DeviceModel.hpp"
#include "../../../M40_DomainModels/I2c/DateTime/IDateTimeDomainModel.hpp"
#include "../../../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
#include "../../../M90_Utilities/Assert/IAssert.hpp"

namespace M50::I2c
{
    Ds3231DeviceModel::Ds3231DeviceModel(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    : 
        DeviceModel(assert, log, stringUtilities),
        _i2cAddress(0),
        _dateTimeStamp(),
        _temperature(0.0f),
        _ds3231DeviceDriver(nullptr)
    {
        // No functionality required.
    }

    Ds3231DeviceModel::~Ds3231DeviceModel() = default;

    void Ds3231DeviceModel::SetDeviceDriver(
        M60::I2c::IDs3231DeviceDriver& ds3231DeviceDriver)
    {
        _ds3231DeviceDriver = &ds3231DeviceDriver;
    }

    uint8_t Ds3231DeviceModel::GetI2cAddress() const
    {
        return _i2cAddress;
    }

    void Ds3231DeviceModel::Initialize()
    {
        // No functionality required.
        MarkInitialized();
    }

    M30::Types::DateTimeStamp Ds3231DeviceModel::GetDateTime()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        GetAssert().IsNotNullptr(
            M30::Types::ETaskId::I2cTask,
            _ds3231DeviceDriver,
            "_ds3231DeviceDriver");

        if (_ds3231DeviceDriver != nullptr)
        {
            _dateTimeStamp = _ds3231DeviceDriver->GetDateTime();
        }

        return _dateTimeStamp;
    }

    void Ds3231DeviceModel::SetDateTime(
        const M30::Types::DateTimeStamp dateTime)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _dateTimeStamp.year = dateTime.year;
        _dateTimeStamp.month = dateTime.month;
        _dateTimeStamp.day = dateTime.day;
        _dateTimeStamp.hour = dateTime.hour;
        _dateTimeStamp.minute = dateTime.minute;
        _dateTimeStamp.second = dateTime.second;
        _dateTimeStamp.dayOfWeek = dateTime.dayOfWeek;

        GetAssert().IsNotNullptr(
            M30::Types::ETaskId::I2cTask,
            _ds3231DeviceDriver,
            "_ds3231DeviceDriver");

        if (_ds3231DeviceDriver != nullptr)
        {
            _ds3231DeviceDriver->SetDateTime(dateTime);
        }
    }

    float Ds3231DeviceModel::GetTemperature()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        GetAssert().IsNotNullptr(
            M30::Types::ETaskId::I2cTask,
            _ds3231DeviceDriver,
            "_ds3231DeviceDriver");

        if (_ds3231DeviceDriver != nullptr)
        {
            _temperature = _ds3231DeviceDriver->GetTemperature();
        }

        return _temperature;
    }
}
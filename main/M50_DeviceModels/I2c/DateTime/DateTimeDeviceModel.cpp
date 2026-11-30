#include "DateTimeDeviceModel.hpp"
#include "../../../M60_DeviceDrivers/I2c/DateTime/Ds3231DeviceDriver.hpp"

namespace M50::I2c
{
    DateTimeDeviceModel::DateTimeDeviceModel(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    : DeviceModel(assert, log, stringUtilities),
      _i2cAddress(0),
      _dateTime({0, 0, 0, 0, 0, 0, 0}),
      _temperature(0.0f),
      _ds3231DeviceDriver(nullptr)
    {
    }

    DateTimeDeviceModel::~DateTimeDeviceModel()
    {
    }

    uint8_t DateTimeDeviceModel::GetI2cAddress() const
    {
        return _i2cAddress;
    }

    void DateTimeDeviceModel::SetI2cAddress(
        uint8_t i2cAddress)
    {
        _i2cAddress = i2cAddress;
    }

    void DateTimeDeviceModel::SetDs3231DeviceDriver(
        M60::I2c::DateTime::Ds3231DeviceDriver& ds3231DeviceDriver)
    {
        _ds3231DeviceDriver = &ds3231DeviceDriver;
    }

    void DateTimeDeviceModel::Initialize()
    {
    }

    IDateTimeDeviceModel::DateTime DateTimeDeviceModel::GetDateTime() const
    {
        if (_ds3231DeviceDriver != nullptr)
        {
            M60::I2c::DateTime::Ds3231DeviceDriver::DateTime dt;
            _ds3231DeviceDriver->GetDateTime(dt);
            _dateTime = {dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second, dt.dayOfWeek};
        }
        return _dateTime;
    }

    void DateTimeDeviceModel::SetDateTime(
        const DateTime& dateTime)
    {
        _dateTime = dateTime;
        if (_ds3231DeviceDriver != nullptr)
        {
            M60::I2c::DateTime::Ds3231DeviceDriver::DateTime dt;
            dt.year = dateTime.year;
            dt.month = dateTime.month;
            dt.day = dateTime.day;
            dt.hour = dateTime.hour;
            dt.minute = dateTime.minute;
            dt.second = dateTime.second;
            dt.dayOfWeek = dateTime.dayOfWeek;
            _ds3231DeviceDriver->SetDateTime(dt);
        }
    }

    float DateTimeDeviceModel::GetTemperature() const
    {
        if (_ds3231DeviceDriver != nullptr)
        {
            _temperature = _ds3231DeviceDriver->GetTemperature();
        }
        return _temperature;
    }
}

#include "Ds3231DeviceModel.hpp"
#include "../../../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"

namespace M50::I2c
{
    Ds3231DeviceModel::Ds3231DeviceModel(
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

    Ds3231DeviceModel::~Ds3231DeviceModel()
    {
    }

    uint8_t Ds3231DeviceModel::GetI2cAddress() const
    {
        return _i2cAddress;
    }

    void Ds3231DeviceModel::SetI2cAddress(uint8_t i2cAddress)
    {
        _i2cAddress = i2cAddress;
    }

    void Ds3231DeviceModel::SetDs3231DeviceDriver(
        M60::I2c::DateTime::Ds3231DeviceDriver& ds3231DeviceDriver)
    {
        _ds3231DeviceDriver = &ds3231DeviceDriver;
    }

    void Ds3231DeviceModel::Initialize()
    {
    }

    IDs3231DeviceModel::DateTime Ds3231DeviceModel::GetDateTime() const
    {
        if (_ds3231DeviceDriver != nullptr)
        {
            M60::I2c::DateTime::Ds3231DeviceDriver::DateTime dt;
            _ds3231DeviceDriver->GetDateTime(dt);
            _dateTime.year = dt.year;
            _dateTime.month = dt.month;
            _dateTime.day = dt.day;
            _dateTime.hour = dt.hour;
            _dateTime.minute = dt.minute;
            _dateTime.second = dt.second;
            _dateTime.dayOfWeek = dt.dayOfWeek;
        }
        return _dateTime;
    }

    void Ds3231DeviceModel::SetDateTime(const DateTime& dateTime)
    {
        _dateTime.year = dateTime.year;
        _dateTime.month = dateTime.month;
        _dateTime.day = dateTime.day;
        _dateTime.hour = dateTime.hour;
        _dateTime.minute = dateTime.minute;
        _dateTime.second = dateTime.second;
        _dateTime.dayOfWeek = dateTime.dayOfWeek;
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

    float Ds3231DeviceModel::GetTemperature() const
    {
        if (_ds3231DeviceDriver != nullptr)
        {
            _temperature = _ds3231DeviceDriver->GetTemperature();
        }
        return _temperature;
    }
}
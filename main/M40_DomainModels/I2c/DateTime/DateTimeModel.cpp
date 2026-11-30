#include "DateTimeModel.hpp"
#include "../../../M50_DeviceModels/I2c/DateTime/IDateTimeDeviceModel.hpp"

namespace M40::I2c
{
    DateTimeModel::DateTimeModel(
        M50::I2c::IDateTimeDeviceModel& dateTimeDeviceModel,
        M50::IDeviceModel& deviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    : DomainModel(deviceModel, assert, log),
      _dateTimeDeviceModel(dateTimeDeviceModel)
    {
    }

    M50::I2c::IDateTimeDeviceModel& DateTimeModel::GetDateTimeDeviceModel()
    {
        return _dateTimeDeviceModel;
    }

    DateTime DateTimeModel::GetDateTime() const
    {
        M50::I2c::IDateTimeDeviceModel::DateTime dt = _dateTimeDeviceModel.GetDateTime();
        return {dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second, dt.dayOfWeek};
    }

    void DateTimeModel::SetDateTime(
        const DateTime& dateTime)
    {
        M50::I2c::IDateTimeDeviceModel::DateTime dt;
        dt.year = dateTime.year;
        dt.month = dateTime.month;
        dt.day = dateTime.day;
        dt.hour = dateTime.hour;
        dt.minute = dateTime.minute;
        dt.second = dateTime.second;
        dt.dayOfWeek = dateTime.dayOfWeek;
        _dateTimeDeviceModel.SetDateTime(dt);
    }

    float DateTimeModel::GetTemperature() const
    {
        return _dateTimeDeviceModel.GetTemperature();
    }
}

#include "DateTimeModel.hpp"
#include "../../../M50_DeviceModels/I2c/Ds3231/IDs3231DeviceModel.hpp"

namespace M40::I2c
{
    DateTimeModel::DateTimeModel(
        M50::I2c::IDs3231DeviceModel& ds3231DeviceModel,
        M50::IDeviceModel& deviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    : DomainModel(deviceModel, assert, log),
      _ds3231DeviceModel(ds3231DeviceModel)
    {
    }

    M50::I2c::IDs3231DeviceModel& DateTimeModel::GetDs3231DeviceModel()
    {
        return _ds3231DeviceModel;
    }

    DateTimeModel::DateTime DateTimeModel::GetDateTime() const
    {
        M50::I2c::IDs3231DeviceModel::DateTime dt = _ds3231DeviceModel.GetDateTime();
        return {dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second, dt.dayOfWeek};
    }

    void DateTimeModel::SetDateTime(
        const DateTime& dateTime)
    {
        M50::I2c::IDs3231DeviceModel::DateTime dt;
        dt.year = dateTime.year;
        dt.month = dateTime.month;
        dt.day = dateTime.day;
        dt.hour = dateTime.hour;
        dt.minute = dateTime.minute;
        dt.second = dateTime.second;
        dt.dayOfWeek = dateTime.dayOfWeek;
        _ds3231DeviceModel.SetDateTime(dt);
    }

    float DateTimeModel::GetTemperature() const
    {
        return _ds3231DeviceModel.GetTemperature();
    }
}

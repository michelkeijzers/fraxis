#pragma once

#include "../../DomainModel.hpp"
#include <cstdint>

namespace M50::I2c
{
    class IDs3231DeviceModel;
}

namespace M40::I2c
{
    class DateTimeModel : public DomainModel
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

        DateTimeModel(
            M50::I2c::IDs3231DeviceModel& ds3231DeviceModel,
            M50::IDeviceModel& deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        DateTimeModel(
            const DateTimeModel&) = delete;

        DateTimeModel& operator=(
            const DateTimeModel&) = delete;

        DateTimeModel(
            DateTimeModel&&) = delete;

        DateTimeModel& operator=(
            DateTimeModel&&) = delete;

        ~DateTimeModel() override = default;

        [[nodiscard]] M50::I2c::IDs3231DeviceModel& GetDs3231DeviceModel();

        [[nodiscard]] DateTime GetDateTime() const;

        void SetDateTime(
            const DateTime& dateTime);

        [[nodiscard]] float GetTemperature() const;

    private:
        M50::I2c::IDs3231DeviceModel& _ds3231DeviceModel;
    };
}

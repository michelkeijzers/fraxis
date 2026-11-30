#pragma once

#include <cstdint>

namespace M50::I2c
{
    class IDs3231DeviceModel
    {
    public:
        virtual ~IDs3231DeviceModel() = default;

        [[nodiscard]] virtual uint8_t GetI2cAddress() const = 0;

        virtual void SetI2cAddress(
            uint8_t i2cAddress) = 0;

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

        [[nodiscard]] virtual DateTime GetDateTime() const = 0;

        virtual void SetDateTime(
            const DateTime& dateTime) = 0;

        [[nodiscard]] virtual float GetTemperature() const = 0;
    };
}
#pragma once

#include "../../../M30_Messages/Types.hpp"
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

        [[nodiscard]] virtual Types::DateTimeStamp GetDateTime() = 0;

        virtual void SetDateTime(
            const Types::DateTimeStamp dateTimeStamp) = 0;

        [[nodiscard]] virtual float GetTemperature() = 0;
    };
}
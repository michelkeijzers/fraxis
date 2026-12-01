#pragma once

#include "../../../M30_Messages/Types.hpp"
#include <cstdint>

namespace M50::I2c
{
    class IDs3231DeviceModel;
}

namespace M40::I2c
{
    class IDateTime
    {
    public:
        virtual ~IDateTime() = default;

        [[nodiscard]] virtual M50::I2c::IDs3231DeviceModel& GetDs3231DeviceModel() = 0;

        [[nodiscard]] virtual Types::DateTimeStamp GetDateTime() const = 0;

        virtual void SetDateTime(
            const Types::DateTimeStamp dateTime) = 0;

        [[nodiscard]] virtual float GetTemperature() const = 0;
    };
}

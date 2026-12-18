// @file IDateTimeDomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../../M30_Messages/Types.hpp"

namespace M50::I2c
{
    class IDs3231DeviceModel;
}

namespace M40::I2c
{
    class IDateTimeDomainModel
    {
    public:
        virtual ~IDateTimeDomainModel() = default;

        [[nodiscard]] virtual M50::I2c::IDs3231DeviceModel& GetDs3231DeviceModel() = 0;

        [[nodiscard]] virtual M30::Types::DateTimeStamp GetDateTime() const = 0;

        virtual void SetDateTime(
            const M30::Types::DateTimeStamp dateTime) = 0;

        [[nodiscard]] virtual float GetTemperature() const = 0;
    };
}

// @file IDs3231DeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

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

        [[nodiscard]] virtual M30::Types::DateTimeStamp GetDateTime() = 0;

        virtual void SetDateTime(
            const M30::Types::DateTimeStamp dateTimeStamp) = 0;

        [[nodiscard]] virtual float GetTemperature() = 0;
    };
}
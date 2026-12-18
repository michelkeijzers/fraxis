// @file IMax53987aDeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M50::I2s
{
    class IMax53987aDeviceModel
    {
    public:
        virtual ~IMax53987aDeviceModel() = default;

        [[nodiscard]] virtual uint8_t GetI2sPort() const = 0;

        virtual void SetI2sPort(
            uint8_t port) = 0;
    };
}

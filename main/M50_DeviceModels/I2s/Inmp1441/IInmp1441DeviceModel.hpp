// @file IInmp1441DeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M50::I2s
{
    class IInmp1441DeviceModel
    {
    public:
        virtual ~IInmp1441DeviceModel() = default;

        [[nodiscard]] virtual uint8_t GetI2sPort() const = 0;

        virtual void SetI2sPort(
            uint8_t port) = 0;

        [[nodiscard]] virtual bool IsRecording() const = 0;

        virtual void SetRecording(
            bool recording) = 0;
    };
}

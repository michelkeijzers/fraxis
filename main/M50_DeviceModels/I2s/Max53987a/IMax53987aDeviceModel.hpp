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

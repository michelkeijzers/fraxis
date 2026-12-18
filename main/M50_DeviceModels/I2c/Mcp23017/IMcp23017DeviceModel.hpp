// @file IMcp23017DeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <list>
#include <cstdint>

namespace M50::I2c
{
    class IMcp23017DeviceModel
    {
    public:
        virtual ~IMcp23017DeviceModel() = default;

        [[nodiscard]] uint8_t virtual GetI2cAddress() const = 0;

        [[nodiscard]] virtual uint16_t GetInputPinsMask() const = 0;

        [[nodiscard]] virtual uint16_t GetGpioStates() const = 0;

        virtual void SetGpioStates(
            uint16_t gpioStates) = 0;

        [[nodiscard]] virtual bool GetInputBit(
            uint8_t bit) const = 0;

        virtual void SetOutputBit(
            uint8_t bit,
            bool state) = 0;
    };
}

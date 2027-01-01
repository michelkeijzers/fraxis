// @file ISimulatorMcp23017Injector.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M70
{
    /// @brief Injects simulated MCP23017 input states into the I2C service.
    class ISimulatorMcp23017Injector
    {
    public:
        virtual ~ISimulatorMcp23017Injector() = default;

        virtual void InjectMcp23017GpioStates(
            uint16_t gpioStates) = 0;
    };
}

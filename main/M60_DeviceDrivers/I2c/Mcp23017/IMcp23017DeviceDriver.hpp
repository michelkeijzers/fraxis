// @file IMcp23017DeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M80::GpioService
{
    class IGpioService;
}

using InterruptFunctionPointer = void (*)(void*);

namespace M60::I2c
{
    class II2cDeviceDriver;

    class IMcp23017DeviceDriver
    {
    public:
        virtual ~IMcp23017DeviceDriver() = default;

        virtual I2c::II2cDeviceDriver& GetI2cDeviceDriver() = 0;
        
        [[nodiscard]] virtual bool HasInterruptTriggered() const = 0;
        
        virtual uint16_t ReadLastInterrupGpioStates() = 0;

        virtual uint16_t ReadGpioStates() = 0;

        virtual void WriteToDriver() = 0;
    };
}

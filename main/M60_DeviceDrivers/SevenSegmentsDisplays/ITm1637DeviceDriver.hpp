// @file ITm1637DeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../DeviceDriver.hpp"
#include <cstdint>

namespace M80::GpioService
{
    class IGpioService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M60::SevenSegmentsDisplays
{
    class ITm1637DeviceDriver
    {
    public:
        virtual ~ITm1637DeviceDriver() = default;
        
        virtual void SendToDisplay() = 0;
    };
}

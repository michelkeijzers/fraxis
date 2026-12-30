// @file IWs28xxDeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

namespace M60::Ws28xx
{
    class IWs28xxDeviceDriver
    {
    public:
        virtual ~IWs28xxDeviceDriver() = default;

        virtual bool WriteToLedStrip() = 0;

        virtual void WaitForLedStrip() = 0;
    };
}

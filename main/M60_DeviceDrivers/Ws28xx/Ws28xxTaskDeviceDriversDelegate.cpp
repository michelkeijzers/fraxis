// @file Ws28xxTaskDeviceDriversDelegate.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Ws28xxTaskDeviceDriversDelegate.hpp"
#include "Ws28xxDeviceDriver.hpp"
#include <utility>

namespace M60::Ws28xx
{
    Ws28xxTaskDeviceDriversDelegate::Ws28xxTaskDeviceDriversDelegate(
        std::vector<M60::Ws28xx::IWs28xxDeviceDriver*> ws28xxDeviceDrivers,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :
        TaskDeviceDriversDelegate(assert, log),
        _ws28xxDeviceDrivers(std::move(ws28xxDeviceDrivers)),
        _startedDrivers(_ws28xxDeviceDrivers.size())
    {
        // No actions required
    }


    void Ws28xxTaskDeviceDriversDelegate::Initialize() // NOSONAR: no const because of virtual 
    {
        // No actions necessary.
    }

    /// @brief: Runs the delegate.
    /// @details: In normal tasks there is a fixed frequency. However, for led strips the message 
    ///FrameReady will be used to decide to update to the led strips.
    void Ws28xxTaskDeviceDriversDelegate::Run()
    {
        size_t startedCount = 0;
        for (M60::Ws28xx::IWs28xxDeviceDriver* ws28xxDeviceDriver :
            _ws28xxDeviceDrivers)
        {
            if (ws28xxDeviceDriver != nullptr &&
                ws28xxDeviceDriver->WriteToLedStrip())
            {
                _startedDrivers[startedCount++] = ws28xxDeviceDriver;
            }
        }

        for (size_t index = 0; index < startedCount; ++index)
        {
            _startedDrivers[index]->WaitForLedStrip();
        }
    }
}

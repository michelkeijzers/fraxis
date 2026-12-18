// @file PassiveBuzzerTaskDeviceDriversDelegate.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerTaskDeviceDriversDelegate.hpp"

namespace M60::PassiveBuzzer
{
    PassiveBuzzerTaskDeviceDriversDelegate::PassiveBuzzerTaskDeviceDriversDelegate(
        M90::Assert::IAssert& assert, 
        M90::Log::ILog& log)
    :
        TaskDeviceDriversDelegate(assert, log)
    {
    }

    void PassiveBuzzerTaskDeviceDriversDelegate::Initialize()
    {
        // TODO
    }

    void PassiveBuzzerTaskDeviceDriversDelegate::Run()
    {
        // TODO
    }
}

// @file Ws28xxTaskDeviceDriversDelegate.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../TaskDeviceDriversDelegate.hpp"
#include <vector>

namespace M60::Ws28xx
{
    class IWs28xxDeviceDriver;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::ILog
{
    class ILog;
}

namespace M60::Ws28xx
{
    class Ws28xxTaskDeviceDriversDelegate : public TaskDeviceDriversDelegate
    {
    public:
        explicit Ws28xxTaskDeviceDriversDelegate(
            std::vector<M60::Ws28xx::IWs28xxDeviceDriver*> ws28xxDeviceDrivers,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        Ws28xxTaskDeviceDriversDelegate(
            const Ws28xxTaskDeviceDriversDelegate&) = default;

        Ws28xxTaskDeviceDriversDelegate& operator=(
            const Ws28xxTaskDeviceDriversDelegate&) = default;

        Ws28xxTaskDeviceDriversDelegate(
            Ws28xxTaskDeviceDriversDelegate&&) = default;

        Ws28xxTaskDeviceDriversDelegate& operator=(
            Ws28xxTaskDeviceDriversDelegate&&) = default;

        ~Ws28xxTaskDeviceDriversDelegate() = default;

        void Initialize();

        void Run();

    private:
        std::vector<M60::Ws28xx::IWs28xxDeviceDriver*> _ws28xxDeviceDrivers;

        std::vector<M60::Ws28xx::IWs28xxDeviceDriver*> _startedDrivers;
    };
}

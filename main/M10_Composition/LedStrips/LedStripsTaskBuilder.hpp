// @file LedStripsTaskBuilder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

namespace M10::LedStrips
{
    class LedStripsContext;
}
namespace M00
{
class WatchDog;
class DiagnosticsManager;
}
namespace M30::LedStrips
{
    class LedStripsQueue;
}

namespace M40::LedStrips
{
    class LedStripsQueueReader;
}

namespace M80::RmtService
{
    class IRmtService;
}

namespace M81::RtosService
{
    class IRtosService;
}

namespace M90::Algorithm
{
    class IAlgorithm;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M10::LedStrips
{
using M00::WatchDog;
using M00::DiagnosticsManager;

    class LedStripsTaskBuilder
    {
    public:
        LedStripsTaskBuilder() = default;

        void Build(
            M81::RtosService::IRtosService& rtosService,
            M80::RmtService::IRmtService& rmtService,
            LedStripsContext& context, 
            WatchDog& watchDog,
            M90::Algorithm::IAlgorithm& algorithm,
            M90::Assert::IAssert& assert, 
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

    private:
        void CreateTask(
            LedStripsContext& context, WatchDog& watchDog,
            M81::RtosService::IRtosService& rtosService,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);
    };
} // namespace M10::LedStrips

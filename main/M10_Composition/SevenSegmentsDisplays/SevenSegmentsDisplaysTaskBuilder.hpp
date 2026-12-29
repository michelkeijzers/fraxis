// @file SevenSegmentsDisplaysTaskBuilder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"

namespace M10::SevenSegmentsDisplays
{
    class SevenSegmentsDisplaysContext;
}
namespace M00
{
class WatchDog;
class DiagnosticsManager;
}
namespace M30::SevenSegmentsDisplays
{
    class SevenSegmentsDisplaysQueue;
}

namespace M40::SevenSegmentsDisplays
{
    class SevenSegmentsDisplaysQueueReader;
}

namespace M80::GpioService
{
    class IGpioService;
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

namespace M10::SevenSegmentsDisplays
{
using M00::WatchDog;
using M00::DiagnosticsManager;

    class SevenSegmentsDisplaysTaskBuilder
    {
    public:
        SevenSegmentsDisplaysTaskBuilder() = default;

        void Build(
            M81::RtosService::IRtosService& rtosService,
            SevenSegmentsDisplaysContext& context, 
            WatchDog& watchDog,
            M80::GpioService::IGpioService& gpioService,
            M90::Assert::IAssert& assert, 
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M90::Time::ITimeUtilities& timeUtilities);

    private:
        void CreateTask(
            SevenSegmentsDisplaysContext& context, WatchDog& watchDog,
            M81::RtosService::IRtosService& rtosService,
            M90::Assert::IAssert& assert, 
            M90::Log::ILog& log);

        uint8_t GetDataPin(
            M90::Assert::IAssert& assert,
            M30::Types::ETm1637Id) const;

        uint8_t GetClockPin(
            M90::Assert::IAssert& assert,
            M30::Types::ETm1637Id) const;
    };
} // namespace M10::SevenSegmentsDisplays

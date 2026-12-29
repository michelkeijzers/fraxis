// @file SpiTaskBuilder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

namespace M10::Spi
{
    class SpiContext;
}
namespace M00
{
class WatchDog;
}
namespace M30::Spi
{
    class SpiInputQueue;
}
namespace M30::Spi
{
    class SpiOutputQueue;
}

namespace M80::SpiService
{
    class ISpiService;
}

namespace M81::RtosService
{
    class IRtosService;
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

namespace M10::Spi
{
using M00::WatchDog;

    class SpiTaskBuilder
    {
    public:
        SpiTaskBuilder() = default;

        void Build(
            M81::RtosService::IRtosService& rtosService,
            SpiContext& context, WatchDog& watchDog,
            M80::SpiService::ISpiService& spiService,
            M90::Assert::IAssert& assert, 
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

    private:
        void CreateTask(
            SpiContext& context, WatchDog& watchDog,
            M81::RtosService::IRtosService& rtosService,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);
    };
} // namespace M10::Spi

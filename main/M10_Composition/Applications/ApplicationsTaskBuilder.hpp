// @file ApplicationsTaskBuilder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

namespace M10::Applications
{
    class ApplicationsContext;
}
namespace M00
{
    class WatchDog;
}

namespace M27
{
    class MenuApplication;
}

namespace M27::States
{
    class States;
}

namespace M27::Renderer
{
    class Renderer;
    class StatesRenderer;
}

namespace M30::I2c
{
    class I2cInputQueue;
}

namespace M30::I2c
{
    class I2cOutputQueue;
}

namespace M30::LedStrips
{
    class LedStripsQueue;
}

namespace M30::PassiveBuzzer
{
    class PassiveBuzzerQueue;
}

namespace M30::SevenSegmentsDisplays
{
    class SevenSegmentsDisplaysQueue;
}

namespace M30::Spi
{
    class SpiInputQueue;
}

namespace M30::Spi
{
    class SpiOutputQueue;
}

namespace M80::NvsService
{
    class INvsService;
}

namespace M81::RtosService
{
    class IRtosService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Container
{
    class IContainerUtilities;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::Math
{
    class IMathUtilities;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M10::Applications
{
using M00::WatchDog;

    class ApplicationsTaskBuilder
    {
    public:
        ApplicationsTaskBuilder() = default;

        void Build(
            ApplicationsContext& applicationsContext,
            M30::I2c::I2cInputQueue& i2cInputQueue,
            M30::I2c::I2cOutputQueue& i2cOutputQueue,
            M30::LedStrips::LedStripsQueue& ledStripsQueue,
            M30::PassiveBuzzer::PassiveBuzzerQueue& passiveBuzzerQueue,
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue&
                sevenSegmentsDisplaysQueue,
            M30::Spi::SpiInputQueue& spiInputQueue,
            M30::Spi::SpiOutputQueue& spiOutputQueue,
            M00::WatchDog& watchDog,
            M81::RtosService::IRtosService& rtosService,
            M80::NvsService::INvsService& nvsService,
            M80::RandomService::IRandomService& randomService,
            M90::Assert::IAssert& assert,
            M90::Container::IContainerUtilities& containerUtilities,
            M90::Log::ILog& log,
            M90::Math::IMathUtilities& mathUtilities,
            M90::String::IStringUtilities& stringUtilities,
            M90::Time::ITimeUtilities& timeUtilities);
    };
} // namespace M10::Applications

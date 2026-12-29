// @file I2cTaskBuilder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

namespace M10::I2c
{
    class I2cContext;
}

namespace M00
{
class WatchDog;
}

namespace M30::I2c
{
    class I2cInputQueue;
}
namespace M30::I2c
{
    class I2cOutputQueue;
}

namespace M80::GpioService
{
    class IGpioService;
}

namespace M80::I2cService
{
    class II2cService;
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

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M10::I2c
{
using M00::WatchDog;

    class I2cTaskBuilder
    {
    public:
        I2cTaskBuilder() = default;

        void Build(
            I2cContext& context, WatchDog& watchDog,
            M80::GpioService::IGpioService& gpioService,
            M80::I2cService::II2cService& i2cService,
            M81::RtosService::IRtosService& rtosService,
            M90::Assert::IAssert& assert,
            M90::Container::IContainerUtilities& containerUtilities,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M90::Time::ITimeUtilities& timeUtilities);

    private:
        void CreateTask(
            I2cContext& context, WatchDog& watchDog,
            M81::RtosService::IRtosService& rtosService,
            M90::Assert::IAssert& assert, M90::Log::ILog& log);
    };
} // namespace M10::I2c

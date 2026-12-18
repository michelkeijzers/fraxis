// @file SevenSegmentsDisplaysTaskDeviceDriversDelegate.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Tm1637DeviceDriverArray.hpp"
#include "../TaskDeviceDriversDelegate.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.hpp"
#include <cstdint>
#include <chrono>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M60::SevenSegmentsDisplays
{
    class ITm1637DeviceDriver;
    class SevenSegmentsDisplaysInputQueueWriter;

    class SevenSegmentsDisplaysTaskDeviceDriversDelegate : public TaskDeviceDriversDelegate
    {
    public:
        static constexpr uint32_t MCP23017_WRITE_GPIOS_FREQUENCY = 100; // Hz

        static constexpr uint32_t LCD2004_WRITE_DISPLAY_FREQUENCY = 5; // Hz

        /// @brief The TM1637 displays are updated in alternating loops, meaning the actual maximum 
        /// frequency is 180 / 3 = 60 Hz
        static constexpr uint32_t TM1637_WRITE_DISPLAY_FREQUENCY = 180; // Hz

        SevenSegmentsDisplaysTaskDeviceDriversDelegate(
            M60::SevenSegmentsDisplays::Tm1637DeviceDriverArray& tm1637DeviceDriverArray,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::Time::ITimeUtilities& timeUtilities);

        SevenSegmentsDisplaysTaskDeviceDriversDelegate(
            const SevenSegmentsDisplaysTaskDeviceDriversDelegate&) = default;
        
        SevenSegmentsDisplaysTaskDeviceDriversDelegate& operator=(
            const SevenSegmentsDisplaysTaskDeviceDriversDelegate&) = default;
        
        SevenSegmentsDisplaysTaskDeviceDriversDelegate(
            SevenSegmentsDisplaysTaskDeviceDriversDelegate&&) = default;
        
        SevenSegmentsDisplaysTaskDeviceDriversDelegate& operator=(
            SevenSegmentsDisplaysTaskDeviceDriversDelegate&&) = default;

        ~SevenSegmentsDisplaysTaskDeviceDriversDelegate() = default;

        void Initialize();

        void Run();

    private:
        M60::SevenSegmentsDisplays::Tm1637DeviceDriverArray& _tm1637DeviceDrivers;

        Tm1637DeviceDriver& GetTm1637DeviceDriverId(
            M30::Types::ETm1637Id tm1637id);

        M90::Assert::IAssert& _assert;

        M90::Time::ITimeUtilities& _timeUtilities;

        std::chrono::microseconds _lastTm1637WriteUs;

        M30::Types::ETm1637Id _nextTm1637IdToUpdate;
    };
}

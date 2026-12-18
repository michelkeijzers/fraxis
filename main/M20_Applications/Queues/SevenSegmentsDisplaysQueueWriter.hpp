// @file SevenSegmentsDisplaysQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModelArray.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.hpp"
#include <array>
#include <cstdint>
#include <string>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M30::SevenSegmentsDisplays
{
    class SevenSegmentsDisplaysQueue;
}

namespace M20
{
    class ApplicationsManager;
}

namespace M20::Queues
{
    class SevenSegmentsDisplaysQueueWriter : public M30::QueueProcessor
    {
    public:
        SevenSegmentsDisplaysQueueWriter(
            M90::Assert::IAssert& assert, M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue
               & i2cOutputQueue,
            M20::ApplicationsManager& applicationsManager);

        SevenSegmentsDisplaysQueueWriter(
            const SevenSegmentsDisplaysQueueWriter& ) = delete;

        SevenSegmentsDisplaysQueueWriter& 
        operator=(const SevenSegmentsDisplaysQueueWriter& ) = delete;

        SevenSegmentsDisplaysQueueWriter(SevenSegmentsDisplaysQueueWriter &&) =
            delete;

        SevenSegmentsDisplaysQueueWriter& 
        operator=(SevenSegmentsDisplaysQueueWriter &&) = delete;

        ~SevenSegmentsDisplaysQueueWriter() override = default;

        void SendTm1637Enable(M30::Types::ETm1637Id tm1637Id, bool enable);

        void SendTm1637Brightness(M30::Types::ETm1637Id tm1637Id,
                                  uint8_t brightness);

        void SendTm1637Value(M30::Types::ETm1637Id tm1637Id, uint32_t value);

        void SendTm1637Time(M30::Types::ETm1637Id tm1637Id, uint8_t first,
                            uint8_t second);

    private:
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& 
        GetSevenSegmentsDisplaysQueue();

        M20::ApplicationsManager& _applicationsManager;
    };
} // namespace M20::Queues

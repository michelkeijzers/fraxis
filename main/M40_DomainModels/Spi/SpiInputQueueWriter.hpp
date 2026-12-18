// @file SpiInputQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include <cstdint>
#include <string>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M40::SpiService
{
    class spiInputQueue;
    class MicroSdCardDomainModel;

    class SpiInputQueueWriter : public M30::QueueProcessor
    {
    public:
        SpiInputQueueWriter(
            M30::Spi::SpiInputQueue& spiInputQueue,
            MicroSdCardDomainModel& microSdCard,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        SpiInputQueueWriter(
            const SpiInputQueueWriter&) = delete;

        SpiInputQueueWriter& operator=(
            const SpiInputQueueWriter&) = delete;

        SpiInputQueueWriter(
            SpiInputQueueWriter&&) = delete;

        SpiInputQueueWriter& operator=(
            SpiInputQueueWriter&&) = delete;

        ~SpiInputQueueWriter() override = default;

        // NOSONAR TODO void SendLoadedDataMessage();

        void SendWrite();

    private:
        M30::Spi::SpiInputQueue& GetSpiInputQueue();

        MicroSdCardDomainModel& _microSdCard;

        M90::Log::ILog& _log;
    };
}

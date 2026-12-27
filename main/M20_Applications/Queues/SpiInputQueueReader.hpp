// @file SpiInputQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"

namespace M30::Spi
{
    class SpiInputQueue;
}

namespace M90::Log
{
    class ILog;
}

namespace M20::Queues
{
    class SpiInputQueueReader : public M30::QueueProcessor
    {
    public:
        SpiInputQueueReader(
            M90::Assert::IAssert& assert, 
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M30::Spi::SpiInputQueue& spiInputQueue);

        SpiInputQueueReader(
            const SpiInputQueueReader& ) = delete;

        SpiInputQueueReader& operator=(
            const SpiInputQueueReader& ) = delete;

        SpiInputQueueReader(
            SpiInputQueueReader &&) = delete;

        SpiInputQueueReader& operator=(
            SpiInputQueueReader &&) = delete;

        ~SpiInputQueueReader() override = default;

        bool HandleMessage();

    private:
        M30::Spi::SpiInputQueue& GetSpiInputQueue();
    };
} // namespace M20::Queues

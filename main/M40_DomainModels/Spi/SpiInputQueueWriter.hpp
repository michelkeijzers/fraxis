// @file SpiInputQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include <cstdint>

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
    /// @brief Sends micro SD card responses back to the applications task.
    class SpiInputQueueWriter : public M30::QueueProcessor
    {
    public:
        SpiInputQueueWriter(
            M30::Spi::SpiInputQueue& spiInputQueue,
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

        /// @brief Sends an already filled response message.
        bool SendResponse(
            const M30::Spi::SpiInputQueue::Message& message);

        bool SendFileStatus(
            M30::Spi::EFileStatus status,
            uint8_t requestId);

        bool SendFileDataChunk(
            const uint8_t* data,
            uint16_t bytesUsed,
            bool lastChunk,
            uint8_t requestId);

    private:
        M30::Spi::SpiInputQueue& GetSpiInputQueue();
    };
}

// @file SpiOutputQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace M30::Spi
{
    class SpiOutputQueue;
}

namespace M20::Queues
{
    /// @brief Sends micro SD card commands to the SPI task.
    class SpiOutputQueueWriter : public M30::QueueProcessor
    {
    public:
        SpiOutputQueueWriter(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M30::Spi::SpiOutputQueue& spiOutputQueue);

        SpiOutputQueueWriter(
            const SpiOutputQueueWriter& ) = delete;

        SpiOutputQueueWriter& operator=(
            const SpiOutputQueueWriter& ) = delete;

        SpiOutputQueueWriter(
            SpiOutputQueueWriter &&) = delete;

        SpiOutputQueueWriter& operator=(
            SpiOutputQueueWriter &&) = delete;

        ~SpiOutputQueueWriter() override = default;

        /// @brief Sends a Read command.
        /// @return Request id used in the response.
        uint8_t SendRead(
            std::string_view filePath,
            uint32_t offset,
            uint32_t length);

        /// @brief Sends one chunk of a file write at a byte offset.
        /// The data length must be at most SPI_BUFFER_SIZE.
        /// @return Request id used in the status response.
        uint8_t SendWriteChunk(
            std::string_view filePath,
            uint32_t offset,
            const uint8_t* data,
            size_t length,
            bool lastChunk);

        /// @brief Sends an Exists command.
        /// @return Request id used in the response.
        uint8_t SendExists(
            std::string_view filePath);

        /// @brief Sends a Delete command.
        /// @return Request id used in the response.
        uint8_t SendDelete(
            std::string_view filePath);

    private:
        M30::Spi::SpiOutputQueue& GetSpiOutputQueue();

        uint8_t NextRequestId();

        uint8_t _nextRequestId;
    };
}

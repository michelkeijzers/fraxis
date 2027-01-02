// @file SpiInputQueue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Types.hpp"
#include "../Queue.hpp"
#include "SpiFileStatus.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include <array>
#include <cstdint>

namespace M81::RtosQueue
{
    class IRtosQueue;
}

namespace M30::Spi
{
    /// @brief Response from the SPI task to the applications task.
    class SpiInputQueue : public Queue
    {
    public:
        constexpr static uint16_t SPI_BUFFER_SIZE = 512;

        SpiInputQueue(
            M81::RtosQueue::IRtosQueue& rtosQueue);

        SpiInputQueue(
            const SpiInputQueue&) = delete;

        SpiInputQueue& operator=(
            const SpiInputQueue&) = delete;

        SpiInputQueue(
            SpiInputQueue&&) = delete;

        SpiInputQueue& operator=(
            SpiInputQueue&&) = delete;

        ~SpiInputQueue() override = default;

        struct Message
        {
            enum class EType : uint8_t
            {
                FileStatus,
                FileDataChunk
            };

            EType type;

            /// @brief Request id of the command this message answers.
            uint8_t requestId;

            /// @brief Status of the file operation (FileStatus).
            EFileStatus status;

            /// @brief True when this chunk is the last one (FileDataChunk).
            bool lastChunk;

            /// @brief Number of valid bytes in data (FileDataChunk).
            uint16_t bytesUsed;

            /// @brief Data chunk (FileDataChunk).
            std::array<uint8_t, SPI_BUFFER_SIZE> data;
        };

        constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 4;

        constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);
    };
}

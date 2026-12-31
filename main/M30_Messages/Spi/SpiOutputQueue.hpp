// @file SpiOutputQueue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once
#include "../Queue.hpp"
#include "SpiFileStatus.hpp"
#include <cstdint>
#include <array>

namespace M81::RtosQueue
{
    class IRtosQueue;
}

namespace M30::Spi
{
class SpiOutputQueue : public Queue
{
public:
    static constexpr uint16_t SPI_BUFFER_SIZE = 512;

    SpiOutputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue);

    SpiOutputQueue(
        const SpiOutputQueue&) = delete;

    SpiOutputQueue& operator=(
        const SpiOutputQueue&) = delete;

    SpiOutputQueue(
        SpiOutputQueue&&) = delete;

    SpiOutputQueue& operator=(
        SpiOutputQueue&&) = delete;

    ~SpiOutputQueue() override = default;

    /// @brief Request from the applications task to the SPI task.
    struct Message
    {
        enum class EType : uint8_t
        {
            Read,
            Write,
            Exists,
            Delete
        };

        EType type;

        /// @brief Identifies the request; copied into the response.
        uint8_t requestId;

        /// @brief Byte offset in the file (Read/Write).
        uint32_t offset;

        /// @brief Number of bytes to read (Read).
        uint32_t length;

        /// @brief Number of valid bytes in data (Write).
        uint16_t dataLength;

        /// @brief True when this is the last chunk (Write).
        bool lastChunk;

        /// @brief Zero terminated file path.
        std::array<char, MAX_FILE_PATH_LENGTH + 1> fileName;

        /// @brief Data chunk (Write).
        std::array<uint8_t, SPI_BUFFER_SIZE> data;
    };

    constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 4;
    constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);
};
}

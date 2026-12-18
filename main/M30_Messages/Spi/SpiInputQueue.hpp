// @file SpiInputQueue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Types.hpp"
#include "../Queue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include <array>

namespace M81::RtosQueue
{
    class IRtosQueue;
}

namespace M30::Spi
{
    class SpiInputQueue : public Queue
    {
    public:
        constexpr static uint16_t SPI_BUFFER_SIZE = 512; // TODO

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
                MicroSdCardRead,
                // NOSONAR TODO Microsd
            };

            EType type = EType::MicroSdCardRead;

            union 
            {
                struct
                {
                    std::array<uint8_t, SPI_BUFFER_SIZE> data = {};
                    uint16_t length = 0;
                } microSdCardRead;
            };
        };

        constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 25;

        constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);
    };
}

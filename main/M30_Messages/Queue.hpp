// @file Queue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <atomic>
#include <cstdint>
#include <memory>

namespace M81::RtosQueue
{
    class RtosQueue;
    class IRtosQueue;
}

namespace M30
{
    class Queue
    {
    public:
        Queue(
            M81::RtosQueue::IRtosQueue& rtosQueue);

        Queue(
            const Queue&) = delete;
    
        Queue& operator=(
            const Queue&) = delete;
    
        Queue(
            Queue&&) = delete;
    
        Queue& operator=(
            Queue&&) = delete;

        virtual ~Queue() = default;

        M81::RtosQueue::IRtosQueue& GetRtosQueue();

        void CountDroppedMessage();

        [[nodiscard]] uint32_t GetDroppedMessageCount() const;

    private:
        M81::RtosQueue::IRtosQueue& _rtosQueue;

        std::atomic<uint32_t> _droppedMessageCount;
    };
}

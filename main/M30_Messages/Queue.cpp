// @file Queue.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Queue.hpp"

namespace M30
{
    Queue::Queue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :   
        _rtosQueue(rtosQueue),
        _droppedMessageCount(0)
    {
        // No functionality required
    }

    M81::RtosQueue::IRtosQueue& Queue::GetRtosQueue() 
    {
        return _rtosQueue; 
    }

    void Queue::CountDroppedMessage()
    {
        _droppedMessageCount.fetch_add(1, std::memory_order_relaxed);
    }

    uint32_t Queue::GetDroppedMessageCount() const
    {
        return _droppedMessageCount.load(std::memory_order_relaxed);
    }
}

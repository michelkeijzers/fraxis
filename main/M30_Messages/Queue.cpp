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
        _rtosQueue(rtosQueue)
    {
        // No functionality required
    }

    M81::RtosQueue::IRtosQueue& Queue::GetRtosQueue() 
    {
        return _rtosQueue; 
    }
}

// @file PassiveBuzzerQueue.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

// No functionality required

#include "PassiveBuzzerQueue.hpp"

namespace M30::PassiveBuzzer
{
    PassiveBuzzerQueue::PassiveBuzzerQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}

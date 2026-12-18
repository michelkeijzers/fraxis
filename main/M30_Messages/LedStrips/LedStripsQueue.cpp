// @file LedStripsQueue.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "LedStripsQueue.hpp"
#include "../Queue.hpp"

namespace M30::LedStrips
{
    LedStripsQueue::LedStripsQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    : 
        Queue(rtosQueue)
    {
        // No functionality required.
    }
}

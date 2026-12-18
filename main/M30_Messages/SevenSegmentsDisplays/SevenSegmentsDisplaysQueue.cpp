// @file SevenSegmentsDisplaysQueue.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

// No functionality required
#include "SevenSegmentsDisplaysQueue.hpp"


namespace M30::SevenSegmentsDisplays
{
    SevenSegmentsDisplaysQueue::SevenSegmentsDisplaysQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}

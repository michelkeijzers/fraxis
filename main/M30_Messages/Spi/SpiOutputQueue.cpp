// @file SpiOutputQueue.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiOutputQueue.hpp"
#include "../Queue.hpp"

namespace M30::Spi
{
    SpiOutputQueue::SpiOutputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}

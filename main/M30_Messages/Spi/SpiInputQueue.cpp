// @file SpiInputQueue.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiInputQueue.hpp"
#include "../Queue.hpp"

namespace M30::Spi
{
    SpiInputQueue::SpiInputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}

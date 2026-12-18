// @file I2cInputQueue.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cInputQueue.hpp"
#include "../Queue.hpp"

namespace M30::I2c
{
    I2cInputQueue::I2cInputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}

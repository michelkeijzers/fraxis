// @file I2cOutputQueue.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cOutputQueue.hpp"
#include "../Queue.hpp"

namespace M30::I2c
{
    I2cOutputQueue::I2cOutputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}

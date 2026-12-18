// @file DiagnosticsQueue.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsQueue.hpp"
#include "../Queue.hpp"

namespace M30::Diagnostics
{
    DiagnosticsQueue::DiagnosticsQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}

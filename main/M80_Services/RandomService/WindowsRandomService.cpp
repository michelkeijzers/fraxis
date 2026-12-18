// @file WindowsRandomService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "WindowsRandomService.hpp"
#include <random>
#include <stdint.h>

namespace M80::RandomService
{
    WindowsRandomService::WindowsRandomService(
        M90::Assert::IAssert& assert)
    :
        RandomService(assert)
    {
        // No functionality required.
    }

    uint32_t WindowsRandomService::GetRandom()
    {
        return _gen();
    }
}

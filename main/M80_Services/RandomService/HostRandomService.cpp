// @file HostRandomService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "HostRandomService.hpp"
#include <random>
#include <stdint.h>

namespace M80::RandomService
{
    HostRandomService::HostRandomService(
        M90::Assert::IAssert& assert)
    :
        RandomService(assert)
    {
        // No functionality required.
    }

    uint32_t HostRandomService::GetRandom()
    {
        return _gen();
    }
}

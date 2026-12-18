// @file RandomService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "RandomService.hpp"

namespace M80::RandomService
{
    RandomService::RandomService(
        M90::Assert::IAssert& assert)
    :
        Service(assert)
    {
        // No actions required.
    }

    uint8_t RandomService::GetNext8()
    {
        return GetRandom()&  0xFF;
    }

    uint16_t RandomService::GetNext16()
    {
        return GetRandom()&  0xFFFF;
    }

    uint32_t RandomService::GetNext()
    {
        return GetRandom();
    }

    uint32_t RandomService::GetNext(
        uint32_t max)
    {
        return (max == 0) ? 0 : (GetRandom() % max);
    }

    uint32_t RandomService::GetNextBetween(
        uint32_t min, uint32_t max)
    {
        if (min >= max)
        {
            return min;
        }

        uint32_t range = max - min + 1;
        return min + (GetRandom() % range);
    }
}

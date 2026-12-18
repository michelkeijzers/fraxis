// @file EspRandomService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspRandomService.hpp"
#include <stdint.h>
#include "esp_random.h"

namespace M80::RandomService
{
    EspRandomService::EspRandomService(
        M90::Assert::IAssert& assert)
    :
        RandomService(assert)
    {
        // No functionality required.
    }

    EspRandomService::~EspRandomService() = default;

    uint32_t EspRandomService::GetRandom()
    {
        return esp_random();
    }
}

#endif // ESP_PLATFORM

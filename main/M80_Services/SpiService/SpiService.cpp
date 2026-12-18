// @file SpiService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiService.hpp"

namespace M80::SpiService
{
    SpiService::SpiService(
        M90::Assert::IAssert& assert)
        :
        M80::Service(assert)
    {
        // No functionality required.
    }
}

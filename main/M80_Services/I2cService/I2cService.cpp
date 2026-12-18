// @file I2cService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cService.hpp"

namespace M80::I2cService
{
    I2cService::I2cService(
        M90::Assert::IAssert& assert)
    :
        Service(assert)
    {
        // No functionality required.
    }
}

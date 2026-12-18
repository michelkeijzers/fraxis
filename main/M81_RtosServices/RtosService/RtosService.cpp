// @file RtosService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "RtosService.hpp"

namespace M81::RtosService
{
    RtosService::RtosService(
        M90::Assert::IAssert& assert)
    :
        M80::Service(assert)
    {
        // No functionality required.
    }
}

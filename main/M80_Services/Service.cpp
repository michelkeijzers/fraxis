// @file Service.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Service.hpp"

namespace M80
{
    Service::Service(
        M90::Assert::IAssert& assert)
        :
        _assert(assert)
    {
        // No actions required.
    }

    Service::~Service()
    {
        // No actions required.
    }

    M90::Assert::IAssert& Service::GetAssert() const
    {
        return _assert;
    }
}

// @file IMax53987aDeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

// Do not remove cstddef, needed for size_t in ESP build.
#include <cstddef>
#include <cstdint>

namespace M60::I2s
{
    class IMax53987aDeviceDriver
    {
    public:
        virtual ~IMax53987aDeviceDriver() = default;

        size_t WriteSamples(
            const int16_t* buffer,
            size_t length);
    };
}
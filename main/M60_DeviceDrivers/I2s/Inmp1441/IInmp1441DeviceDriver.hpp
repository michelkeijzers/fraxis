// @file IInmp1441DeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>
// Do not remove cstddef, needed for size_t in ESP build.
#include <cstddef>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M60::I2s
{
    class IInmp1441DeviceDriver
    {
    public:
        virtual ~IInmp1441DeviceDriver() = default;

        virtual void StartRecording() = 0;
        
        virtual void StopRecording() = 0;

        virtual size_t ReadSamples(
            int16_t* buffer,
            size_t length) = 0;
    };
}
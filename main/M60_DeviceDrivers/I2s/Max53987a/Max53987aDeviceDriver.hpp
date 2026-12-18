// @file Max53987aDeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IMax53987aDeviceDriver.hpp"
#include "../I2sDeviceDriver.hpp"
#include <cstdint>


namespace M50::I2s
{
    class IMax53987aDeviceModel;
}

namespace M60::I2s
{
    class Max53987aDeviceDriver : public I2sDeviceDriver, public IMax53987aDeviceDriver
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        Max53987aDeviceDriver(
            M50::I2s::IMax53987aDeviceModel& _max53987aDeviceModel,
            M90::Assert::IAssert& assert);
        
        Max53987aDeviceDriver(
            const Max53987aDeviceDriver&) = delete;
        
        Max53987aDeviceDriver& operator=(
            const Max53987aDeviceDriver&) = delete;
        
        Max53987aDeviceDriver(
            Max53987aDeviceDriver&&) = delete;
        
        Max53987aDeviceDriver& operator=(
            Max53987aDeviceDriver&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~Max53987aDeviceDriver() override;

        size_t WriteSamples(
            const int16_t* buffer,
            size_t length);

    private:
        M50::I2s::IMax53987aDeviceModel& _max53987aDeviceModel;
    };
}
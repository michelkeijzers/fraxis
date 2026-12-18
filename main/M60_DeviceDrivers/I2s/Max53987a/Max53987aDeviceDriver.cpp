// @file Max53987aDeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Max53987aDeviceDriver.hpp"
#include "../../../M90_Utilities/Assert/IAssert.hpp"
#include "../../../M30_Messages/Types.hpp"

namespace M60::I2s
{
    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Max53987aDeviceDriver::Max53987aDeviceDriver(
        M50::I2s::IMax53987aDeviceModel& max53987aDeviceModel,
        M90::Assert::IAssert& assert)
    :
        I2sDeviceDriver(assert),
        _max53987aDeviceModel(max53987aDeviceModel)
    {
        // No functionality required.
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Max53987aDeviceDriver::~Max53987aDeviceDriver() = default;

    size_t Max53987aDeviceDriver::WriteSamples(
        const int16_t* buffer,
        size_t length)
    {
        size_t bytesToWrite = length * sizeof(int16_t);
        size_t bytesWritten = Write(buffer, bytesToWrite, 100);
        return bytesWritten / sizeof(int16_t);
    }
}
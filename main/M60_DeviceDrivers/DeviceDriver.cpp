// @file DeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only
 
#include "DeviceDriver.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"

namespace M60
{
    DeviceDriver::DeviceDriver(
        M50::IDeviceModel& deviceModel,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities)
    : 
        _deviceModel(deviceModel),
        _assert(assert),
        _stringUtilities(stringUtilities)
    {
        // No actions required.
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    DeviceDriver::~DeviceDriver() = default;

    M50::IDeviceModel& DeviceDriver::GetDeviceModel() const
    {
        return _deviceModel;
    }

    M90::Assert::IAssert& DeviceDriver::GetAssert() const
    {
        return _assert;
    }

    M90::String::IStringUtilities& DeviceDriver::GetStringUtilities() const
    {
        return _stringUtilities;
    }
}

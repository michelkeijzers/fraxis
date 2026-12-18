// @file I2s.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2s.hpp"
#include "../../M50_DeviceModels/I2s/I2sDeviceModel.hpp"

namespace M40::I2s
{
    I2s::I2s(
        M50::I2s::II2sDeviceModel &i2sDeviceModel,
        M50::IDeviceModel &deviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    : 
        DomainModel(deviceModel, assert, log),
        _i2sDeviceModel(i2sDeviceModel)
    {
        //  No functionality required.
    }

    M50::I2s::II2sDeviceModel& I2s::GetI2sDeviceModel()
    {
        return _i2sDeviceModel;
    }
}

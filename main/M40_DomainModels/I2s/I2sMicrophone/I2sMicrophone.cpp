// @file I2sMicrophone.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2sMicrophone.hpp"
#include "../../../M50_DeviceModels/I2s/Inmp1441/IInmp1441DeviceModel.hpp"

namespace M40::I2s
{
    I2sMicrophone::I2sMicrophone(
        M50::I2s::IInmp1441DeviceModel& inmp1441DeviceModel,
        M50::IDeviceModel& deviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    : 
        DomainModel(deviceModel, assert, log),
        _inmp1441DeviceModel(inmp1441DeviceModel),
        _isRecording(false)
    {
        // No functionality required.
    }

    void I2sMicrophone::StartRecording()
    {
        _isRecording = true;
    }

    void I2sMicrophone::StopRecording()
    {
        _isRecording = false;
    }

    bool I2sMicrophone::IsRecording() const
    {
        return _isRecording;
    }

    void I2sMicrophone::ReadSamples( // NOSONAR TODO I2S
        int16_t* /* buffer */,
        size_t /* length */)
    {
        // NOSONAR TODO I2S
    }

    M50::I2s::IInmp1441DeviceModel& I2sMicrophone::GetInmp1441DeviceModel()
    {
        return _inmp1441DeviceModel;
    }
}

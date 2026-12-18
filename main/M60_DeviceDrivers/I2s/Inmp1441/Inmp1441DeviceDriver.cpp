// @file Inmp1441DeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Inmp1441DeviceDriver.hpp"
#include "../../../M90_Utilities/Assert/IAssert.hpp"
#include "../../../M30_Messages/Types.hpp"

namespace M60::I2s
{
    Inmp1441DeviceDriver::Inmp1441DeviceDriver(
        M50::I2s::IInmp1441DeviceModel& inmp1441DeviceModel,
        M90::Assert::IAssert& assert)
    :
        I2sDeviceDriver(assert),
        _inmp1441DeviceModel(inmp1441DeviceModel),
        _isRecording(false)
    {
        // No functionality required
    }

    Inmp1441DeviceDriver::~Inmp1441DeviceDriver() = default;

    void Inmp1441DeviceDriver::StartRecording()
    {
        _isRecording = true;
        Start();
    }

    void Inmp1441DeviceDriver::StopRecording()
    {
        _isRecording = false;
        Stop();
    }

    size_t Inmp1441DeviceDriver::ReadSamples(
        int16_t* buffer,
        size_t length)
    {
        if (!_isRecording)
        {
            return 0;
        }

        size_t bytesToRead = length * sizeof(int16_t);
        size_t bytesRead = Read(buffer, bytesToRead, 100);
        return bytesRead / sizeof(int16_t);
    }
}
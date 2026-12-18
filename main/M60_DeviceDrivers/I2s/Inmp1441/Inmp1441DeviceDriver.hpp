// @file Inmp1441DeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IInmp1441DeviceDriver.hpp"
#include "../I2sDeviceDriver.hpp"
#include <cstdint>

namespace M50::I2s
{
    class IInmp1441DeviceModel;
}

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
    class Inmp1441DeviceDriver : public I2sDeviceDriver, public IInmp1441DeviceDriver
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        Inmp1441DeviceDriver(
            M50::I2s::IInmp1441DeviceModel& _inmp1441DeviceModel,
            M90::Assert::IAssert& assert);

        Inmp1441DeviceDriver(
            const Inmp1441DeviceDriver&) = delete;
        
        Inmp1441DeviceDriver& operator=(
            const Inmp1441DeviceDriver&) = delete;
        
        Inmp1441DeviceDriver(
            Inmp1441DeviceDriver&&) = delete;
        
        Inmp1441DeviceDriver& operator=(
            Inmp1441DeviceDriver&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~Inmp1441DeviceDriver() override;

        void StartRecording() override;
        
        void StopRecording() override;

        size_t ReadSamples(
            int16_t* buffer,
            size_t length) override;

    private:
        M50::I2s::IInmp1441DeviceModel& _inmp1441DeviceModel;

        bool _isRecording;
    };
}
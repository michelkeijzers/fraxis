// @file Inmp1441DeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IInmp1441DeviceModel.hpp"
#include "../../../M60_DeviceDrivers/I2s/Inmp1441/Inmp1441DeviceDriver.hpp"
#include "../../DeviceModel.hpp"
#include <cstdint>

namespace M50::I2s
{
    class Inmp1441DeviceModel : public DeviceModel, public IInmp1441DeviceModel
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        Inmp1441DeviceModel(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        Inmp1441DeviceModel(
            const Inmp1441DeviceModel&) = delete;

        Inmp1441DeviceModel& operator=(
            const Inmp1441DeviceModel&) = delete;

        Inmp1441DeviceModel(
            Inmp1441DeviceModel&&) = delete;

        Inmp1441DeviceModel& operator=(
            Inmp1441DeviceModel&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~Inmp1441DeviceModel() override;

        void Initialize() override;

        [[nodiscard]] uint8_t GetI2sPort() const override;

        void SetI2sPort(
            uint8_t port) override;

        [[nodiscard]] bool IsRecording() const override;

        void SetRecording(
            bool recording) override;

    private:
        uint8_t _i2sPort;

        bool _isRecording;
    };
}

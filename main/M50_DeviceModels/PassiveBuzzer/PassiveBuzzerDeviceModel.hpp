// @file PassiveBuzzerDeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IPassiveBuzzerDeviceModel.hpp"
#include "../../M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.hpp"
#include "../DeviceModel.hpp"
#include <cstdint>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M50::PassiveBuzzer
{
    class PassiveBuzzerDeviceModel : public DeviceModel, public IPassiveBuzzerDeviceModel
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        PassiveBuzzerDeviceModel(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        PassiveBuzzerDeviceModel(
            const PassiveBuzzerDeviceModel&) = delete;

        PassiveBuzzerDeviceModel& operator=(const
            PassiveBuzzerDeviceModel&) = delete;

        PassiveBuzzerDeviceModel(
            PassiveBuzzerDeviceModel&&) = delete;

        PassiveBuzzerDeviceModel& operator=(
            PassiveBuzzerDeviceModel&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~PassiveBuzzerDeviceModel() override;

        void Initialize() override;

        [[nodiscard]] uint32_t GetFrequency() const override;

        void SetFrequency(
            uint32_t frequency) override;

        [[nodiscard]] bool IsPlaying() const override;

        void SetPlaying(
            bool playing) override;

        [[nodiscard]] uint8_t GetDutyCyclePercentage() const override;

        void SetDutyCyclePercentage(
            uint8_t dutyCyclePercentage) override;

    private:
        uint32_t _frequency;

        bool _isPlaying;

        uint8_t _dutyCyclePercentage;
    };
}
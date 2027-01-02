// @file IPassiveBuzzerDeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M50_DeviceModels/IDeviceModel.hpp"
#include <cstdint>

namespace M50::PassiveBuzzer
{
    class IPassiveBuzzerDeviceModel
    {
    public:
        virtual ~IPassiveBuzzerDeviceModel() = default;

        [[nodiscard]] virtual uint32_t GetFrequency() const = 0;

        virtual void SetFrequency(uint32_t frequency) = 0;

        [[nodiscard]] virtual bool IsPlaying() const = 0;

        virtual void SetPlaying(bool playing) = 0;

        [[nodiscard]] virtual uint8_t GetDutyCyclePercentage() const = 0;

        virtual void SetDutyCyclePercentage(
            uint8_t dutyCyclePercentage) = 0;
    };
} // namespace M50::PassiveBuzzer
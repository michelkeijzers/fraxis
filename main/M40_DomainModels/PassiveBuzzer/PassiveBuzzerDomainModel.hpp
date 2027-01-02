// @file PassiveBuzzerDomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../DomainModel.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>

namespace M50::PassiveBuzzer
{
    class IPassiveBuzzerDeviceModel;
}

namespace M40::PassiveBuzzer
{
    class PassiveBuzzerDomainModel : public DomainModel
    {
    public:
        PassiveBuzzerDomainModel(
            M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& passiveBuzzerDeviceModel,
            M50::IDeviceModel& deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        PassiveBuzzerDomainModel(
            const PassiveBuzzerDomainModel&) = delete;

        PassiveBuzzerDomainModel& operator=(
            const PassiveBuzzerDomainModel&) = delete;

        PassiveBuzzerDomainModel(
            PassiveBuzzerDomainModel&&) = delete;

        PassiveBuzzerDomainModel& operator=(
            PassiveBuzzerDomainModel&&) = delete;

        ~PassiveBuzzerDomainModel() override = default;

        void SetFrequency(
            uint32_t frequency);

        [[nodiscard]] uint32_t GetFrequency() const;

        void Start();

        void Stop();

        [[nodiscard]] bool IsPlaying() const;

        void SetDutyCyclePercentage(
            uint8_t dutyCyclePercentage);

        [[nodiscard]] uint8_t GetDutyCyclePercentage() const;

        [[nodiscard]] M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& GetPassiveBuzzerDeviceModel();

    private:
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& _passiveBuzzerDeviceModel;

        uint32_t _frequency;

        bool _isPlaying;

        uint8_t _dutyCyclePercentage;
    };
}

// @file PassiveBuzzerDomainModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerDomainModel.hpp"
#include "../../M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"

namespace M40::PassiveBuzzer
{
    PassiveBuzzerDomainModel::PassiveBuzzerDomainModel(
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& passiveBuzzerDeviceModel,
        M50::IDeviceModel& deviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :
        DomainModel(deviceModel, assert, log),
        _passiveBuzzerDeviceModel(passiveBuzzerDeviceModel),
        _frequency(0),
        _isPlaying(false),
        _dutyCyclePercentage(
            M30::Types::PASSIVE_BUZZER_DEFAULT_DUTY_CYCLE_PERCENTAGE)
    {
        // No functionality required.
    }

    void PassiveBuzzerDomainModel::SetFrequency(
        uint32_t frequency)
    {
        _frequency = frequency;
    }

    uint32_t PassiveBuzzerDomainModel::GetFrequency() const
    {
        return _frequency;
    }

    void PassiveBuzzerDomainModel::Start()
    {
        _isPlaying = true;
    }

    void PassiveBuzzerDomainModel::Stop()
    {
        _isPlaying = false;
    }

    bool PassiveBuzzerDomainModel::IsPlaying() const
    {
        return _isPlaying;
    }

    void PassiveBuzzerDomainModel::SetDutyCyclePercentage(
        uint8_t dutyCyclePercentage)
    {
        GetAssert().IsTrue(
            M30::Types::ETaskId::PassiveBuzzerTask,
            dutyCyclePercentage <=
                M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE,
            "dutyCyclePercentage");
        _dutyCyclePercentage = dutyCyclePercentage;
    }

    uint8_t PassiveBuzzerDomainModel::GetDutyCyclePercentage() const
    {
        return _dutyCyclePercentage;
    }

    M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& PassiveBuzzerDomainModel::GetPassiveBuzzerDeviceModel()
    {
        return _passiveBuzzerDeviceModel;
    }
}

// @file PassiveBuzzerDeviceModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerDeviceModel.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"

namespace M50::PassiveBuzzer
{
    PassiveBuzzerDeviceModel::PassiveBuzzerDeviceModel(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :
        DeviceModel(assert, log, stringUtilities),
        _frequency(0),
        _isPlaying(false),
        _dutyCyclePercentage(
            M30::Types::PASSIVE_BUZZER_DEFAULT_DUTY_CYCLE_PERCENTAGE)
    {}

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    PassiveBuzzerDeviceModel::~PassiveBuzzerDeviceModel() = default;

    void PassiveBuzzerDeviceModel::Initialize()
    {
        // No functionality required.
        MarkInitialized();
    }

    uint32_t PassiveBuzzerDeviceModel::GetFrequency() const
    {
        return _frequency;
    }

    void PassiveBuzzerDeviceModel::SetFrequency(
        uint32_t frequency)
    {
        GetAssert().IsTrue(
            M30::Types::ETaskId::PassiveBuzzerTask, IsInitialized());
        _frequency = frequency;
    }

    bool PassiveBuzzerDeviceModel::IsPlaying() const
    {
        return _isPlaying;
    }

    void PassiveBuzzerDeviceModel::SetPlaying(
        bool playing)
    {
        GetAssert().IsTrue(
            M30::Types::ETaskId::PassiveBuzzerTask, IsInitialized());
        _isPlaying = playing;
    }

    uint8_t PassiveBuzzerDeviceModel::GetDutyCyclePercentage() const
    {
        return _dutyCyclePercentage;
    }

    void PassiveBuzzerDeviceModel::SetDutyCyclePercentage(
        uint8_t dutyCyclePercentage)
    {
        GetAssert().IsTrue(
            M30::Types::ETaskId::PassiveBuzzerTask, IsInitialized());
        GetAssert().IsTrue(
            M30::Types::ETaskId::PassiveBuzzerTask,
            dutyCyclePercentage <=
                M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE,
            "dutyCyclePercentage");
        _dutyCyclePercentage = dutyCyclePercentage;
    }
}

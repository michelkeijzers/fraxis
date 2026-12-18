// @file PassiveBuzzerDeviceDriver.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerDeviceDriver.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M80_Services/PwmService/IPwmService.hpp"

namespace M60::PassiveBuzzer
{
    PassiveBuzzerDeviceDriver::PassiveBuzzerDeviceDriver(
        uint8_t pwmPin,
        M50::IDeviceModel& deviceModel,
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& passiveBuzzerDeviceModel,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities)
    : 
        DeviceDriver(deviceModel, assert, stringUtilities),
        _passiveBuzzerDeviceModel(passiveBuzzerDeviceModel),
        _pwmPin(pwmPin),
        _frequency(0),
        _pwmService(nullptr),
        _rtosTask(nullptr)
    {
        // No functionality required.
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    PassiveBuzzerDeviceDriver::~PassiveBuzzerDeviceDriver() = default;

    bool PassiveBuzzerDeviceDriver::IsInitialized() const
    {
        return _pwmService != nullptr;
    }

    void PassiveBuzzerDeviceDriver::Initialize()
    {
        // TODO _pwmService = new M80::PwmService::Pwm(_pwmPin, _rtosTask);  // NOSONAR TODO: no new, as member
        /// _pwmService->Config()
        // _pwmService->setPin(_pin)
    }

    M80::PwmService::IPwmService& PassiveBuzzerDeviceDriver::GetPwm()
    {
        return *_pwmService;
    }

    void PassiveBuzzerDeviceDriver::SetConfiguration(
        uint8_t pwmPin)
    {
        _pwmPin = pwmPin;
    }

    void PassiveBuzzerDeviceDriver::SetRtosTask(
        M81::RtosTask::IRtosTask& rtosTask)
    {
        _rtosTask = &rtosTask;
    }

    void PassiveBuzzerDeviceDriver::SetFrequency(
        uint32_t frequency)
    {
        _frequency = frequency;
        if (IsInitialized())
        {
            GetPwm().SetFrequency(frequency);
        }
    }

    void PassiveBuzzerDeviceDriver::Start()
    {
        if (_frequency > 0)
        {
            GetPwm().SetFrequency(_frequency);
            GetPwm().Start();
        }
    }

    void PassiveBuzzerDeviceDriver::Stop()
    {
        GetPwm().Stop();
    }
}

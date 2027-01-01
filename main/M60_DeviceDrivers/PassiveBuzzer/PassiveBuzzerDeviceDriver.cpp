// @file PassiveBuzzerDeviceDriver.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerDeviceDriver.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M80_Services/PwmService/IPwmService.hpp"

namespace M60::PassiveBuzzer
{
    namespace
    {
        // A 50% duty cycle gives the loudest square wave for a passive buzzer.
        constexpr float DUTY_CYCLE = 0.5f;
    }

    PassiveBuzzerDeviceDriver::PassiveBuzzerDeviceDriver(
        uint8_t pwmPin,
        M80::PwmService::IPwmService& pwmService,
        M50::IDeviceModel& deviceModel,
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& passiveBuzzerDeviceModel,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities)
    : 
        DeviceDriver(deviceModel, assert, stringUtilities),
        _passiveBuzzerDeviceModel(passiveBuzzerDeviceModel),
        _pwmPin(pwmPin),
        _frequency(0),
        _pwmService(pwmService),
        _rtosTask(nullptr),
        _initialized(false)
    {
        // No functionality required.
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    PassiveBuzzerDeviceDriver::~PassiveBuzzerDeviceDriver()
    {
        if (IsInitialized())
        {
            Stop();
        }
    }

    bool PassiveBuzzerDeviceDriver::IsInitialized() const
    {
        return _initialized;
    }

    void PassiveBuzzerDeviceDriver::Initialize()
    {
        _pwmService.Config(_pwmPin, _frequency, DUTY_CYCLE);
        _initialized = true;
    }

    M80::PwmService::IPwmService& PassiveBuzzerDeviceDriver::GetPwm()
    {
        return _pwmService;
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
        if (IsInitialized() && (_frequency > 0))
        {
            GetPwm().SetFrequency(_frequency);
            GetPwm().Start();
        }
    }

    void PassiveBuzzerDeviceDriver::Stop()
    {
        if (IsInitialized())
        {
            GetPwm().Stop();
        }
    }
}

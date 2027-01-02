// @file PassiveBuzzerDeviceDriver.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerDeviceDriver.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"
#include "../../M80_Services/PwmService/IPwmService.hpp"

namespace M60::PassiveBuzzer
{
    PassiveBuzzerDeviceDriver::PassiveBuzzerDeviceDriver(
        uint8_t pwmPin,
        M80::PwmService::IPwmService& pwmService,
        M50::IDeviceModel& deviceModel,
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& passiveBuzzerDeviceModel,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities,
        M90::Log::ILog* log)
    : 
        DeviceDriver(deviceModel, assert, stringUtilities),
        _passiveBuzzerDeviceModel(passiveBuzzerDeviceModel),
        _pwmPin(pwmPin),
        _frequency(0),
        _dutyCyclePercentage(
            M30::Types::PASSIVE_BUZZER_DEFAULT_DUTY_CYCLE_PERCENTAGE),
        _pwmService(pwmService),
        _rtosTask(nullptr),
        _log(log),
        _errorLogged(false)
    {
        GetAssert().IsEsp32Pin(
            M30::Types::ETaskId::PassiveBuzzerTask, pwmPin, "PWM pin");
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
        return DeviceDriver::IsInitialized();
    }

    void PassiveBuzzerDeviceDriver::LogError(
        const char* message)
    {
        if (!_errorLogged && (_log != nullptr))
        {
            _log->Text(
                M30::Types::ETaskId::PassiveBuzzerTask,
                message,
                M30::Types::ELogLevel::Error);
            _errorLogged = true;
        }
    }

    void PassiveBuzzerDeviceDriver::Initialize()
    {
        _pwmService.Config(_pwmPin, _frequency, GetDutyCycle());
        if (_pwmService.ConfigTimer() != ESP_OK)
        {
            LogError("Passive buzzer PWM configuration failed");
            return;
        }

        _errorLogged = false;
        MarkInitialized();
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
        if (IsInitialized() && (GetPwm().SetFrequency(frequency) != ESP_OK))
        {
            LogError("Passive buzzer frequency failed");
            (void)GetPwm().Stop();
        }
    }

    void PassiveBuzzerDeviceDriver::SetDutyCyclePercentage(
        uint8_t dutyCyclePercentage)
    {
        GetAssert().IsTrue(
            M30::Types::ETaskId::PassiveBuzzerTask,
            dutyCyclePercentage <=
                M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE,
            "dutyCyclePercentage");
        _dutyCyclePercentage = dutyCyclePercentage;
        if (IsInitialized() && (GetPwm().SetDutyCycle(GetDutyCycle()) != ESP_OK))
        {
            LogError("Passive buzzer duty cycle failed");
            (void)GetPwm().Stop();
        }
    }

    float PassiveBuzzerDeviceDriver::GetDutyCycle() const
    {
        return static_cast<float>(_dutyCyclePercentage) / 100.0f;
    }

    void PassiveBuzzerDeviceDriver::Start()
    {
        if (IsInitialized() && (_frequency > 0))
        {
            if (GetPwm().SetFrequency(_frequency) != ESP_OK)
            {
                LogError("Passive buzzer start failed");
                (void)GetPwm().Stop();
                return;
            }
            if (GetPwm().Start() != ESP_OK)
            {
                LogError("Passive buzzer start failed");
                (void)GetPwm().Stop();
                return;
            }
            _errorLogged = false;
        }
    }

    void PassiveBuzzerDeviceDriver::Stop()
    {
        if (IsInitialized() && (GetPwm().Stop() != ESP_OK))
        {
            LogError("Passive buzzer stop failed");
        }
    }
}

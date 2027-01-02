// @file PassiveBuzzerDeviceDriver.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IPassiveBuzzerDeviceDriver.hpp"
#include "../DeviceDriver.hpp"
#include <cstdint>

namespace M50::PassiveBuzzer
{
    class IPassiveBuzzerDeviceModel;
}

namespace M80::PwmService
{
    class IPwmService;
}

namespace M81::RtosTask
{
    class IRtosTask;
}

namespace M90::Log
{
    class ILog;
}

namespace M60::PassiveBuzzer
{
    class PassiveBuzzerDeviceDriver : public DeviceDriver, public IPassiveBuzzerDeviceDriver
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        PassiveBuzzerDeviceDriver(
            uint8_t pwmPin,
            M80::PwmService::IPwmService& pwmService,
            M50::IDeviceModel& deviceModel,
            M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& passiveBuzzerDeviceModel,
            M90::Assert::IAssert& assert,
            M90::String::IStringUtilities& stringUtilities,
            M90::Log::ILog* log = nullptr);

        PassiveBuzzerDeviceDriver(
            const PassiveBuzzerDeviceDriver&) = delete;
        
        PassiveBuzzerDeviceDriver& operator=(
            const PassiveBuzzerDeviceDriver&) = delete;
        
        PassiveBuzzerDeviceDriver(
            PassiveBuzzerDeviceDriver&&) = delete;
        
        PassiveBuzzerDeviceDriver& operator=(
            PassiveBuzzerDeviceDriver&&) = delete;

        ~PassiveBuzzerDeviceDriver() override;

        [[nodiscard]] bool IsInitialized() const override;
        void Initialize() override;

        [[nodiscard]] M80::PwmService::IPwmService& GetPwm() override;

        void SetConfiguration(
            uint8_t pwmPin) override;

        void SetRtosTask(
            M81::RtosTask::IRtosTask& rtosTask) override;

        void SetFrequency(
            uint32_t frequency) override;

        void SetDutyCyclePercentage(
            uint8_t dutyCyclePercentage) override;

        void Start() override;

        void Stop() override;

    private:
        [[nodiscard]] float GetDutyCycle() const;

        void LogError(
            const char* message);

        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& _passiveBuzzerDeviceModel;

        uint8_t _pwmPin;

        uint32_t _frequency;

        uint8_t _dutyCyclePercentage;

        M80::PwmService::IPwmService& _pwmService;

        M81::RtosTask::IRtosTask* _rtosTask;

        M90::Log::ILog* _log;

        bool _errorLogged;
    };
}
// @file PwmService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IPwmService.hpp" 
#include "../Service.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M80::PwmService
{
    class PwmService : public Service, public IPwmService
    {
    public:
        explicit PwmService(
            M90::Assert::IAssert& assert);

        PwmService(
            const PwmService&) = delete;

        PwmService& operator=(
            const PwmService&) = delete;

        PwmService(
            PwmService&&) = delete;

        PwmService& operator=(
            PwmService&&) = delete;

        virtual ~PwmService() = default;

        void Config(
            uint8_t pin,
            uint32_t frequency,
            float dutyCycle) override;

        uint8_t GetPin() const override;

        uint32_t GetFrequency() const override;

        esp_err_t SetFrequency(
            uint32_t frequency) override;

        float GetDutyCycle() const override;

        esp_err_t SetDutyCycle(
            float dutyCycle) override;

        bool GetStarted() const override;

        esp_err_t Start() override;

        esp_err_t Stop() override;

    private:
        uint8_t _pin;

        uint32_t _frequency;

        float _dutyCycle;

        bool _started;
    };
}

// @file PwmService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "PwmService.hpp"

namespace M80::PwmService
{
    PwmService::PwmService(
        M90::Assert::IAssert& assert)
    :
        Service(assert),
        _pin(0),
        _frequency(0),
        _dutyCycle(0.0f),
        _started(0)
    {
    }

    void PwmService::Config(
        uint8_t pin,
        uint32_t frequency,
        float dutyCycle)
    {
        _pin = pin;
        _frequency = frequency;
        _dutyCycle = dutyCycle;
    }

    bool PwmService::GetStarted() const
    {
        return _started;
    }

    uint8_t PwmService::GetPin() const
    {
        return _pin;
    }

    uint32_t PwmService::GetFrequency() const
    {
        return _frequency;
    }

    esp_err_t PwmService::SetFrequency(
        uint32_t frequency)
    {
        esp_err_t err = ESP_OK;
        if (frequency != _frequency)
        {
            _frequency = frequency;
            err = AdjustFrequency();
        }

        return err;
    }

    float PwmService::GetDutyCycle() const
    {
        return _dutyCycle;
    }

    esp_err_t PwmService::SetDutyCycle(
        float dutyCycle)
    {
        esp_err_t err = ESP_OK;
        if (dutyCycle != _dutyCycle)
        {
            _dutyCycle = dutyCycle;
            err = AdjustDutyCycle();
        }

        return err;
    }

    esp_err_t PwmService::Start()
    {
        esp_err_t err = ConfigTimer();
        if (err == ESP_OK)
        {
            _started = true;
        }
        return err;
    }

    esp_err_t PwmService::Stop()
    {
        if (!_started)
        {
            return ESP_OK;
        }

        esp_err_t err = LedcStop();
        if (err == ESP_OK)
        {
            _started = false;
        }
        return err;
    }
}

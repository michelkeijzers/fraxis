// @file HostPwmService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "HostPwmService.hpp"

namespace M80::PwmService
{
    HostPwmService::HostPwmService(
        M90::Assert::IAssert& assert)
    :
        PwmService(assert)
    {
        // No funcationality required.
    }

    esp_err_t HostPwmService::ConfigTimer()
    {
        return ESP_OK;
    }

    esp_err_t HostPwmService::LedcStop()
    {
        return ESP_OK;
    }

    esp_err_t HostPwmService::AdjustFrequency()
    {
        return ESP_OK;
    }

    esp_err_t HostPwmService::AdjustDutyCycle()
    {
        return ESP_OK;
    }
}

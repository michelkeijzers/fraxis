// @file WindowsPwmService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "WindowsPwmService.hpp"

namespace M80::PwmService
{
    WindowsPwmService::WindowsPwmService(
        M90::Assert::IAssert& assert)
    :
        PwmService(assert)
    {
        // No funcationality required.
    }

    esp_err_t WindowsPwmService::ConfigTimer()
    {
        return ESP_OK;
    }

    esp_err_t WindowsPwmService::LedcStop()
    {
        return ESP_OK;
    }

    esp_err_t WindowsPwmService::AdjustFrequency()
    {
        return ESP_OK;
    }

    esp_err_t WindowsPwmService::AdjustDutyCycle()
    {
        return ESP_OK;
    }
}

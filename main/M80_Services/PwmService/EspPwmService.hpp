// @file EspPwmService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#pragma once

#include "PwmService.hpp"
#include "driver/ledc.h"
#include <cstdint>

namespace M90::Assert
{
    class IAssert;
}

namespace M80::PwmService
{
    class EspPwmService : public PwmService
    {
    public:
        explicit EspPwmService(
            M90::Assert::IAssert& assert);

        EspPwmService(
            const EspPwmService&) = delete;

        EspPwmService& operator=(
            const EspPwmService&) = delete;

        EspPwmService(
            EspPwmService&&) = delete;

        EspPwmService& operator=(
            EspPwmService&&) = delete;

        ~EspPwmService() override;

        esp_err_t ConfigTimer() override;

        esp_err_t LedcStop() override;

        esp_err_t AdjustFrequency() override;

        esp_err_t AdjustDutyCycle() override;

    private:
        ledc_channel_t _channel;
    };
}

#endif // ESP_PLATFORM

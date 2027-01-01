// @file HostPwmService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "PwmService.hpp"
#include <cstdint>

namespace M90::Assert
{
    class IAssert;
}

namespace M80::PwmService
{
    class HostPwmService : public PwmService
    {
    public:
        explicit HostPwmService(
            M90::Assert::IAssert& assert);

        ~HostPwmService() = default;

        esp_err_t ConfigTimer() override;

        esp_err_t LedcStop() override;

        esp_err_t AdjustFrequency() override;

        esp_err_t AdjustDutyCycle() override;
    };
}

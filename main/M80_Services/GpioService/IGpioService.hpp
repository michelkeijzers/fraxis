// @file IGpioService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#ifdef ESP_PLATFORM
#include "esp_err.h"
#else
#include "../../M80_Services/IService.hpp"
#include  "../WindowsEspErr.hpp"
#endif 

#include <cstdint>

namespace M80::GpioService
{
    class IGpioService
    {
    public:
        IGpioService& operator=(
            IGpioService&&) = delete;

        virtual ~IGpioService() = default;

        virtual esp_err_t ConfigAsOutput(
            uint8_t pin) = 0;

        virtual esp_err_t ConfigAsInterruptInput(
            uint8_t pin) = 0;

        virtual esp_err_t SetLevel(
            uint8_t pin,
            bool level) = 0;

       virtual esp_err_t InstallIsrService() = 0;

        virtual esp_err_t AddMcp23017InterruptHandler(
            int pin,
            void (*interruptCallbackFunction)(void*),
            void* arg) = 0;

        virtual void DelayUs(
            uint32_t microSeconds) = 0;
    };
}

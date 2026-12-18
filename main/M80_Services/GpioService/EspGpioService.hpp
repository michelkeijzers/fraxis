// @file EspGpioService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#pragma once

#include "GpioService.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M80::GpioService
{
    class EspGpioService : public GpioService
    {
    public:
        explicit EspGpioService(
            M90::Assert::IAssert& assert);

        EspGpioService(
            const EspGpioService&) = delete;
        EspGpioService& operator=(
            const EspGpioService&) = delete;
        EspGpioService(
            EspGpioService&&) = delete;
        EspGpioService& operator=(
            EspGpioService&&) = delete;

        ~EspGpioService() override = default;

    private:
        esp_err_t ConfigAsOutput(
            uint8_t pin) override;

        esp_err_t ConfigAsInterruptInput(
            uint8_t pin) override;

        esp_err_t SetLevel(
            uint8_t pin,
            bool level) override;

        esp_err_t AddMcp23017InterruptHandler(
            int pin,
            void (*interruptCallbackFunction)(void*),
            void* arg) override;

        void DelayUs(uint32_t microSeconds) override;

        esp_err_t InstallIsrServiceWhenNotInstalledYet() override;
    };
}

#endif // ESP_PLATFORM

// @file HostGpioService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../WindowsEspErr.hpp"
#include "GpioService.hpp"

namespace M90::Assert
{
    class IAssert;
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4250)
#endif

namespace M80::GpioService
{
    class HostGpioService : public GpioService
    {
    public:
        explicit HostGpioService(
            M90::Assert::IAssert& assert);

        ~HostGpioService() = default;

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

        void DelayUs(uint32_t us) override;

    private:
        esp_err_t InstallIsrServiceWhenNotInstalledYet() override;
    };
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

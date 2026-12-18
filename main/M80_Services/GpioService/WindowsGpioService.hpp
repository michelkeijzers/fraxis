// @file WindowsGpioService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../WindowsEspErr.hpp"
#include "GpioService.hpp"
#include <chrono>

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
    class WindowsGpioService : public GpioService
    {
    public:
        explicit WindowsGpioService(
            M90::Assert::IAssert& assert);

        ~WindowsGpioService() = default;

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

        std::chrono::milliseconds _lastTimeSentTm1637CentralPanel;

        std::chrono::milliseconds _lastTimeSentTm1637Player1;

        std::chrono::milliseconds _lastTimeSentTm1637Player2;
    };
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

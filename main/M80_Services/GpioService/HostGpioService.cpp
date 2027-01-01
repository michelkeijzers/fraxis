// @file HostGpioService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "HostGpioService.hpp"

namespace M80::GpioService
{
    HostGpioService::HostGpioService(
        M90::Assert::IAssert& assert)
    :
        GpioService(assert)
    {
        // No functionality required.
    }

    esp_err_t HostGpioService::ConfigAsOutput(
        uint8_t /* pin */)
    {
        return ESP_OK;
    }

    esp_err_t HostGpioService::ConfigAsInterruptInput(
        uint8_t /* pin */)
    {
        return ESP_OK;
    }

    esp_err_t HostGpioService::SetLevel(
        uint8_t /* pin */,
        bool /* level */)
    {
        // The simulator reads the GPIO state from the device model.
        return ESP_OK;
    }

    esp_err_t HostGpioService::InstallIsrServiceWhenNotInstalledYet()
    {
        return ESP_OK;
    }

    esp_err_t HostGpioService::AddMcp23017InterruptHandler(
        int /* pin */,
        void (* /* interruptCallbackFunction */)(void*), // NOSONAR S5008: void more meaningful name
        void* /* arg */) // NOSONAR: S5008: void *
    {
        return ESP_OK;
    }

    void HostGpioService::DelayUs(
        uint32_t /* us */)
    {
        // Ignore us delay.
    }
}

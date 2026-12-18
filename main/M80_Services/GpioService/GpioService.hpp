// @file GpioService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IGpioService.hpp"
#include "../Service.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M80::GpioService
{
    class GpioService : public Service, public IGpioService
    {
    public:
        explicit GpioService(
            M90::Assert::IAssert& assert);

        GpioService(
            const GpioService&) = delete;
        
        GpioService& operator=(
            const GpioService&) = delete;
        
        GpioService(
            GpioService&&) = delete;
        
        GpioService& operator=(
            GpioService&&) = delete;

        virtual ~GpioService() = default;

        esp_err_t InstallIsrService() override;

    protected:
        virtual esp_err_t InstallIsrServiceWhenNotInstalledYet() = 0;

    private:
        static bool _isIsrServiceInstalled;
    };
}

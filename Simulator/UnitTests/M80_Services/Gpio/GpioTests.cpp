// @file GpioTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/GpioService/GpioService.hpp"
#include "../../../../main/M80_Services/GpioService/IGpioService.hpp"
#include "../../../../main/M80_Services/GpioService/WindowsGpioService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M80::GpioTests
{
    class TestGpio : public M80::GpioService::GpioService
    {
    public:
        explicit TestGpio(M90::Assert::IAssert& assertion)
            : M80::GpioService::GpioService(assertion)
        {}

        esp_err_t ConfigAsOutput(uint8_t) override { return ESP_OK; }
        esp_err_t ConfigAsInterruptInput(uint8_t) override { return ESP_OK; }
        esp_err_t SetLevel(uint8_t, bool) override { return ESP_OK; }
        esp_err_t AddMcp23017InterruptHandler(int, void (*)(void*), void*) override { return ESP_OK; }
        void DelayUs(uint32_t) override {}

        esp_err_t InstallIsrServiceWhenNotInstalledYet() override
        {
            ++installCalls;
            return installResult;
        }

        int installCalls = 0;
        esp_err_t installResult = ESP_OK;
    };

    TEST(GpioTest, InstallsIsrServiceOnceAndRetriesFailure)
    {
        M90::UnitTests::TestAssert assertion;
        TestGpio gpio(assertion);
        M80::GpioService::IGpioService& service = gpio;

        gpio.installResult = ESP_FAIL;
        EXPECT_EQ(service.InstallIsrService(), ESP_FAIL);
        EXPECT_EQ(gpio.installCalls, 1);

        gpio.installResult = ESP_OK;
        EXPECT_EQ(service.InstallIsrService(), ESP_OK);
        EXPECT_EQ(gpio.installCalls, 2);
        EXPECT_EQ(service.InstallIsrService(), ESP_OK);
        EXPECT_EQ(gpio.installCalls, 2);
    }

    TEST(GpioTest, WindowsImplementationSupportsNonDisplayOperations)
    {
        M90::UnitTests::TestAssert assertion;
        M80::GpioService::WindowsGpioService implementation{ assertion };
        M80::GpioService::IGpioService& gpio = implementation;

        EXPECT_EQ(gpio.ConfigAsOutput(18), ESP_OK);
        EXPECT_EQ(gpio.ConfigAsInterruptInput(19), ESP_OK);
        EXPECT_EQ(gpio.SetLevel(0, true), ESP_OK);
        EXPECT_EQ(gpio.InstallIsrService(), ESP_OK);
        EXPECT_EQ(gpio.AddMcp23017InterruptHandler(4, nullptr, nullptr), ESP_OK);
        gpio.DelayUs(25);
    }
}

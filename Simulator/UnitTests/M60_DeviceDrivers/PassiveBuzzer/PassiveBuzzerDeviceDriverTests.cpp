// @file PassiveBuzzerDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/PassiveBuzzer/IPassiveBuzzerDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include "../../../../main/M50_DeviceModels/PassiveBuzzer/IPassiveBuzzerDeviceModel.hpp"
#include "../../../../main/M80_Services/Pwm/Pwm.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M60::PassiveBuzzerTests
{
    class TestPwm : public M80::Pwm::Pwm
    {
    public:
        explicit TestPwm(M90::Assert::IAssert& assertion) : M80::Pwm::Pwm(assertion) {}
        esp_err_t ConfigTimer() override { return ESP_OK; }
        esp_err_t AdjustFrequency() override { ++frequencyCalls; return ESP_OK; }
        esp_err_t AdjustDutyCycle() override { return ESP_OK; }
        esp_err_t LedcStop() override { return ESP_OK; }
        esp_err_t Start() override { ++startCalls; return ESP_OK; }
        esp_err_t Stop() override { ++stopCalls; return ESP_OK; }
        size_t startCalls = 0, frequencyCalls = 0, stopCalls = 0;
    };

    class TestBuzzerModel : public M50::PassiveBuzzer::IPassiveBuzzerDeviceModel
    {
    public:
        uint8_t GetPwmPin() const override { return pin; }
        void SetPwmPin(uint8_t value) override { pin = value; }
        uint32_t GetFrequency() const override { return frequency; }
        void SetFrequency(uint32_t value) override { frequency = value; }
        bool IsPlaying() const override { return playing; }
        void SetPlaying(bool value) override { playing = value; }
        uint8_t pin = 0;
        uint32_t frequency = 0;
        bool playing = false;
    };

    TEST(PassiveBuzzerDeviceDriverTest, StartsOnlyForNonzeroFrequencyAndControlsInjectedPwm)
    {
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities stringUtilities{ assertion };
        M60::PassiveBuzzer::PassiveBuzzerDeviceDriver implementation{ assertion, stringUtilities };
        M60::PassiveBuzzer::IPassiveBuzzerDeviceDriver& driver = implementation;
        TestPwm pwm{ assertion };
        TestBuzzerModel model;
        model.SetPwmPin(18);
        model.SetFrequency(440);
        driver.SetPassiveBuzzerDeviceModel(model);
        driver.SetConfiguration(model.GetPwmPin());
        driver.SetPwm(pwm);

        EXPECT_EQ(&driver.GetPassiveBuzzerDeviceModel(), &model);
        EXPECT_EQ(&driver.GetPwm(), &pwm);
        EXPECT_TRUE(implementation.IsInitialized());
        driver.Start();
        EXPECT_EQ(pwm.startCalls, 0U);
        driver.SetFrequency(440);
        EXPECT_EQ(pwm.frequencyCalls, 1U);
        driver.Start();
        EXPECT_EQ(pwm.startCalls, 1U);
        EXPECT_EQ(pwm.frequencyCalls, 1U);
        driver.Stop();
        EXPECT_EQ(pwm.stopCalls, 1U);
        driver.SetFrequency(0);
        driver.Start();
        EXPECT_EQ(pwm.startCalls, 1U);
    }

    TEST(PassiveBuzzerTaskDeviceDriversDelegateTest, RunsLifecycleAndExposesInjectedServices)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate delegate{ assertion, log };

        delegate.Initialize();
        delegate.Run();
    }
}

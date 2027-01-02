// @file PassiveBuzzerDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M00_System/DeviceSettings.hpp"
#include "../../../../main/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/PassiveBuzzer/IPassiveBuzzerDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include "../../../../main/M50_DeviceModels/PassiveBuzzer/IPassiveBuzzerDeviceModel.hpp"
#include "../../../../main/M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.hpp"
#include "../../../../main/M80_Services/PwmService/PwmService.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M60::PassiveBuzzerTests
{
    class TestPwm : public M80::PwmService::PwmService
    {
    public:
        explicit TestPwm(M90::Assert::IAssert& assertion)
            : M80::PwmService::PwmService(assertion)
        {}
        esp_err_t ConfigTimer() override { ++configTimerCalls; return ESP_OK; }
        esp_err_t AdjustFrequency() override { ++frequencyCalls; return ESP_OK; }
        esp_err_t AdjustDutyCycle() override { ++dutyCycleCalls; return ESP_OK; }
        esp_err_t LedcStop() override { ++ledcStopCalls; return ESP_OK; }
        size_t configTimerCalls = 0;
        size_t frequencyCalls = 0;
        size_t dutyCycleCalls = 0;
        size_t ledcStopCalls = 0;
    };

    class TestBuzzerModel
        : public M50::PassiveBuzzer::IPassiveBuzzerDeviceModel
        , public M50::IDeviceModel
    {
    public:
        uint32_t GetFrequency() const override { return frequency; }
        void SetFrequency(uint32_t value) override { frequency = value; }
        bool IsPlaying() const override { return playing; }
        void SetPlaying(bool value) override { playing = value; }
        uint8_t GetDutyCyclePercentage() const override
        {
            return dutyCyclePercentage;
        }
        void SetDutyCyclePercentage(uint8_t value) override
        {
            dutyCyclePercentage = value;
        }
        void Initialize() override { MarkInitialized(); }
        uint32_t frequency = 0;
        bool playing = false;
        uint8_t dutyCyclePercentage = 50;
    };

    TEST(PassiveBuzzerDeviceDriverTest, ConfiguresPwmPinAndControlsTone)
    {
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities stringUtilities{ assertion };
        TestBuzzerModel model;
        TestPwm pwm{ assertion };
        M60::PassiveBuzzer::PassiveBuzzerDeviceDriver implementation{
            M00::DeviceSettings::PIN_PASSIVE_BUZZER, pwm, model, model,
            assertion, stringUtilities };
        M60::PassiveBuzzer::IPassiveBuzzerDeviceDriver& driver = implementation;

        EXPECT_EQ(M00::DeviceSettings::PIN_PASSIVE_BUZZER, 4);
        EXPECT_EQ(assertion.isEsp32PinCalls, 1);
        EXPECT_EQ(assertion.lastPin, M00::DeviceSettings::PIN_PASSIVE_BUZZER);
        EXPECT_FALSE(implementation.IsInitialized());
        EXPECT_EQ(&driver.GetPwm(), &pwm);
        EXPECT_EQ(pwm.GetFrequency(), 0U);

        driver.SetFrequency(440);
        EXPECT_EQ(pwm.GetFrequency(), 0U);
        driver.Start();
        EXPECT_FALSE(pwm.GetStarted());
        EXPECT_EQ(pwm.configTimerCalls, 0U);

        driver.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
        EXPECT_EQ(pwm.GetPin(), 4);
        EXPECT_EQ(pwm.GetFrequency(), 440U);
        EXPECT_FLOAT_EQ(pwm.GetDutyCycle(), 0.5f);
        EXPECT_FALSE(pwm.GetStarted());
        EXPECT_EQ(pwm.configTimerCalls, 1U);

        driver.Start();
        EXPECT_TRUE(pwm.GetStarted());
        EXPECT_EQ(pwm.configTimerCalls, 2U);

        driver.SetDutyCyclePercentage(25);
        EXPECT_FLOAT_EQ(pwm.GetDutyCycle(), 0.25f);
        EXPECT_EQ(pwm.dutyCycleCalls, 1U);
        driver.SetDutyCyclePercentage(25);
        EXPECT_EQ(pwm.dutyCycleCalls, 1U);

        driver.SetFrequency(880);
        EXPECT_EQ(pwm.GetFrequency(), 880U);
        EXPECT_EQ(pwm.frequencyCalls, 1U);
        EXPECT_TRUE(pwm.GetStarted());

        driver.Stop();
        EXPECT_FALSE(pwm.GetStarted());
        EXPECT_EQ(pwm.ledcStopCalls, 1U);

        driver.SetFrequency(0);
        EXPECT_EQ(pwm.GetFrequency(), 0U);
        EXPECT_EQ(pwm.frequencyCalls, 2U);
        driver.Start();
        EXPECT_FALSE(pwm.GetStarted());
        EXPECT_EQ(pwm.configTimerCalls, 2U);
    }

    TEST(PassiveBuzzerDeviceDriverTest, RejectsDutyCycleAboveMaximum)
    {
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities stringUtilities{ assertion };
        TestBuzzerModel model;
        TestPwm pwm{ assertion };
        M60::PassiveBuzzer::PassiveBuzzerDeviceDriver implementation{
            M00::DeviceSettings::PIN_PASSIVE_BUZZER, pwm, model, model,
            assertion, stringUtilities };
        implementation.Initialize();

        implementation.SetDutyCyclePercentage(51);
        EXPECT_FALSE(assertion.lastIsTrueCondition);

        implementation.SetDutyCyclePercentage(50);
        EXPECT_TRUE(assertion.lastIsTrueCondition);
        EXPECT_FLOAT_EQ(pwm.GetDutyCycle(), 0.5f);
    }

    TEST(PassiveBuzzerDeviceDriverTest, StoresSettingsBeforeInitializeAndStopsInDestructor)
    {
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities stringUtilities{ assertion };
        TestBuzzerModel model;
        TestPwm pwm{ assertion };
        {
            M60::PassiveBuzzer::PassiveBuzzerDeviceDriver implementation{
                M00::DeviceSettings::PIN_PASSIVE_BUZZER, pwm, model, model,
                assertion, stringUtilities };

            implementation.SetFrequency(440);
            implementation.SetDutyCyclePercentage(25);
            implementation.Stop();
            EXPECT_EQ(pwm.GetFrequency(), 0U);
            EXPECT_FLOAT_EQ(pwm.GetDutyCycle(), 0.0f);
            EXPECT_EQ(pwm.ledcStopCalls, 0U);

            implementation.Initialize();
            EXPECT_EQ(pwm.GetFrequency(), 440U);
            EXPECT_FLOAT_EQ(pwm.GetDutyCycle(), 0.25f);

            implementation.Start();
            EXPECT_TRUE(pwm.GetStarted());
        }

        EXPECT_FALSE(pwm.GetStarted());
        EXPECT_EQ(pwm.ledcStopCalls, 1U);
    }

    class DelegateFixture
    {
    public:
        DelegateFixture()
        :
            strings{ assertion },
            pwm{ assertion },
            deviceModel{},
            driver{
                M00::DeviceSettings::PIN_PASSIVE_BUZZER, pwm, deviceModel,
                deviceModel, assertion, strings },
            domainModel{ sourceModel, deviceModel, assertion, log },
            delegate{ assertion, log, domainModel, deviceModel, driver }
        {
            deviceModel.Initialize();
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        TestPwm pwm;
        TestBuzzerModel sourceModel;
        TestBuzzerModel deviceModel;
        M60::PassiveBuzzer::PassiveBuzzerDeviceDriver driver;
        M40::PassiveBuzzer::PassiveBuzzerDomainModel domainModel;
        M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate delegate;
    };

    TEST(PassiveBuzzerTaskDeviceDriversDelegateTest, InitializeConfiguresDriverAndRunAppliesToneChanges)
    {
        DelegateFixture fixture;

        fixture.delegate.Initialize();
        EXPECT_TRUE(fixture.driver.IsInitialized());
        EXPECT_EQ(fixture.pwm.GetPin(), 4);
        EXPECT_FALSE(fixture.pwm.GetStarted());

        fixture.delegate.Run();
        EXPECT_FALSE(fixture.pwm.GetStarted());
        EXPECT_EQ(fixture.pwm.frequencyCalls, 0U);
        EXPECT_EQ(fixture.deviceModel.GetFrequency(), 0U);
        EXPECT_FALSE(fixture.deviceModel.IsPlaying());

        fixture.domainModel.SetFrequency(880);
        fixture.domainModel.Start();
        fixture.delegate.Run();
        EXPECT_EQ(fixture.pwm.GetFrequency(), 880U);
        EXPECT_EQ(fixture.pwm.frequencyCalls, 1U);
        EXPECT_TRUE(fixture.pwm.GetStarted());
        EXPECT_EQ(fixture.deviceModel.GetFrequency(), 880U);
        EXPECT_TRUE(fixture.deviceModel.IsPlaying());

        fixture.delegate.Run();
        EXPECT_EQ(fixture.pwm.frequencyCalls, 1U);
        EXPECT_EQ(fixture.pwm.configTimerCalls, 2U);

        fixture.domainModel.SetFrequency(440);
        fixture.delegate.Run();
        EXPECT_EQ(fixture.pwm.GetFrequency(), 440U);
        EXPECT_EQ(fixture.pwm.frequencyCalls, 2U);
        EXPECT_TRUE(fixture.pwm.GetStarted());
        EXPECT_EQ(fixture.deviceModel.GetFrequency(), 440U);

        fixture.domainModel.SetDutyCyclePercentage(20);
        fixture.delegate.Run();
        EXPECT_FLOAT_EQ(fixture.pwm.GetDutyCycle(), 0.2f);
        EXPECT_EQ(fixture.pwm.dutyCycleCalls, 1U);
        EXPECT_EQ(fixture.deviceModel.GetDutyCyclePercentage(), 20U);

        fixture.delegate.Run();
        EXPECT_EQ(fixture.pwm.dutyCycleCalls, 1U);

        fixture.domainModel.Stop();
        fixture.delegate.Run();
        EXPECT_FALSE(fixture.pwm.GetStarted());
        EXPECT_EQ(fixture.pwm.ledcStopCalls, 1U);
        EXPECT_FALSE(fixture.deviceModel.IsPlaying());
    }

    TEST(PassiveBuzzerTaskDeviceDriversDelegateTest, AppliesDutyCycleWhileStoppedAndRestartsTone)
    {
        DelegateFixture fixture;
        fixture.delegate.Initialize();

        fixture.domainModel.SetDutyCyclePercentage(30);
        fixture.delegate.Run();
        EXPECT_FLOAT_EQ(fixture.pwm.GetDutyCycle(), 0.3f);
        EXPECT_EQ(fixture.pwm.dutyCycleCalls, 1U);
        EXPECT_EQ(fixture.deviceModel.GetDutyCyclePercentage(), 30U);
        EXPECT_FALSE(fixture.pwm.GetStarted());

        fixture.domainModel.SetFrequency(880);
        fixture.domainModel.Start();
        fixture.delegate.Run();
        ASSERT_TRUE(fixture.pwm.GetStarted());
        ASSERT_TRUE(fixture.deviceModel.IsPlaying());

        fixture.domainModel.Stop();
        fixture.delegate.Run();
        ASSERT_FALSE(fixture.pwm.GetStarted());
        ASSERT_FALSE(fixture.deviceModel.IsPlaying());

        fixture.domainModel.Start();
        fixture.delegate.Run();
        EXPECT_TRUE(fixture.pwm.GetStarted());
        EXPECT_TRUE(fixture.deviceModel.IsPlaying());
        EXPECT_EQ(fixture.pwm.GetFrequency(), 880U);
    }

    TEST(PassiveBuzzerTaskDeviceDriversDelegateTest, ZeroFrequencyStopsPlayingTone)
    {
        DelegateFixture fixture;
        fixture.delegate.Initialize();

        fixture.domainModel.SetFrequency(880);
        fixture.domainModel.Start();
        fixture.delegate.Run();
        ASSERT_TRUE(fixture.pwm.GetStarted());
        ASSERT_TRUE(fixture.deviceModel.IsPlaying());

        fixture.domainModel.SetFrequency(0);
        fixture.delegate.Run();
        EXPECT_EQ(fixture.pwm.GetFrequency(), 880U);
        EXPECT_FALSE(fixture.pwm.GetStarted());
        EXPECT_EQ(fixture.pwm.ledcStopCalls, 1U);
        EXPECT_EQ(fixture.deviceModel.GetFrequency(), 0U);
        EXPECT_FALSE(fixture.deviceModel.IsPlaying());

        fixture.delegate.Run();
        EXPECT_EQ(fixture.pwm.ledcStopCalls, 1U);
        EXPECT_FALSE(fixture.pwm.GetStarted());
    }
}

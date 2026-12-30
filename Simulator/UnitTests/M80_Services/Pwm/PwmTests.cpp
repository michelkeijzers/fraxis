// @file Pwm_Test.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/PwmService/PwmService.hpp"
#include "../../../../main/M80_Services/PwmService/IPwmService.hpp"
#include "../../../../main/M80_Services/PwmService/WindowsPwmService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M80::PwmTests
{
    class TestablePwm : public M80::PwmService::PwmService
    {
    public:
        explicit TestablePwm(M90::Assert::IAssert& assertion)
            : M80::PwmService::PwmService(assertion)
        {}

        esp_err_t ConfigTimer() override { ++configTimerCalls; return configTimerResult; }
        esp_err_t AdjustFrequency() override { ++adjustFrequencyCalls; return adjustFrequencyResult; }
        esp_err_t AdjustDutyCycle() override { ++adjustDutyCycleCalls; return adjustDutyCycleResult; }
        esp_err_t LedcStop() override { ++ledcStopCalls; return ledcStopResult; }

        int configTimerCalls = 0;
        int adjustFrequencyCalls = 0;
        int adjustDutyCycleCalls = 0;
        int ledcStopCalls = 0;
        esp_err_t configTimerResult = ESP_OK;
        esp_err_t adjustFrequencyResult = ESP_OK;
        esp_err_t adjustDutyCycleResult = ESP_OK;
        esp_err_t ledcStopResult = ESP_OK;
    };

    class PwmTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestAssert assertion;
        TestablePwm implementation{ assertion };
        M80::PwmService::IPwmService& pwm = implementation;
    };

    TEST_F(PwmTest, ConfigAndMutationsUseInterface)
    {
        EXPECT_EQ(pwm.GetPin(), 0);
        EXPECT_EQ(pwm.GetFrequency(), 0);
        EXPECT_FLOAT_EQ(pwm.GetDutyCycle(), 0.0f);
        EXPECT_FALSE(pwm.GetStarted());

        pwm.Config(18, 1000, 50.0f);
        EXPECT_EQ(pwm.GetPin(), 18);
        EXPECT_EQ(pwm.GetFrequency(), 1000);
        EXPECT_FLOAT_EQ(pwm.GetDutyCycle(), 50.0f);

        EXPECT_EQ(pwm.SetFrequency(2000), ESP_OK);
        EXPECT_EQ(pwm.GetFrequency(), 2000);
        EXPECT_EQ(implementation.adjustFrequencyCalls, 1);
        EXPECT_EQ(pwm.SetFrequency(2000), ESP_OK);
        EXPECT_EQ(implementation.adjustFrequencyCalls, 1);

        EXPECT_EQ(pwm.SetDutyCycle(75.0f), ESP_OK);
        EXPECT_FLOAT_EQ(pwm.GetDutyCycle(), 75.0f);
        EXPECT_EQ(implementation.adjustDutyCycleCalls, 1);
        EXPECT_EQ(pwm.SetDutyCycle(75.0f), ESP_OK);
        EXPECT_EQ(implementation.adjustDutyCycleCalls, 1);
    }

    TEST_F(PwmTest, StopWhenNotStartedIsNoOp)
    {
        EXPECT_EQ(pwm.Stop(), ESP_OK);
        EXPECT_EQ(implementation.ledcStopCalls, 0);
        EXPECT_FALSE(pwm.GetStarted());
    }

    TEST_F(PwmTest, ConfigDoesNotStartHardware)
    {
        pwm.Config(5, 500, 10.0f);
        EXPECT_EQ(implementation.configTimerCalls, 0);
        EXPECT_EQ(implementation.adjustFrequencyCalls, 0);
        EXPECT_EQ(implementation.adjustDutyCycleCalls, 0);
        EXPECT_EQ(implementation.ledcStopCalls, 0);
        EXPECT_FALSE(pwm.GetStarted());
    }

    TEST_F(PwmTest, StartWhenAlreadyStartedConfiguresTimerAgain)
    {
        ASSERT_EQ(pwm.Start(), ESP_OK);
        ASSERT_EQ(pwm.Start(), ESP_OK);
        EXPECT_EQ(implementation.configTimerCalls, 2);
        EXPECT_TRUE(pwm.GetStarted());
        ASSERT_EQ(pwm.Stop(), ESP_OK);
        EXPECT_EQ(implementation.ledcStopCalls, 1);
        EXPECT_FALSE(pwm.GetStarted());
    }

    TEST_F(PwmTest, StartAndStopDelegateToHardwareHooks)
    {
        EXPECT_EQ(pwm.Start(), ESP_OK);
        EXPECT_EQ(implementation.configTimerCalls, 1);
        EXPECT_TRUE(pwm.GetStarted());
        EXPECT_EQ(pwm.Stop(), ESP_OK);
        EXPECT_EQ(implementation.ledcStopCalls, 1);
        EXPECT_FALSE(pwm.GetStarted());
    }

    TEST_F(PwmTest, PropagatesHardwareConfigurationErrors)
    {
        implementation.adjustFrequencyResult = ESP_FAIL;
        EXPECT_EQ(pwm.SetFrequency(1234), ESP_FAIL);
        EXPECT_EQ(pwm.GetFrequency(), 1234U);

        implementation.adjustDutyCycleResult = ESP_FAIL;
        EXPECT_EQ(pwm.SetDutyCycle(12.5f), ESP_FAIL);
        EXPECT_FLOAT_EQ(pwm.GetDutyCycle(), 12.5f);

        implementation.configTimerResult = ESP_FAIL;
        EXPECT_EQ(pwm.Start(), ESP_FAIL);
        EXPECT_FALSE(pwm.GetStarted());

        implementation.configTimerResult = ESP_OK;
        ASSERT_EQ(pwm.Start(), ESP_OK);
        implementation.ledcStopResult = ESP_FAIL;
        EXPECT_EQ(pwm.Stop(), ESP_FAIL);
        EXPECT_TRUE(pwm.GetStarted());
        implementation.ledcStopResult = ESP_OK;
        EXPECT_EQ(pwm.Stop(), ESP_OK);
        EXPECT_FALSE(pwm.GetStarted());
    }

    TEST(WindowsPwmTest, ImplementsInterfaceAndHardwareHooks)
    {
        M90::UnitTests::TestAssert assertion;
        M80::PwmService::WindowsPwmService implementation{ assertion };
        M80::PwmService::IPwmService& pwm = implementation;

        pwm.Config(18, 1000, 25.0f);
        EXPECT_EQ(pwm.SetFrequency(2000), ESP_OK);
        EXPECT_EQ(pwm.SetDutyCycle(50.0f), ESP_OK);
        EXPECT_EQ(pwm.Start(), ESP_OK);
        EXPECT_EQ(pwm.Stop(), ESP_OK);
    }
}

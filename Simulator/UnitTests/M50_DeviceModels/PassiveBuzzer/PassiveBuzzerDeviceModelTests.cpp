// @file PassiveBuzzerDeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/PassiveBuzzer/IPassiveBuzzerDeviceModel.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include "../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"

namespace M50::PassiveBuzzerTests
{
    TEST(PassiveBuzzerDeviceModelTest, StoresFrequencyAndPlayingStateThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::PassiveBuzzer::PassiveBuzzerDeviceModel implementation{
            assertion, log, strings };
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& model = implementation;

        EXPECT_EQ(model.GetFrequency(), 0U);
        EXPECT_FALSE(model.IsPlaying());
        EXPECT_EQ(model.GetDutyCyclePercentage(), 50U);

        implementation.Initialize();
        model.SetFrequency(440);
        model.SetPlaying(true);
        model.SetDutyCyclePercentage(25);
        EXPECT_EQ(model.GetFrequency(), 440U);
        EXPECT_TRUE(model.IsPlaying());
        EXPECT_EQ(model.GetDutyCyclePercentage(), 25U);

        model.SetDutyCyclePercentage(51);
        EXPECT_FALSE(assertion.lastIsTrueCondition);

        model.SetFrequency(0);
        model.SetPlaying(false);
        model.SetDutyCyclePercentage(0);
        EXPECT_EQ(model.GetFrequency(), 0U);
        EXPECT_FALSE(model.IsPlaying());
        EXPECT_EQ(model.GetDutyCyclePercentage(), 0U);
    }

    TEST(PassiveBuzzerDeviceModelTest, RejectsStateChangesBeforeInitialization)
    {
        M90::UnitTests::TestLog log;
        M90::Assert::Assert assertion{ log };
        M90::String::StringUtilities strings{ assertion };
        M50::PassiveBuzzer::PassiveBuzzerDeviceModel implementation{
            assertion, log, strings };
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& model = implementation;

        EXPECT_DEATH(model.SetFrequency(440), ".*");
        EXPECT_DEATH(model.SetPlaying(true), ".*");
        EXPECT_DEATH(model.SetDutyCyclePercentage(25), ".*");
    }

    TEST(PassiveBuzzerDeviceModelTest, AcceptsDutyCycleUpToMaximumAfterInitialization)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::PassiveBuzzer::PassiveBuzzerDeviceModel implementation{
            assertion, log, strings };
        implementation.Initialize();

        implementation.SetDutyCyclePercentage(0);
        EXPECT_EQ(implementation.GetDutyCyclePercentage(), 0U);
        EXPECT_TRUE(assertion.lastIsTrueCondition);

        implementation.SetDutyCyclePercentage(50);
        EXPECT_EQ(implementation.GetDutyCyclePercentage(), 50U);
        EXPECT_TRUE(assertion.lastIsTrueCondition);
    }

    TEST(PassiveBuzzerDeviceModelTest, InitializeMarksInitialized)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::PassiveBuzzer::PassiveBuzzerDeviceModel implementation{
            assertion, log, strings };

        EXPECT_FALSE(implementation.IsInitialized());
        implementation.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
    }
}

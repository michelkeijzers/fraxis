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

        implementation.Initialize();
        model.SetFrequency(440);
        model.SetPlaying(true);
        EXPECT_EQ(model.GetFrequency(), 440U);
        EXPECT_TRUE(model.IsPlaying());

        model.SetFrequency(0);
        model.SetPlaying(false);
        EXPECT_EQ(model.GetFrequency(), 0U);
        EXPECT_FALSE(model.IsPlaying());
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

// @file PassiveBuzzerDeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/PassiveBuzzer/IPassiveBuzzerDeviceModel.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"

namespace M50::PassiveBuzzerTests
{
    TEST(PassiveBuzzerDeviceModelTest, StoresPinFrequencyAndPlayingStateThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::PassiveBuzzer::PassiveBuzzerDeviceModel implementation{ assertion, log, strings };
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& model = implementation;

        EXPECT_EQ(model.GetPwmPin(), 0);
        EXPECT_EQ(model.GetFrequency(), 0U);
        EXPECT_FALSE(model.IsPlaying());

        model.SetPwmPin(18);
        model.SetFrequency(440);
        model.SetPlaying(true);
        implementation.Initialize();
        EXPECT_EQ(model.GetPwmPin(), 18);
        EXPECT_EQ(model.GetFrequency(), 440U);
        EXPECT_TRUE(model.IsPlaying());

        model.SetFrequency(0);
        model.SetPlaying(false);
        EXPECT_EQ(model.GetFrequency(), 0U);
        EXPECT_FALSE(model.IsPlaying());
    }
}

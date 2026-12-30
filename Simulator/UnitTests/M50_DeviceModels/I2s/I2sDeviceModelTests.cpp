// @file I2sDeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M50_DeviceModels/DeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/I2s/I2sDeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/I2s/II2sDeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/I2s/Inmp1441/Inmp1441DeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/I2s/Inmp1441/IInmp1441DeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/I2s/Max53987a/Max53987aDeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/I2s/Max53987a/IMax53987aDeviceModel.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include "../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"

namespace M50::I2sTests
{
    TEST(I2sDeviceModelTest, StoresEveryConfigurationFieldThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2s::I2sDeviceModel implementation{ assertion, log, strings };
        M50::I2s::II2sDeviceModel& model = implementation;

        EXPECT_EQ(&implementation.GetAssert(), &assertion);
        EXPECT_EQ(&implementation.GetLog(), &log);
        EXPECT_EQ(&implementation.GetStringUtilities(), &strings);
        EXPECT_EQ(model.GetPort(), 0);
        EXPECT_EQ(model.GetBclkPin(), 0);
        EXPECT_EQ(model.GetWsPin(), 0);
        EXPECT_EQ(model.GetDinPin(), 0);
        EXPECT_EQ(model.GetDoutPin(), 0);
        EXPECT_EQ(model.GetSampleRate(), 16000U);
        EXPECT_EQ(model.GetBitsPerSample(), 16U);
        EXPECT_EQ(model.GetChannels(), 1U);

        model.SetPort(2);
        model.SetBclkPin(3);
        model.SetWsPin(4);
        model.SetDinPin(5);
        model.SetDoutPin(6);
        model.SetSampleRate(48000);
        model.SetBitsPerSample(24);
        model.SetChannels(2);
        implementation.Initialize();

        EXPECT_EQ(model.GetPort(), 2);
        EXPECT_EQ(model.GetBclkPin(), 3);
        EXPECT_EQ(model.GetWsPin(), 4);
        EXPECT_EQ(model.GetDinPin(), 5);
        EXPECT_EQ(model.GetDoutPin(), 6);
        EXPECT_EQ(model.GetSampleRate(), 48000U);
        EXPECT_EQ(model.GetBitsPerSample(), 24U);
        EXPECT_EQ(model.GetChannels(), 2U);
    }

    TEST(Inmp1441DeviceModelTest, StoresPortAndRecordingStateThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2s::Inmp1441DeviceModel implementation{ assertion, log, strings };
        M50::I2s::IInmp1441DeviceModel& model = implementation;

        EXPECT_EQ(model.GetI2sPort(), 0);
        EXPECT_FALSE(model.IsRecording());
        model.SetI2sPort(1);
        implementation.Initialize();
        EXPECT_EQ(model.GetI2sPort(), 1);
        model.SetRecording(true);
        EXPECT_TRUE(model.IsRecording());
        model.SetRecording(false);
        EXPECT_FALSE(model.IsRecording());
    }

    TEST(Max53987aDeviceModelTest, StoresI2sPortThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2s::Max53987aDeviceModel implementation{ assertion, log, strings };
        M50::I2s::IMax53987aDeviceModel& model = implementation;

        EXPECT_EQ(model.GetI2sPort(), 0);
        model.SetI2sPort(1);
        implementation.Initialize();
        EXPECT_EQ(model.GetI2sPort(), 1);
    }

    TEST(I2sDeviceModelTest, InitializeMarksInitialized)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2s::I2sDeviceModel implementation{ assertion, log, strings };

        EXPECT_FALSE(implementation.IsInitialized());
        implementation.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
    }

    TEST(Inmp1441DeviceModelTest, RejectsRecordingChangeBeforeInitialization)
    {
        M90::UnitTests::TestLog log;
        M90::Assert::Assert assertion{ log };
        M90::String::StringUtilities strings{ assertion };
        M50::I2s::Inmp1441DeviceModel implementation{ assertion, log, strings };
        M50::I2s::IInmp1441DeviceModel& model = implementation;

        EXPECT_DEATH(model.SetRecording(true), ".*");
    }

    TEST(Inmp1441DeviceModelTest, InitializeMarksInitialized)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2s::Inmp1441DeviceModel implementation{ assertion, log, strings };

        EXPECT_FALSE(implementation.IsInitialized());
        implementation.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
    }

    TEST(Max53987aDeviceModelTest, InitializeMarksInitialized)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2s::Max53987aDeviceModel implementation{ assertion, log, strings };

        EXPECT_FALSE(implementation.IsInitialized());
        implementation.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
    }
}

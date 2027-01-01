// @file PassiveBuzzerDomainModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::PassiveBuzzerTests
{
    class Fixture
    {
    public:
        Fixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            domainModel{ buzzerDeviceModel, deviceModel, assertion, log }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestPassiveBuzzerDeviceModel buzzerDeviceModel;
        M40::PassiveBuzzer::PassiveBuzzerDomainModel domainModel;
    };

    TEST(PassiveBuzzerDomainModelTest, StartsStoppedWithZeroFrequency)
    {
        Fixture fixture;

        EXPECT_FALSE(fixture.domainModel.IsPlaying());
        EXPECT_EQ(fixture.domainModel.GetFrequency(), 0U);
        EXPECT_EQ(fixture.domainModel.GetDutyCyclePercentage(), 50U);
        EXPECT_EQ(&fixture.domainModel.GetPassiveBuzzerDeviceModel(),
            &fixture.buzzerDeviceModel);
    }

    TEST(PassiveBuzzerDomainModelTest, StoresFrequency)
    {
        Fixture fixture;

        fixture.domainModel.SetFrequency(440);

        EXPECT_EQ(fixture.domainModel.GetFrequency(), 440U);
    }

    TEST(PassiveBuzzerDomainModelTest, StoresDutyCyclePercentage)
    {
        Fixture fixture;

        fixture.domainModel.SetDutyCyclePercentage(20);

        EXPECT_EQ(fixture.domainModel.GetDutyCyclePercentage(), 20U);
        EXPECT_TRUE(fixture.assertion.lastIsTrueCondition);

        fixture.domainModel.SetDutyCyclePercentage(51);
        EXPECT_FALSE(fixture.assertion.lastIsTrueCondition);
    }

    TEST(PassiveBuzzerDomainModelTest, StartAndStopUpdatePlayingState)
    {
        Fixture fixture;

        fixture.domainModel.Start();
        EXPECT_TRUE(fixture.domainModel.IsPlaying());

        fixture.domainModel.Stop();
        EXPECT_FALSE(fixture.domainModel.IsPlaying());
    }

    TEST(PassiveBuzzerDomainModelTest, AcceptsDutyCycleUpToMaximum)
    {
        Fixture fixture;

        fixture.domainModel.SetDutyCyclePercentage(0);
        EXPECT_EQ(fixture.domainModel.GetDutyCyclePercentage(), 0U);
        EXPECT_TRUE(fixture.assertion.lastIsTrueCondition);

        fixture.domainModel.SetDutyCyclePercentage(50);
        EXPECT_EQ(fixture.domainModel.GetDutyCyclePercentage(), 50U);
        EXPECT_TRUE(fixture.assertion.lastIsTrueCondition);
    }

    TEST(PassiveBuzzerDomainModelTest, KeepsSettingsWhenPlayingStateChanges)
    {
        Fixture fixture;

        fixture.domainModel.SetFrequency(880);
        fixture.domainModel.SetDutyCyclePercentage(25);
        fixture.domainModel.Start();
        fixture.domainModel.SetFrequency(440);
        EXPECT_TRUE(fixture.domainModel.IsPlaying());
        EXPECT_EQ(fixture.domainModel.GetFrequency(), 440U);

        fixture.domainModel.Stop();
        EXPECT_FALSE(fixture.domainModel.IsPlaying());
        EXPECT_EQ(fixture.domainModel.GetFrequency(), 440U);
        EXPECT_EQ(fixture.domainModel.GetDutyCyclePercentage(), 25U);
    }

    TEST(PassiveBuzzerDomainModelTest, ExposesBaseDomainModelDependencies)
    {
        Fixture fixture;

        EXPECT_EQ(&fixture.domainModel.GetDeviceModel(), &fixture.deviceModel);
        EXPECT_EQ(&fixture.domainModel.GetAssert(), &fixture.assertion);
        EXPECT_EQ(&fixture.domainModel.GetLog(), &fixture.log);
    }
}

// @file Tm1637DomainModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::Tm1637DomainModelTests
{
    class Fixture
    {
    public:
        Fixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            domainModel{ tm1637DeviceModel, deviceModel, assertion, log }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestTm1637DeviceModel tm1637DeviceModel;
        M40::SevenSegmentsDisplays::Tm1637DomainModel domainModel;
    };

    TEST(Tm1637DomainModelTest, EnableIsForwardedToDeviceModel)
    {
        Fixture fixture;

        EXPECT_FALSE(fixture.tm1637DeviceModel.enabled);
        fixture.domainModel.Enable(true);
        EXPECT_TRUE(fixture.tm1637DeviceModel.enabled);
        fixture.domainModel.Enable(false);
        EXPECT_FALSE(fixture.tm1637DeviceModel.enabled);
    }

    TEST(Tm1637DomainModelTest, SetBrightnessIsForwardedToDeviceModel)
    {
        Fixture fixture;

        fixture.domainModel.SetBrightness(7);

        EXPECT_EQ(fixture.tm1637DeviceModel.brightness, 7);
    }

    TEST(Tm1637DomainModelTest, GetTm1637DeviceModelReturnsInjectedDeviceModel)
    {
        Fixture fixture;

        EXPECT_EQ(&fixture.domainModel.GetTm1637DeviceModel(),
            &fixture.tm1637DeviceModel);
    }

    TEST(Tm1637DomainModelTest, SetValueWritesDigitsFromRightToLeastSignificantSide)
    {
        Fixture fixture;

        fixture.domainModel.SetValue(1234);

        EXPECT_EQ(fixture.tm1637DeviceModel.digits[0], 4);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[1], 3);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[2], 2);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[3], 1);
        for (uint8_t index = 4; index < 8; ++index)
        {
            EXPECT_EQ(fixture.tm1637DeviceModel.characters[index], ' ');
        }
        for (uint8_t index = 0; index < 4; ++index)
        {
            EXPECT_FALSE(fixture.tm1637DeviceModel.auxiliarySegments[index]);
        }
    }

    TEST(Tm1637DomainModelTest, SetValueOfZeroShowsSingleZeroDigit)
    {
        Fixture fixture;

        fixture.domainModel.SetValue(0);

        EXPECT_EQ(fixture.tm1637DeviceModel.digits[0], 0);
        for (uint8_t index = 1; index < 8; ++index)
        {
            EXPECT_EQ(fixture.tm1637DeviceModel.characters[index], ' ');
        }
    }

    TEST(Tm1637DomainModelTest, SetValueFillsAllDigitsForEightDigitValue)
    {
        Fixture fixture;

        fixture.domainModel.SetValue(12345678);

        EXPECT_EQ(fixture.tm1637DeviceModel.digits[0], 8);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[1], 7);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[2], 6);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[3], 5);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[4], 4);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[5], 3);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[6], 2);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[7], 1);
    }

    TEST(Tm1637DomainModelTest, SetValueRespectsNumberOfDigits)
    {
        Fixture fixture;
        fixture.tm1637DeviceModel.numberOfDigits = 4;

        fixture.domainModel.SetValue(123456);

        EXPECT_EQ(fixture.tm1637DeviceModel.digits[0], 6);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[1], 5);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[2], 4);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[3], 3);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[4], 0);
        EXPECT_EQ(fixture.tm1637DeviceModel.characters[4], ' ');
    }

    TEST(Tm1637DomainModelTest, SetTimeShowsColonAtThirdPosition)
    {
        Fixture fixture;

        fixture.domainModel.SetTime(12, 34);

        EXPECT_TRUE(fixture.tm1637DeviceModel.auxiliarySegments[2]);
        EXPECT_FALSE(fixture.tm1637DeviceModel.auxiliarySegments[0]);
        EXPECT_FALSE(fixture.tm1637DeviceModel.auxiliarySegments[1]);
        EXPECT_FALSE(fixture.tm1637DeviceModel.auxiliarySegments[3]);
    }

    TEST(Tm1637DomainModelTest, SetTimeWritesHoursAndMinutes)
    {
        Fixture fixture;

        fixture.domainModel.SetTime(12, 34);

        EXPECT_EQ(fixture.tm1637DeviceModel.digits[0], 4);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[1], 3);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[2], 2);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[3], 1);
        for (uint8_t index = 0; index < 4; ++index)
        {
            EXPECT_EQ(fixture.tm1637DeviceModel.characters[index], ' ');
        }
    }

    TEST(Tm1637DomainModelTest, SetTimeWithSingleDigitHourLeavesLeadingDigitBlank)
    {
        Fixture fixture;

        fixture.domainModel.SetTime(5, 7);

        EXPECT_EQ(fixture.tm1637DeviceModel.digits[0], 7);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[1], 0);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[2], 5);
        EXPECT_EQ(fixture.tm1637DeviceModel.digits[3], 0);
        EXPECT_EQ(fixture.tm1637DeviceModel.characters[3], ' ');
    }

    TEST(Tm1637DomainModelTest, SetValueDisablesAuxiliarySegmentsAfterSetTime)
    {
        Fixture fixture;
        fixture.domainModel.SetTime(12, 34);
        EXPECT_TRUE(fixture.tm1637DeviceModel.auxiliarySegments[2]);

        fixture.domainModel.SetValue(1234);

        for (uint8_t index = 0; index < 4; ++index)
        {
            EXPECT_FALSE(fixture.tm1637DeviceModel.auxiliarySegments[index]);
        }
    }
}

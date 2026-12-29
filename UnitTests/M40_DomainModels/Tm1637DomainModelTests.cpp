// @file Tm1637DomainModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.hpp"

namespace
{
    class Fixture
    {
    public:
        Fixture()
        :
            _domainModel(_tm1637DeviceModel, _deviceModel, _assertMock, _logMock)
        {
        }

        ut::MockDeviceModel _deviceModel;
        ut::MockAssert _assertMock;
        ut::MockLog _logMock;
        ut::MockTm1637DeviceModel _tm1637DeviceModel;
        M40::SevenSegmentsDisplays::Tm1637DomainModel _domainModel;
    };

    TEST(M40Tm1637DomainModel, EnableIsForwardedToDeviceModel)
    {
        Fixture fixture;
        CHECK(!fixture._tm1637DeviceModel._enabled);
        fixture._domainModel.Enable(true);
        CHECK(fixture._tm1637DeviceModel._enabled);
        fixture._domainModel.Enable(false);
        CHECK(!fixture._tm1637DeviceModel._enabled);
    }

    TEST(M40Tm1637DomainModel, SetBrightnessIsForwardedToDeviceModel)
    {
        Fixture fixture;
        fixture._domainModel.SetBrightness(7);
        CHECK_EQ(fixture._tm1637DeviceModel._brightness, 7);
    }

    TEST(M40Tm1637DomainModel, GetTm1637DeviceModelReturnsConstructorArgument)
    {
        Fixture fixture;
        CHECK(&fixture._domainModel.GetTm1637DeviceModel() ==
            &fixture._tm1637DeviceModel);
    }

    TEST(M40Tm1637DomainModel, SetValueWritesDigitsFromRightToLeastSignificantSide)
    {
        Fixture fixture;
        fixture._domainModel.SetValue(1234);

        CHECK_EQ(fixture._tm1637DeviceModel._digits[0], 4);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[1], 3);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[2], 2);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[3], 1);
    }

    TEST(M40Tm1637DomainModel, SetValueBlanksUnusedDigits)
    {
        Fixture fixture;
        fixture._domainModel.SetValue(1234);

        for (uint8_t index = 4; index < 8; ++index)
        {
            CHECK(fixture._tm1637DeviceModel._characters[index] == ' ');
        }
    }

    TEST(M40Tm1637DomainModel, SetValueDisablesAuxiliarySegmentsForValues)
    {
        Fixture fixture;
        fixture._domainModel.SetValue(1234);

        for (uint8_t index = 0; index < 4; ++index)
        {
            CHECK(!fixture._tm1637DeviceModel._auxiliarySegments[index]);
        }
    }

    TEST(M40Tm1637DomainModel, SetValueOfZeroShowsSingleZeroDigit)
    {
        Fixture fixture;
        fixture._domainModel.SetValue(0);

        CHECK_EQ(fixture._tm1637DeviceModel._digits[0], 0);
        for (uint8_t index = 1; index < 8; ++index)
        {
            CHECK(fixture._tm1637DeviceModel._characters[index] == ' ');
        }
    }

    TEST(M40Tm1637DomainModel, SetValueFillsAllDigitsForEightDigitValue)
    {
        Fixture fixture;
        fixture._domainModel.SetValue(12345678);

        CHECK_EQ(fixture._tm1637DeviceModel._digits[0], 8);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[1], 7);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[2], 6);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[3], 5);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[4], 4);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[5], 3);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[6], 2);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[7], 1);
    }

    TEST(M40Tm1637DomainModel, SetTimeShowsColonAtThirdPosition)
    {
        Fixture fixture;
        fixture._domainModel.SetTime(12, 34);

        CHECK(fixture._tm1637DeviceModel._auxiliarySegments[2]);
        CHECK(!fixture._tm1637DeviceModel._auxiliarySegments[0]);
        CHECK(!fixture._tm1637DeviceModel._auxiliarySegments[1]);
        CHECK(!fixture._tm1637DeviceModel._auxiliarySegments[3]);
    }

    TEST(M40Tm1637DomainModel, SetTimeWritesHoursAndMinutes)
    {
        Fixture fixture;
        fixture._domainModel.SetTime(12, 34);

        CHECK_EQ(fixture._tm1637DeviceModel._digits[0], 4);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[1], 3);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[2], 2);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[3], 1);
    }

    TEST(M40Tm1637DomainModel, SetTimeWithSingleDigitHourLeavesLeadingDigitBlank)
    {
        Fixture fixture;
        fixture._domainModel.SetTime(5, 7);

        CHECK_EQ(fixture._tm1637DeviceModel._digits[0], 7);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[1], 0);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[2], 5);
        CHECK_EQ(fixture._tm1637DeviceModel._digits[3], 0);
        CHECK(fixture._tm1637DeviceModel._characters[3] == ' ');
    }
}

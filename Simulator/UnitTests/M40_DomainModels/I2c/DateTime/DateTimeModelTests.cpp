// @file DateTimeModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M40_DomainModels/I2c/DateTime/DateTimeDomainModel.hpp"
#include "../../../../../main/M40_DomainModels/I2c/DateTime/IDateTimeDomainModel.hpp"
#include "../../../../../main/M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../../../../../main/M50_DeviceModels/I2c/Ds3231/IDs3231DeviceModel.hpp"
#include "../../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"

namespace M40::DateTimeTests
{
    class TestDs3231DeviceModel : public M50::I2c::IDs3231DeviceModel
    {
    public:
        uint8_t GetI2cAddress() const override { return i2cAddress; }
        M30::Types::DateTimeStamp GetDateTime() override { return dateTime; }
        void SetDateTime(const M30::Types::DateTimeStamp value) override { dateTime = value; }
        float GetTemperature() override { return temperature; }

        uint8_t i2cAddress = 0;
        M30::Types::DateTimeStamp dateTime{};
        float temperature = 0.0f;
    };

    class Fixture
    {
    public:
        Fixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            model{ deviceModel, ds3231DeviceModel, assertion, log }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M50::I2c::Ds3231DeviceModel deviceModel;
        TestDs3231DeviceModel ds3231DeviceModel;
        M40::I2c::DateTimeDomainModel model;
    };

    TEST(DateTimeModelTest, ExposesInjectedDependencies)
    {
        Fixture fixture;

        EXPECT_EQ(&fixture.model.GetDeviceModel(), &fixture.deviceModel);
        EXPECT_EQ(&fixture.model.GetAssert(), &fixture.assertion);
        EXPECT_EQ(&fixture.model.GetLog(), &fixture.log);
        EXPECT_EQ(&fixture.model.GetDs3231DeviceModel(), &fixture.ds3231DeviceModel);
    }

    TEST(DateTimeModelTest, StartsWithZeroDateTimeAndTemperature)
    {
        Fixture fixture;

        const auto dateTime = fixture.model.GetDateTime();
        EXPECT_EQ(dateTime.year, 0);
        EXPECT_EQ(dateTime.month, 0);
        EXPECT_EQ(dateTime.day, 0);
        EXPECT_EQ(dateTime.hour, 0);
        EXPECT_EQ(dateTime.minute, 0);
        EXPECT_EQ(dateTime.second, 0);
        EXPECT_EQ(dateTime.dayOfWeek, 0);
        EXPECT_FLOAT_EQ(fixture.model.GetTemperature(), 0.0f);
    }

    TEST(DateTimeModelTest, MapsDateTimeAndTemperatureToDs3231DeviceModel)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Ds3231DeviceModel deviceModel{ assertion, log, strings };
        TestDs3231DeviceModel ds3231DeviceModel;
        M40::I2c::DateTimeDomainModel model{
            deviceModel, ds3231DeviceModel, assertion, log };

        const M30::Types::DateTimeStamp expected{ 2026, 6, 17, 14, 35, 42, 3 };
        model.SetDateTime(expected);

        EXPECT_EQ(&model.GetDs3231DeviceModel(), &ds3231DeviceModel);
        EXPECT_EQ(ds3231DeviceModel.dateTime.year, expected.year);
        EXPECT_EQ(ds3231DeviceModel.dateTime.month, expected.month);
        EXPECT_EQ(ds3231DeviceModel.dateTime.day, expected.day);
        EXPECT_EQ(ds3231DeviceModel.dateTime.hour, expected.hour);
        EXPECT_EQ(ds3231DeviceModel.dateTime.minute, expected.minute);
        EXPECT_EQ(ds3231DeviceModel.dateTime.second, expected.second);
        EXPECT_EQ(ds3231DeviceModel.dateTime.dayOfWeek, expected.dayOfWeek);

        ds3231DeviceModel.dateTime = { 2025, 12, 31, 23, 59, 58, 4 };
        ds3231DeviceModel.temperature = 24.5f;
        const auto actual = model.GetDateTime();
        EXPECT_EQ(actual.year, 2025);
        EXPECT_EQ(actual.month, 12);
        EXPECT_EQ(actual.day, 31);
        EXPECT_EQ(actual.hour, 23);
        EXPECT_EQ(actual.minute, 59);
        EXPECT_EQ(actual.second, 58);
        EXPECT_EQ(actual.dayOfWeek, 4);
        EXPECT_FLOAT_EQ(model.GetTemperature(), 24.5f);
    }

    TEST(DateTimeModelTest, IsUsableThroughDateTimeInterface)
    {
        Fixture fixture;
        M40::I2c::IDateTimeDomainModel& model = fixture.model;

        const M30::Types::DateTimeStamp expected{ 2026, 1, 2, 3, 4, 5, 6 };
        model.SetDateTime(expected);
        fixture.ds3231DeviceModel.temperature = 21.25f;

        EXPECT_EQ(&model.GetDs3231DeviceModel(), &fixture.ds3231DeviceModel);
        const auto actual = model.GetDateTime();
        EXPECT_EQ(actual.year, expected.year);
        EXPECT_EQ(actual.month, expected.month);
        EXPECT_EQ(actual.day, expected.day);
        EXPECT_EQ(actual.hour, expected.hour);
        EXPECT_EQ(actual.minute, expected.minute);
        EXPECT_EQ(actual.second, expected.second);
        EXPECT_EQ(actual.dayOfWeek, expected.dayOfWeek);
        EXPECT_FLOAT_EQ(model.GetTemperature(), 21.25f);
    }
}

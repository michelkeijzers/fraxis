// @file DateTimeModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M40_DomainModels/I2c/DateTime/DateTimeModel.hpp"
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
        void SetI2cAddress(uint8_t value) override { i2cAddress = value; }
        DateTime GetDateTime() const override { return dateTime; }
        void SetDateTime(const DateTime& value) override { dateTime = value; }
        float GetTemperature() const override { return temperature; }

        uint8_t i2cAddress = 0;
        DateTime dateTime{};
        float temperature = 0.0f;
    };

    TEST(DateTimeModelTest, MapsDateTimeAndTemperatureToDs3231DeviceModel)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Ds3231DeviceModel deviceModel{ assertion, log, strings };
        TestDs3231DeviceModel ds3231DeviceModel;
        M40::I2c::DateTimeModel model{ ds3231DeviceModel, deviceModel, assertion, log };

        const M40::I2c::DateTimeModel::DateTime expected{ 2026, 6, 17, 14, 35, 42, 3 };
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
}

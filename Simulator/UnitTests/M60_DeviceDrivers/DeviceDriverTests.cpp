// @file TestDeviceDriver.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "gtest/gtest.h"
#include "../../../main/M60_DeviceDrivers/DeviceDriver.hpp"
#include "../../../main/M50_DeviceModels/IDeviceModel.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M90_Utilities/TestDoubles.hpp"

namespace M60::Tests
{
    class MockDeviceModel : public M50::IDeviceModel
    {
    public:
        void Initialize() override { MarkInitialized(); }
    };

    class TestableDeviceDriver : public M60::DeviceDriver
    {
    public:
        TestableDeviceDriver(
            M50::IDeviceModel& deviceModel,
            M90::Assert::IAssert& assertion,
            M90::String::IStringUtilities& utilities)
        : M60::DeviceDriver(deviceModel, assertion, utilities)
        {}

        void Initialize() override { MarkInitialized(); }
    };

    TEST(DeviceDriverTest, ImplementsDeviceDriverContract)
    {
        MockDeviceModel deviceModel;
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities utilities{ assertion };
        TestableDeviceDriver implementation{ deviceModel, assertion, utilities };
        M60::IDeviceDriver& driver = implementation;

        EXPECT_FALSE(driver.IsInitialized());
        EXPECT_EQ(&driver.GetDeviceModel(), &deviceModel);
        EXPECT_EQ(&driver.GetAssert(), &assertion);
        EXPECT_EQ(&driver.GetStringUtilities(), &utilities);
        driver.Initialize();
        EXPECT_TRUE(driver.IsInitialized());
    }
}

// @file TestDeviceDriver.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "gtest/gtest.h"
#include "../../../main/M60_DeviceDrivers/DeviceDriver.hpp"
#include "../../../main/M50_DeviceModels/IDeviceModel.hpp"
#include "../M90_Utilities/TestDoubles.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"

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
        TestableDeviceDriver(M90::Assert::IAssert& assertion, M90::String::IStringUtilities& utilities)
            : M60::DeviceDriver(assertion, utilities)
        {}

        void Initialize() override { MarkInitialized(); }
    };

    TEST(DeviceDriverTest, ImplementsDeviceDriverContract)
    {
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities utilities{ assertion };
        TestableDeviceDriver implementation{ assertion, utilities };
        M60::IDeviceDriver& driver = implementation;
        MockDeviceModel model;

        EXPECT_FALSE(driver.IsInitialized());
        driver.SetDeviceModel(model);
        EXPECT_EQ(&driver.GetDeviceModel(), &model);
        EXPECT_EQ(&driver.GetAssert(), &assertion);
        EXPECT_EQ(&driver.GetStringUtilities(), &utilities);
        driver.Initialize();
        EXPECT_TRUE(driver.IsInitialized());
    }
}
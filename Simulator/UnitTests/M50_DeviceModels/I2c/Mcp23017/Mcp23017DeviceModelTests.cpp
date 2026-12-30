// @file Mcp23017DeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../../main/M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../../../../main/M50_DeviceModels/I2c/Mcp23017/IMcp23017DeviceModel.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include <list>

namespace M50::Mcp23017Tests
{
    TEST(Mcp23017DeviceModelTest, BuildsInputMaskAndInitializesInputLevelsHigh)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        std::list<uint8_t> inputs{ 0, 7, 8, 15 };
        M50::I2c::Mcp23017DeviceModel implementation{
            0x20, inputs, assertion, log, strings };
        M50::I2c::IMcp23017DeviceModel& model = implementation;

        implementation.Initialize();

        EXPECT_EQ(model.GetI2cAddress(), 0x20);
        EXPECT_EQ(model.GetInputPinsMask(), 0x8181);
        EXPECT_EQ(model.GetGpioStates(), 0x8181);
        EXPECT_TRUE(model.GetInputBit(0));
        EXPECT_TRUE(model.GetInputBit(7));
        EXPECT_TRUE(model.GetInputBit(8));
        EXPECT_TRUE(model.GetInputBit(15));
    }

    TEST(Mcp23017DeviceModelTest, ReportsUpdatedInputStateForConfiguredInputPins)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        std::list<uint8_t> inputs{ 3 };
        M50::I2c::Mcp23017DeviceModel implementation{
            0x20, inputs, assertion, log, strings };
        M50::I2c::IMcp23017DeviceModel& model = implementation;

        implementation.Initialize();
        EXPECT_EQ(model.GetInputPinsMask(), 1U << 3);
        EXPECT_TRUE(model.GetInputBit(3));

        model.SetGpioStates(1U << 3);
        EXPECT_TRUE(model.GetInputBit(3));
        model.SetGpioStates(0);
        EXPECT_FALSE(model.GetInputBit(3));
    }

    TEST(Mcp23017DeviceModelTest, MarksOnlyChangedOutputBitsDirty)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        std::list<uint8_t> inputs{ 1, 9 };
        M50::I2c::Mcp23017DeviceModel implementation{
            0x20, inputs, assertion, log, strings };
        M50::I2c::IMcp23017DeviceModel& model = implementation;
        implementation.Initialize();

        EXPECT_FALSE(implementation.IsDirty());
        model.SetOutputBit(0, false);
        EXPECT_FALSE(implementation.IsDirty());
        model.SetOutputBit(0, true);
        EXPECT_TRUE(implementation.IsDirty());
        EXPECT_EQ(model.GetGpioStates(), 0x0203);
        implementation.ClearDirty();
        model.SetOutputBit(0, false);
        EXPECT_TRUE(implementation.IsDirty());
        EXPECT_EQ(model.GetGpioStates(), 0x0202);
    }

    TEST(Mcp23017DeviceModelTest, RejectsReadingOutputAndWritingInputPins)
    {
        M90::UnitTests::TestLog log;
        M90::Assert::Assert assertion{ log };
        M90::String::StringUtilities strings{ assertion };
        std::list<uint8_t> inputs{ 2 };
        M50::I2c::Mcp23017DeviceModel model{
            0x20, inputs, assertion, log, strings };
        model.Initialize();

        EXPECT_DEATH((void)model.GetInputBit(1), ".*");
        EXPECT_DEATH(model.SetOutputBit(2, true), ".*");
    }

    TEST(Mcp23017DeviceModelTest, RejectsAccessBeforeInitialization)
    {
        M90::UnitTests::TestLog log;
        M90::Assert::Assert assertion{ log };
        M90::String::StringUtilities strings{ assertion };
        std::list<uint8_t> inputs{ 2 };
        M50::I2c::Mcp23017DeviceModel model{
            0x20, inputs, assertion, log, strings };

        EXPECT_DEATH((void)model.GetInputBit(2), ".*");
        EXPECT_DEATH(model.SetOutputBit(0, true), ".*");
        EXPECT_DEATH(model.SetGpioStates(1), ".*");
    }
}

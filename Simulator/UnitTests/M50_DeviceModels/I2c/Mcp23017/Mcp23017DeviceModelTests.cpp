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
        M50::I2c::Mcp23017DeviceModel implementation{ assertion, log, strings };
        M50::I2c::IMcp23017DeviceModel& model = implementation;
        std::list<uint8_t> inputs{ 0, 7, 8, 15 };

        model.SetI2cAddress(0x20);
        model.SetInputBits(inputs);
        implementation.Initialize();

        EXPECT_EQ(model.GetI2cAddress(), 0x20);
        EXPECT_EQ(model.GetInputPinsMask(), 0x8181);
        EXPECT_EQ(model.GetGpioStates(), 0x8181);
        EXPECT_TRUE(model.GetInputBit(0));
        EXPECT_TRUE(model.GetInputBit(7));
        EXPECT_TRUE(model.GetInputBit(8));
        EXPECT_TRUE(model.GetInputBit(15));
    }

    TEST(Mcp23017DeviceModelTest, ReplacesInputMaskAndReportsUpdatedInputState)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Mcp23017DeviceModel implementation{ assertion, log, strings };
        M50::I2c::IMcp23017DeviceModel& model = implementation;
        std::list<uint8_t> firstInputs{ 2, 10 };
        std::list<uint8_t> replacementInputs{ 3 };

        model.SetInputBits(firstInputs);
        model.SetInputBits(replacementInputs);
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
        M50::I2c::Mcp23017DeviceModel implementation{ assertion, log, strings };
        M50::I2c::IMcp23017DeviceModel& model = implementation;
        std::list<uint8_t> inputs{ 1, 9 };
        model.SetInputBits(inputs);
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
        M50::I2c::Mcp23017DeviceModel model{ assertion, log, strings };
        std::list<uint8_t> inputs{ 2 };
        model.SetInputBits(inputs);
        model.Initialize();

        EXPECT_DEATH((void)model.GetInputBit(1), ".*");
        EXPECT_DEATH(model.SetOutputBit(2, true), ".*");
    }
}

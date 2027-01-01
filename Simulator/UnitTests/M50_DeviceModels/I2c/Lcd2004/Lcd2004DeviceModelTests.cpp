// @file Lcd2004DeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../../../../main/M50_DeviceModels/I2c/Lcd2004/ILcd2004DeviceModel.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include "../../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../../main/M90_Utilities/Container/ContainerUtilities.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include <array>
#include <string>

namespace M50::Lcd2004Tests
{
    TEST(Lcd2004DeviceModelTest, TracksI2cAddressAndLineDirtyState)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::Container::ContainerUtilities containers;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Lcd2004DeviceModel implementation{
            0x27, assertion, log, containers, strings };
        M50::I2c::ILcd2004DeviceModel& model = implementation;

        EXPECT_EQ(model.GetI2cAddress(), 0x27);
        implementation.Initialize();
        EXPECT_EQ(model.GetI2cAddress(), 0x27);
        EXPECT_EQ(model.GetDirtyLineNumber(), -1);
        EXPECT_EQ(std::string(model.GetLine(0)), std::string(20, ' '));
        EXPECT_EQ(std::string(model.GetPreviousLine(0)), std::string(20, ' '));

        model.SetLine(0, std::string(20, ' '));
        EXPECT_EQ(model.GetDirtyLineNumber(), -1);

        model.SetLine(2, "short");
        EXPECT_NE(model.GetDirtyLineNumber(), -1);
        EXPECT_EQ(model.GetDirtyLineNumber(), 2);
        EXPECT_EQ(std::string(model.GetLine(2)), "short");
        model.UpdateLine(2);
        EXPECT_EQ(std::string(model.GetPreviousLine(2)), "short");
        EXPECT_EQ(model.GetDirtyLineNumber(), -1);
    }

    TEST(Lcd2004DeviceModelTest, SelectsPerCharacterAndFullLineStrategies)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::Container::ContainerUtilities containers;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Lcd2004DeviceModel implementation{
            0x27, assertion, log, containers, strings };
        M50::I2c::ILcd2004DeviceModel& model = implementation;
        implementation.Initialize();

        model.SetLine(0, std::string(20, 'A'));
        EXPECT_EQ(model.GetDirtyLineNumber(), 0);
        EXPECT_FALSE(model.PerCharacterStrategy(0));
        model.UpdateLine(0);
        EXPECT_TRUE(model.PerCharacterStrategy(0));

        std::string changed = std::string(20, 'A');
        changed[3] = 'B';
        changed[14] = 'C';
        model.SetLine(0, changed);
        EXPECT_TRUE(model.PerCharacterStrategy(0));
        model.UpdateLine(0);
        EXPECT_EQ(std::string(model.GetPreviousLine(0)), changed);
    }

    TEST(Lcd2004DeviceModelTest, TracksCustomAndPredefinedCharacterDirtyFlags)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::Container::ContainerUtilities containers;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Lcd2004DeviceModel implementation{
            0x27, assertion, log, containers, strings };
        M50::I2c::ILcd2004DeviceModel& model = implementation;
        implementation.Initialize();

        for (uint8_t slot = 0; slot < 8; ++slot)
        {
            EXPECT_FALSE(model.IsCharacterDirty(slot));
        }
        model.SetPredefinedCharacterIndex(2, 1);
        EXPECT_TRUE(model.IsPredefinedCharacter(2));
        EXPECT_EQ(model.GetPredefinedCharacterIndex(2), 1);
        EXPECT_TRUE(model.IsCharacterDirty(2));
        model.ClearCharacterDirty(2);
        EXPECT_FALSE(model.IsCharacterDirty(2));

        const std::array<uint8_t, 8> glyph{ 1, 2, 3, 4, 5, 6, 7, 8 };
        model.SetCustomCharacterData(4, glyph);
        EXPECT_FALSE(model.IsPredefinedCharacter(4));
        EXPECT_TRUE(model.IsCharacterDirty(4));
        EXPECT_EQ(model.GetCustomCharacterData(4, 0), 1);
        EXPECT_EQ(model.GetCustomCharacterData(4, 7), 8);
        model.ClearCharacterDirty(4);
        EXPECT_FALSE(model.IsCharacterDirty(4));

        EXPECT_FALSE(model.IsCursorDirty());
        model.ClearCursorDirty();
        EXPECT_FALSE(model.IsCursorDirty());
    }

    TEST(Lcd2004DeviceModelTest, SelectsStrategyAtTheSeventeenCharacterBoundary)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::Container::ContainerUtilities containers;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Lcd2004DeviceModel implementation{
            0x27, assertion, log, containers, strings };
        M50::I2c::ILcd2004DeviceModel& model = implementation;
        implementation.Initialize();

        std::string sixteenDifferences(20, ' ');
        for (size_t index = 0; index < 16; ++index)
        {
            sixteenDifferences[index] = 'A';
        }
        model.SetLine(0, sixteenDifferences);
        EXPECT_TRUE(model.PerCharacterStrategy(0));

        std::string seventeenDifferences = sixteenDifferences;
        seventeenDifferences[16] = 'A';
        model.SetLine(0, seventeenDifferences);
        EXPECT_FALSE(model.PerCharacterStrategy(0));
    }

    TEST(Lcd2004DeviceModelTest, RejectsStateChangesBeforeInitialization)
    {
        M90::UnitTests::TestLog log;
        M90::Assert::Assert assertion{ log };
        M90::Container::ContainerUtilities containers;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Lcd2004DeviceModel implementation{
            0x27, assertion, log, containers, strings };
        M50::I2c::ILcd2004DeviceModel& model = implementation;
        const std::array<uint8_t, 8> glyph{ 1, 2, 3, 4, 5, 6, 7, 8 };

        EXPECT_DEATH(model.SetPredefinedCharacterIndex(0, 1), ".*");
        EXPECT_DEATH(model.SetCustomCharacterData(0, glyph), ".*");
        EXPECT_DEATH(model.ClearCharacterDirty(0), ".*");
        EXPECT_DEATH(model.ClearCursorDirty(), ".*");
        EXPECT_DEATH(model.ClearScreen(), ".*");
        EXPECT_DEATH(model.ReturnHome(), ".*");
        EXPECT_DEATH(model.SetDisplayEnabled(false), ".*");
        EXPECT_DEATH(model.SetBacklightEnabled(false), ".*");
        EXPECT_DEATH(model.SetCursorPosition(0, 0), ".*");
        EXPECT_DEATH(model.SetCursorEnabled(true), ".*");
        EXPECT_DEATH(model.ClearClearScreenDirty(), ".*");
        EXPECT_DEATH(model.ClearReturnHomeDirty(), ".*");
        EXPECT_DEATH(model.ClearDisplayEnabledDirty(), ".*");
        EXPECT_DEATH(model.ClearBacklightEnabledDirty(), ".*");
        EXPECT_DEATH(model.ClearCursorPositionDirty(), ".*");
        EXPECT_DEATH(model.ClearCursorEnabledDirty(), ".*");
    }

    TEST(Lcd2004DeviceModelTest, TracksMultipleDirtyLinesUntilEachIsUpdated)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::Container::ContainerUtilities containers;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Lcd2004DeviceModel implementation{
            0x27, assertion, log, containers, strings };
        M50::I2c::ILcd2004DeviceModel& model = implementation;
        implementation.Initialize();

        std::string lineOne = std::string(20, ' ');
        lineOne[0] = '1';
        std::string lineThree = std::string(20, ' ');
        lineThree[0] = '3';

        model.SetLine(1, lineOne);
        EXPECT_EQ(model.GetDirtyLineNumber(), 1);
        EXPECT_TRUE(implementation.IsDirty());

        model.SetLine(3, lineThree);
        EXPECT_EQ(model.GetDirtyLineNumber(), 1);
        model.UpdateLine(1);
        EXPECT_EQ(model.GetDirtyLineNumber(), 3);
        EXPECT_TRUE(implementation.IsDirty());

        model.UpdateLine(3);
        EXPECT_EQ(model.GetDirtyLineNumber(), -1);
        EXPECT_FALSE(implementation.IsDirty());
    }

    TEST(Lcd2004DeviceModelTest, TracksBasicControlStateAndDirtyFlags)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::Container::ContainerUtilities containers;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Lcd2004DeviceModel implementation{
            0x27, assertion, log, containers, strings };
        M50::I2c::ILcd2004DeviceModel& model = implementation;
        implementation.Initialize();

        EXPECT_TRUE(model.IsDisplayEnabled());
        EXPECT_TRUE(model.IsBacklightEnabled());
        EXPECT_EQ(model.GetCursorRow(), 0);
        EXPECT_EQ(model.GetCursorColumn(), 0);
        EXPECT_FALSE(model.IsCursorEnabled());
        EXPECT_FALSE(implementation.IsDirty());
        EXPECT_FALSE(model.IsClearScreenDirty());
        EXPECT_FALSE(model.IsReturnHomeDirty());
        EXPECT_FALSE(model.IsDisplayEnabledDirty());
        EXPECT_FALSE(model.IsBacklightEnabledDirty());
        EXPECT_FALSE(model.IsCursorPositionDirty());
        EXPECT_FALSE(model.IsCursorEnabledDirty());

        model.SetLine(0, std::string(20, 'A'));
        EXPECT_TRUE(implementation.IsDirty());
        model.ClearScreen();
        EXPECT_EQ(std::string(model.GetLine(0)), std::string(20, ' '));
        EXPECT_EQ(std::string(model.GetPreviousLine(0)), std::string(20, ' '));
        EXPECT_EQ(model.GetDirtyLineNumber(), -1);
        EXPECT_EQ(model.GetCursorRow(), 0);
        EXPECT_EQ(model.GetCursorColumn(), 0);
        EXPECT_TRUE(model.IsClearScreenDirty());
        EXPECT_TRUE(implementation.IsDirty());
        model.ClearClearScreenDirty();
        EXPECT_FALSE(model.IsClearScreenDirty());
        EXPECT_FALSE(implementation.IsDirty());

        model.SetDisplayEnabled(false);
        EXPECT_FALSE(model.IsDisplayEnabled());
        EXPECT_TRUE(model.IsDisplayEnabledDirty());
        model.ClearDisplayEnabledDirty();
        EXPECT_FALSE(model.IsDisplayEnabledDirty());
        EXPECT_FALSE(implementation.IsDirty());
        model.SetDisplayEnabled(false);
        EXPECT_FALSE(model.IsDisplayEnabledDirty());

        model.SetBacklightEnabled(false);
        EXPECT_FALSE(model.IsBacklightEnabled());
        EXPECT_TRUE(model.IsBacklightEnabledDirty());
        model.ClearBacklightEnabledDirty();
        EXPECT_FALSE(model.IsBacklightEnabledDirty());
        EXPECT_FALSE(implementation.IsDirty());
        model.SetBacklightEnabled(false);
        EXPECT_FALSE(model.IsBacklightEnabledDirty());

        model.SetCursorEnabled(true);
        EXPECT_TRUE(model.IsCursorEnabled());
        EXPECT_TRUE(model.IsCursorEnabledDirty());
        EXPECT_TRUE(model.IsCursorDirty());
        model.ClearCursorEnabledDirty();
        EXPECT_FALSE(model.IsCursorEnabledDirty());
        EXPECT_FALSE(model.IsCursorDirty());
        EXPECT_FALSE(implementation.IsDirty());

        model.SetCursorPosition(2, 7);
        EXPECT_EQ(model.GetCursorRow(), 2);
        EXPECT_EQ(model.GetCursorColumn(), 7);
        EXPECT_TRUE(model.IsCursorPositionDirty());
        EXPECT_TRUE(model.IsCursorDirty());
        EXPECT_TRUE(implementation.IsDirty());
        model.ClearCursorPositionDirty();
        EXPECT_FALSE(model.IsCursorPositionDirty());
        EXPECT_FALSE(model.IsCursorDirty());
        EXPECT_FALSE(implementation.IsDirty());

        model.SetCursorPosition(2, 7);
        EXPECT_TRUE(model.IsCursorPositionDirty());
        model.ClearCursorDirty();
        EXPECT_FALSE(model.IsCursorDirty());
        EXPECT_FALSE(implementation.IsDirty());

        model.SetCursorPosition(1, 1);
        model.ReturnHome();
        EXPECT_EQ(model.GetCursorRow(), 0);
        EXPECT_EQ(model.GetCursorColumn(), 0);
        EXPECT_FALSE(model.IsCursorPositionDirty());
        EXPECT_TRUE(model.IsReturnHomeDirty());
        model.ClearReturnHomeDirty();
        EXPECT_FALSE(model.IsReturnHomeDirty());
        EXPECT_FALSE(implementation.IsDirty());

        model.SetLine(0, std::string(20, 'A'));
        model.ReturnHome();
        model.ClearScreen();
        EXPECT_FALSE(model.IsReturnHomeDirty());
        EXPECT_EQ(std::string(model.GetLine(0)), std::string(20, ' '));
        EXPECT_TRUE(model.IsClearScreenDirty());
        model.ClearClearScreenDirty();
        EXPECT_FALSE(implementation.IsDirty());
    }
}

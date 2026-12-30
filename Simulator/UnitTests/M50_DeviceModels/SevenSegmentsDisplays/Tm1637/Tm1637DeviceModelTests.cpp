// @file Tm1637DeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../../main/M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../../../../main/M50_DeviceModels/SevenSegmentsDisplays/Tm1637/ITm1637DeviceModel.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include <array>
#include <utility>

namespace M50::Tm1637Tests
{
    class Tm1637DeviceModelTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestLog log;
        M90::Assert::Assert assertion{ log };
        M90::String::StringUtilities strings{ assertion };
        M50::SevenSegmentsDisplays::Tm1637DeviceModel implementation{
            0, assertion, log, strings };
        M50::SevenSegmentsDisplays::ITm1637DeviceModel& model = implementation;
    };

    TEST_F(Tm1637DeviceModelTest, ValidatesDigitCountAndInitializesFourOrSixDigits)
    {
        EXPECT_TRUE(model.IsEnabled());
        EXPECT_EQ(model.GetBrightness(), 0);
        EXPECT_EQ(model.GetNumberOfDigits(), 0);
        EXPECT_DEATH(implementation.Initialize(), ".*");
        model.SetNumberOfDigits(4);
        EXPECT_EQ(model.GetNumberOfDigits(), 4);
        implementation.Initialize();
        EXPECT_NO_FATAL_FAILURE(model.SetNumberOfDigits(6));
        EXPECT_EQ(model.GetNumberOfDigits(), 6);
    }

    TEST_F(Tm1637DeviceModelTest, TracksBrightnessEnableAndDirtyCharacters)
    {
        model.SetNumberOfDigits(4);
        implementation.Initialize();
        EXPECT_FALSE(model.IsCharacterDirty(0));
        model.SetBrightness(7);
        EXPECT_EQ(model.GetBrightness(), 7);
        EXPECT_TRUE(implementation.IsDirty());
        implementation.ClearDirty();
        EXPECT_FALSE(implementation.IsDirty());

        model.Enable(false);
        EXPECT_FALSE(model.IsEnabled());
        EXPECT_TRUE(implementation.IsDirty());
        model.Enable(true);
        EXPECT_TRUE(model.IsEnabled());

        model.SetCharacter(0, 'A');
        EXPECT_TRUE(model.IsCharacterDirty(0));
        EXPECT_EQ(model.GetCharacter(0), 'A');
        model.ClearDirty();
        EXPECT_FALSE(model.IsCharacterDirty(0));
        model.SetCharacter(0, 'A');
        EXPECT_FALSE(model.IsCharacterDirty(0));
    }

    TEST_F(Tm1637DeviceModelTest, ConvertsDigitsAndAuxiliarySegmentsToActiveLowPatterns)
    {
        model.SetNumberOfDigits(4);
        implementation.Initialize();
        for (uint8_t digit = 0; digit < 10; ++digit)
        {
            model.SetDigit(0, digit);
            EXPECT_EQ(model.GetDigit(0), digit);
            EXPECT_EQ(model.GetCharacter(0), static_cast<char>('0' + digit));
            EXPECT_TRUE(model.IsCharacterDirty(0));
            model.ClearDirty();
        }

        model.SetCharacter(1, ' ');
        EXPECT_EQ(model.GetSegmentsValue(1), 0xFF);
        model.SetCharacter(1, 'A');
        EXPECT_EQ(model.GetSegmentsValue(1), 0x88);
        model.SetAuxiliarySegment(1, true);
        EXPECT_TRUE(model.GetAuxiliarySegment(1));
        EXPECT_EQ(model.GetSegmentsValue(1), 0x08);
        EXPECT_TRUE(model.IsCharacterDirty(1));
        model.SetAuxiliarySegment(1, true);
        EXPECT_TRUE(model.IsCharacterDirty(1));
        model.SetAuxiliarySegment(1, false);
        EXPECT_FALSE(model.GetAuxiliarySegment(1));
        EXPECT_EQ(model.GetSegmentsValue(1), 0x88);
    }

    TEST_F(Tm1637DeviceModelTest, MapsPunctuationAndSpecialDegreeSymbol)
    {
        model.SetNumberOfDigits(4);
        implementation.Initialize();
        const std::array<std::pair<char, uint8_t>, 7> symbols{{
            { '-', 0xBF }, { '_', 0xF0 }, { '=', 0xB1 }, { '\'', 0xFB },
            { ',', 0xFD }, { '.', 0xFF }, { ':', 0xFF }
        }};
        for (const auto& [symbol, expected] : symbols)
        {
            model.SetCharacter(0, symbol);
            EXPECT_EQ(model.GetSegmentsValue(0), expected);
        }
        model.SetCharacter(0, static_cast<char>(M50::SevenSegmentsDisplays::ITm1637DeviceModel::ESymbol::Degrees));
        EXPECT_EQ(model.GetSegmentsValue(0), 0x8C);
    }

    TEST_F(Tm1637DeviceModelTest, RejectsInvalidBrightnessDigitCountsAndDigitValues)
    {
        EXPECT_DEATH(model.SetBrightness(8), ".*");
        EXPECT_DEATH(model.SetNumberOfDigits(5), ".*");
        model.SetNumberOfDigits(4);
        implementation.Initialize();
        EXPECT_DEATH(model.SetDigit(0, 10), ".*");
        EXPECT_DEATH((void)model.GetDigit(4), ".*");
    }

    TEST_F(Tm1637DeviceModelTest, RejectsBrightnessAndEnableBeforeInitialization)
    {
        EXPECT_DEATH(model.SetBrightness(1), ".*");
        EXPECT_DEATH(model.Enable(false), ".*");
    }

    TEST_F(Tm1637DeviceModelTest, SupportsSixDigitsAndIgnoresUnchangedAuxiliarySegmentState)
    {
        model.SetNumberOfDigits(6);
        implementation.Initialize();
        EXPECT_EQ(model.GetNumberOfDigits(), 6);

        model.SetCharacter(5, '8');
        EXPECT_EQ(model.GetSegmentsValue(5), 0x80);
        model.ClearDirty();
        EXPECT_FALSE(model.IsCharacterDirty(5));
        EXPECT_FALSE(implementation.IsDirty());

        model.SetAuxiliarySegment(5, false);
        EXPECT_FALSE(model.GetAuxiliarySegment(5));
        EXPECT_FALSE(model.IsCharacterDirty(5));
        EXPECT_FALSE(implementation.IsDirty());

        model.SetAuxiliarySegment(5, true);
        EXPECT_TRUE(model.GetAuxiliarySegment(5));
        EXPECT_TRUE(model.IsCharacterDirty(5));
        EXPECT_TRUE(implementation.IsDirty());
        EXPECT_EQ(model.GetSegmentsValue(5), 0x00);
    }
}

// @file Lcd2004DomainModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <array>
#include <string>
#include "../../../../../main/M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../../../../main/M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M40TestDoubles.hpp"

namespace M40::Lcd2004Tests
{
    class Fixture
    {
    public:
        Fixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            model{ deviceModel, lcdDeviceModel, assertion, log }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestLcd2004DeviceModel lcdDeviceModel;
        M40::I2c::Lcd2004DomainModel model;
    };

    TEST(Lcd2004DomainModelTest, ConstantsMatchDisplayLayout)
    {
        EXPECT_EQ(M40::I2c::Lcd2004DomainModelConstants::NUMBER_OF_LINES, 4);
        EXPECT_EQ(M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH, 20);
        EXPECT_EQ(M40::I2c::Lcd2004DomainModelConstants::NUMBER_OF_CUSTOM_CHARACTERS, 8);
        EXPECT_EQ(M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH, 8);
    }

    TEST(Lcd2004DomainModelTest, ReturnsInjectedDeviceModel)
    {
        Fixture fixture;

        EXPECT_EQ(&fixture.model.GetLcd2004DeviceModel(), &fixture.lcdDeviceModel);
    }

    TEST(Lcd2004DomainModelTest, ForwardsPredefinedCharacter)
    {
        Fixture fixture;

        fixture.model.SetPredefinedCharacter(3, 1);

        EXPECT_EQ(fixture.lcdDeviceModel.lastPredefinedSlot, 3);
        EXPECT_EQ(fixture.lcdDeviceModel.lastPredefinedCharacterIndex, 1);
    }

    TEST(Lcd2004DomainModelTest, ForwardsCustomCharacter)
    {
        Fixture fixture;
        const std::array<uint8_t, 8> data{ 1, 2, 3, 4, 5, 6, 7, 8 };

        fixture.model.SetCustomCharacter(4, data);

        EXPECT_EQ(fixture.lcdDeviceModel.lastCustomSlot, 4);
        EXPECT_EQ(fixture.lcdDeviceModel.lastCustomCharacterData, data);
    }

    TEST(Lcd2004DomainModelTest, SetLineForwardsContentAndChecksLineWidth)
    {
        Fixture fixture;
        const std::string line = "12345678901234567890";

        fixture.model.SetLine(1, line);

        EXPECT_EQ(fixture.lcdDeviceModel.lastLineNumber, 1);
        EXPECT_EQ(fixture.lcdDeviceModel.lastLine, line);
        EXPECT_EQ(fixture.assertion.equalsCalls, 1);
        EXPECT_TRUE(fixture.assertion.lastEqualsPassed);

        fixture.model.SetLine(2, "short");
        EXPECT_EQ(fixture.lcdDeviceModel.lastLineNumber, 2);
        EXPECT_EQ(fixture.lcdDeviceModel.lastLine, "short");
        EXPECT_EQ(fixture.assertion.equalsCalls, 2);
        EXPECT_FALSE(fixture.assertion.lastEqualsPassed);
    }

    TEST(Lcd2004DomainModelTest, ForwardsClearScreenAndReturnHome)
    {
        Fixture fixture;

        fixture.model.ClearScreen();
        fixture.model.ReturnHome();

        EXPECT_EQ(fixture.lcdDeviceModel.clearScreenCalls, 1);
        EXPECT_EQ(fixture.lcdDeviceModel.returnHomeCalls, 1);
    }

    TEST(Lcd2004DomainModelTest, ForwardsDisplayBacklightAndCursorSettings)
    {
        Fixture fixture;

        fixture.model.SetDisplayEnabled(false);
        fixture.model.SetBacklightEnabled(false);
        fixture.model.SetCursorPosition(2, 7);
        fixture.model.SetCursorEnabled(true);

        EXPECT_FALSE(fixture.lcdDeviceModel.displayEnabled);
        EXPECT_FALSE(fixture.lcdDeviceModel.backlightEnabled);
        EXPECT_EQ(fixture.lcdDeviceModel.cursorRow, 2);
        EXPECT_EQ(fixture.lcdDeviceModel.cursorColumn, 7);
        EXPECT_TRUE(fixture.lcdDeviceModel.cursorEnabled);
        EXPECT_EQ(fixture.lcdDeviceModel.setDisplayEnabledCalls, 1);
        EXPECT_EQ(fixture.lcdDeviceModel.setBacklightEnabledCalls, 1);
        EXPECT_EQ(fixture.lcdDeviceModel.setCursorPositionCalls, 1);
        EXPECT_EQ(fixture.lcdDeviceModel.setCursorEnabledCalls, 1);
        EXPECT_TRUE(fixture.assertion.lastBetweenPassed);
    }

    TEST(Lcd2004DomainModelTest, SetCursorPositionChecksBounds)
    {
        Fixture fixture;

        fixture.model.SetCursorPosition(3, 19);
        EXPECT_EQ(fixture.assertion.isBetweenCalls, 2);
        EXPECT_TRUE(fixture.assertion.lastBetweenPassed);

        fixture.model.SetCursorPosition(4, 20);
        EXPECT_EQ(fixture.assertion.isBetweenCalls, 4);
        EXPECT_FALSE(fixture.assertion.lastBetweenPassed);
    }
}

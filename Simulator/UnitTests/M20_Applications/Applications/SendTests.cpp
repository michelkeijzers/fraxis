// @file SendTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M20_Applications/Applications/Send.hpp"
#include "../TestSupport.hpp"
#include <array>
#include <string>

namespace M20::ApplicationsTests
{
    TEST(SendTest, SendsLedStateToI2cOutputQueue)
    {
        M20::UnitTests::SendFixture fixture;

        fixture.send.Led(M30::Types::ELedId::PlayPause, true);

        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 1U);
        const auto& message = fixture.i2cOutputMessages.sent[0];
        EXPECT_TRUE(message.type ==
            M30::I2c::I2cOutputQueue::Message::EType::Led);
        EXPECT_TRUE(message.led.id == M30::Types::ELedId::PlayPause);
        EXPECT_TRUE(message.led.state);
        EXPECT_GT(fixture.assertion.isNotNullptrCalls, 0);
    }

    TEST(SendTest, SendsPredefinedAndCustomLcdCharacters)
    {
        M20::UnitTests::SendFixture fixture;
        const std::array<uint8_t, 8> data{ 1, 2, 3, 4, 5, 6, 7, 8 };

        fixture.send.PredefinedCharacter(2, 7);
        fixture.send.CustomCharacter(3, data);

        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 2U);
        const auto& predefined = fixture.i2cOutputMessages.sent[0];
        EXPECT_TRUE(predefined.type ==
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004PredefinedCharacter);
        EXPECT_EQ(predefined.lcd2004PredefinedCharacter.slotIndex, 2);
        EXPECT_EQ(predefined.lcd2004PredefinedCharacter.predefinedCharacterIndex,
            7);

        const auto& custom = fixture.i2cOutputMessages.sent[1];
        EXPECT_TRUE(custom.type ==
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CustomCharacter);
        EXPECT_EQ(custom.lcd2004CustomCharacter.slotIndex, 3);
        for (size_t index = 0; index < data.size(); ++index)
        {
            EXPECT_EQ(custom.lcd2004CustomCharacter.data[index], data[index]);
        }
    }

    TEST(SendTest, SendsLcdLineAndAssertsLineLength)
    {
        M20::UnitTests::SendFixture fixture;
        const std::string line = "Hello               ";

        fixture.send.Line(2, line);

        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 1U);
        const auto& message = fixture.i2cOutputMessages.sent[0];
        EXPECT_TRUE(message.type ==
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line);
        EXPECT_EQ(message.lcd2004Line.number, 2);
        EXPECT_EQ(std::string(message.lcd2004Line.content.data()), line);
        EXPECT_TRUE(fixture.assertion.lastEqualsPassed);
    }

    TEST(SendTest, LineWithWrongLengthFailsAssertion)
    {
        M20::UnitTests::SendFixture fixture;

        fixture.send.Line(0, "short");

        EXPECT_FALSE(fixture.assertion.lastEqualsPassed);
        EXPECT_EQ(fixture.i2cOutputMessages.sent.size(), 1U);
    }

    TEST(SendTest, SendsLcdControlMessages)
    {
        M20::UnitTests::SendFixture fixture;

        fixture.send.ClearScreen();
        fixture.send.ReturnHome();
        fixture.send.DisplayEnabled(false);
        fixture.send.BacklightEnabled(false);
        fixture.send.CursorPosition(2, 7);
        fixture.send.CursorEnabled(true);

        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 6U);
        using Message = M30::I2c::I2cOutputQueue::Message;
        const auto& sent = fixture.i2cOutputMessages.sent;
        EXPECT_TRUE(sent[0].type == Message::EType::Lcd2004ClearScreen);
        EXPECT_TRUE(sent[1].type == Message::EType::Lcd2004ReturnHome);
        EXPECT_TRUE(sent[2].type == Message::EType::Lcd2004DisplayEnabled);
        EXPECT_FALSE(sent[2].lcd2004DisplayEnabled.enabled);
        EXPECT_TRUE(sent[3].type == Message::EType::Lcd2004BacklightEnabled);
        EXPECT_FALSE(sent[3].lcd2004BacklightEnabled.enabled);
        EXPECT_TRUE(sent[4].type == Message::EType::Lcd2004CursorPosition);
        EXPECT_EQ(sent[4].lcd2004CursorPosition.row, 2);
        EXPECT_EQ(sent[4].lcd2004CursorPosition.column, 7);
        EXPECT_TRUE(sent[5].type == Message::EType::Lcd2004CursorEnabled);
        EXPECT_TRUE(sent[5].lcd2004CursorEnabled.enabled);
        EXPECT_EQ(fixture.assertion.isBetweenCalls, 2);
        EXPECT_TRUE(fixture.assertion.lastBetweenPassed);
    }

    TEST(SendTest, LcdCursorPositionAssertsBounds)
    {
        M20::UnitTests::SendFixture fixture;

        fixture.send.CursorPosition(4, 20);

        EXPECT_EQ(fixture.i2cOutputMessages.sent.size(), 1U);
        EXPECT_EQ(fixture.assertion.isBetweenCalls, 2);
        EXPECT_FALSE(fixture.assertion.lastBetweenPassed);
    }

    TEST(SendTest, SendsTm1637MessagesToSevenSegmentsDisplaysQueue)
    {
        M20::UnitTests::SendFixture fixture;

        fixture.send.Tm1637Enable(M30::Types::ETm1637Id::Player1, true);
        fixture.send.Tm1637Brightness(M30::Types::ETm1637Id::Player2, 5);
        fixture.send.Value(M30::Types::ETm1637Id::CentralPanel, 12345);
        fixture.send.Time(M30::Types::ETm1637Id::Player1, 12, 34);

        ASSERT_EQ(fixture.sevenSegmentsMessages.sent.size(), 4U);
        using Message =
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message;

        const auto& enable = fixture.sevenSegmentsMessages.sent[0];
        EXPECT_TRUE(enable.type == Message::EType::Tm1637Enable);
        EXPECT_TRUE(enable.tm1637Enable.id == M30::Types::ETm1637Id::Player1);
        EXPECT_TRUE(enable.tm1637Enable.on);

        const auto& brightness = fixture.sevenSegmentsMessages.sent[1];
        EXPECT_TRUE(brightness.type == Message::EType::Tm1637Brightness);
        EXPECT_TRUE(brightness.tm1637Brightness.id ==
            M30::Types::ETm1637Id::Player2);
        EXPECT_EQ(brightness.tm1637Brightness.brightness, 5);

        const auto& value = fixture.sevenSegmentsMessages.sent[2];
        EXPECT_TRUE(value.type == Message::EType::Tm1637Value);
        EXPECT_TRUE(value.tm1637Value.id == M30::Types::ETm1637Id::CentralPanel);
        EXPECT_EQ(value.tm1637Value.value, 12345U);

        const auto& time = fixture.sevenSegmentsMessages.sent[3];
        EXPECT_TRUE(time.type == Message::EType::Tm1637Time);
        EXPECT_TRUE(time.tm1637Time.id == M30::Types::ETm1637Id::Player1);
        EXPECT_EQ(time.tm1637Time.first, 12);
        EXPECT_EQ(time.tm1637Time.second, 34);
    }

    TEST(SendTest, SendsBuzzerDutyCycleToPassiveBuzzerQueue)
    {
        M20::UnitTests::SendFixture fixture;

        fixture.send.BuzzerDutyCycle(
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer, 25);

        ASSERT_EQ(fixture.passiveBuzzerMessages.sent.size(), 1U);
        const auto& message = fixture.passiveBuzzerMessages.sent[0];
        using Message = M30::PassiveBuzzer::PassiveBuzzerQueue::Message;
        EXPECT_TRUE(message.type == Message::EType::SetDutyCycle);
        EXPECT_TRUE(message.setDutyCycle.passiveBuzzerId ==
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);
        EXPECT_EQ(message.setDutyCycle.dutyCyclePercentage, 25);
    }

    TEST(SendTest, SendsLedStripMessages)
    {
        M20::UnitTests::SendFixture fixture;

        fixture.send.LedStripsBrightness(80);
        fixture.send.Pixel(
            M30::Types::ELedPanelId::MatrixPlayer1, 2, 3, 10, 20, 30);
        fixture.send.FrameReady(M30::Types::ELedPanelId::Strips5x72);

        ASSERT_EQ(fixture.ledStripsMessages.sent.size(), 3U);
        using Message = M30::LedStrips::LedStripsQueue::Message;

        const auto& brightness = fixture.ledStripsMessages.sent[0];
        EXPECT_TRUE(brightness.type == Message::EType::Brightness);
        EXPECT_EQ(brightness.brightness.percentage, 80);

        const auto& pixel = fixture.ledStripsMessages.sent[1];
        EXPECT_TRUE(pixel.type == Message::EType::Pixel);
        EXPECT_TRUE(pixel.pixel.panelId ==
            M30::Types::ELedPanelId::MatrixPlayer1);
        EXPECT_EQ(pixel.pixel.xPosition, 2);
        EXPECT_EQ(pixel.pixel.yPosition, 3);
        EXPECT_EQ(pixel.pixel.red, 10);
        EXPECT_EQ(pixel.pixel.green, 20);
        EXPECT_EQ(pixel.pixel.blue, 30);

        const auto& frameReady = fixture.ledStripsMessages.sent[2];
        EXPECT_TRUE(frameReady.type == Message::EType::FrameReady);
        EXPECT_TRUE(frameReady.frameReady.panelId ==
            M30::Types::ELedPanelId::Strips5x72);
    }
}

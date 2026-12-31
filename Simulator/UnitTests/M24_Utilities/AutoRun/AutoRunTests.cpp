// @file AutoRunTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M24_Utilities/AutoRun/AutoRun.hpp"
#include "../../M20_Applications/TestSupport.hpp"

namespace M24::AutoRunTests
{
    using M20::UnitTests::SendFixture;
    using SevenSegmentsMessage =
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message;
    using LedStripsMessage = M30::LedStrips::LedStripsQueue::Message;
    using I2cMessage = M30::I2c::I2cOutputQueue::Message;

    namespace
    {
        void ClearQueues(SendFixture& fixture)
        {
            fixture.i2cOutputMessages.Clear();
            fixture.sevenSegmentsMessages.Clear();
            fixture.ledStripsMessages.Clear();
        }
    }

    TEST(AutoRunTest, ConstructorInitializesApplicationState)
    {
        SendFixture fixture;
        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Idle);
        EXPECT_NE(
            dynamic_cast<M20::Applications::Application*>(&autoRun),
            nullptr);
        EXPECT_EQ(&autoRun.GetSend(), &fixture.send);
        EXPECT_EQ(&autoRun.GetRandom(), &fixture.randomService);

        EXPECT_FALSE(autoRun.IsFavorite());
        autoRun.SetFavorite(true);
        EXPECT_TRUE(autoRun.IsFavorite());

        EXPECT_EQ(autoRun.GetNumberOfStarts(), 0U);
        autoRun.SetNumberOfStarts(2U);
        EXPECT_EQ(autoRun.GetNumberOfStarts(), 2U);

        EXPECT_EQ(autoRun.GetLastStartTime(), 0U);
        autoRun.SetLastStartTime(6789U);
        EXPECT_EQ(autoRun.GetLastStartTime(), 6789U);
    }

    TEST(AutoRunTest, StartDisplaysNameAndHandlesStateTransitions)
    {
        SendFixture fixture;
        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        autoRun.Start();

        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Running);
        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 5U);

        autoRun.Pause();
        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Paused);

        autoRun.Resume();
        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Running);
        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 10U);

        autoRun.Stop();
        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Idle);
    }

    TEST(AutoRunTest, TickDoesNothingWhenNotRunning)
    {
        SendFixture fixture;
        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        autoRun.Tick();

        EXPECT_TRUE(fixture.i2cOutputMessages.sent.empty());
        EXPECT_TRUE(fixture.sevenSegmentsMessages.sent.empty());
        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());

        autoRun.Start();
        autoRun.Pause();
        ClearQueues(fixture);

        autoRun.Tick();

        EXPECT_TRUE(fixture.i2cOutputMessages.sent.empty());
        EXPECT_TRUE(fixture.sevenSegmentsMessages.sent.empty());
        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());
    }

    TEST(AutoRunTest, FirstTickUpdatesDisplaysAndLeds)
    {
        SendFixture fixture;
        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        autoRun.Start();
        ClearQueues(fixture);

        autoRun.Tick();

        using EType = SevenSegmentsMessage::EType;
        const auto& displayMessages = fixture.sevenSegmentsMessages.sent;
        ASSERT_EQ(displayMessages.size(), 6U);

        EXPECT_EQ(displayMessages[0].type, EType::Tm1637Enable);
        EXPECT_EQ(
            displayMessages[0].tm1637Enable.id,
            M30::Types::ETm1637Id::CentralPanel);
        EXPECT_TRUE(displayMessages[0].tm1637Enable.on);

        EXPECT_EQ(displayMessages[1].type, EType::Tm1637Enable);
        EXPECT_EQ(
            displayMessages[1].tm1637Enable.id,
            M30::Types::ETm1637Id::Player1);
        EXPECT_TRUE(displayMessages[1].tm1637Enable.on);

        EXPECT_EQ(displayMessages[2].type, EType::Tm1637Enable);
        EXPECT_EQ(
            displayMessages[2].tm1637Enable.id,
            M30::Types::ETm1637Id::Player2);
        EXPECT_TRUE(displayMessages[2].tm1637Enable.on);

        EXPECT_EQ(displayMessages[3].type, EType::Tm1637Value);
        EXPECT_EQ(
            displayMessages[3].tm1637Value.id,
            M30::Types::ETm1637Id::Player1);
        EXPECT_EQ(displayMessages[3].tm1637Value.value, 1U);

        EXPECT_EQ(displayMessages[4].type, EType::Tm1637Value);
        EXPECT_EQ(
            displayMessages[4].tm1637Value.id,
            M30::Types::ETm1637Id::Player2);
        EXPECT_EQ(displayMessages[4].tm1637Value.value, 100013U);

        EXPECT_EQ(displayMessages[5].type, EType::Tm1637Time);
        EXPECT_EQ(
            displayMessages[5].tm1637Time.id,
            M30::Types::ETm1637Id::CentralPanel);
        EXPECT_EQ(displayMessages[5].tm1637Time.first, 0);
        EXPECT_EQ(displayMessages[5].tm1637Time.second, 0);

        const auto& i2cMessages = fixture.i2cOutputMessages.sent;
        ASSERT_EQ(i2cMessages.size(), 4U);

        EXPECT_EQ(i2cMessages[0].type, I2cMessage::EType::Led);
        EXPECT_EQ(i2cMessages[0].led.id, M30::Types::ELedId::Select);
        EXPECT_TRUE(i2cMessages[0].led.state);

        EXPECT_EQ(i2cMessages[1].type, I2cMessage::EType::Led);
        EXPECT_EQ(i2cMessages[1].led.id, M30::Types::ELedId::Player1);
        EXPECT_TRUE(i2cMessages[1].led.state);

        EXPECT_EQ(i2cMessages[2].type, I2cMessage::EType::Led);
        EXPECT_EQ(i2cMessages[2].led.id, M30::Types::ELedId::Player2);
        EXPECT_TRUE(i2cMessages[2].led.state);

        EXPECT_EQ(i2cMessages[3].type, I2cMessage::EType::Led);
        EXPECT_EQ(i2cMessages[3].led.id, M30::Types::ELedId::Setup);
        EXPECT_TRUE(i2cMessages[3].led.state);

        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());
    }

    TEST(AutoRunTest, EverySixteenthTickFillsAllPanelsAndSendsFrameReady)
    {
        SendFixture fixture;
        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        autoRun.Start();

        for (int tick = 0; tick < 15; tick++)
        {
            autoRun.Tick();
            ClearQueues(fixture);
        }

        ClearQueues(fixture);
        autoRun.Tick();

        using EType = LedStripsMessage::EType;
        const auto& messages = fixture.ledStripsMessages.sent;
        ASSERT_EQ(messages.size(), 875U);

        EXPECT_EQ(messages[0].type, EType::Pixel);
        EXPECT_EQ(
            messages[0].pixel.panelId,
            M30::Types::ELedPanelId::Strips5x72);
        EXPECT_EQ(messages[0].pixel.xPosition, 0);
        EXPECT_EQ(messages[0].pixel.yPosition, 0);
        EXPECT_EQ(messages[0].pixel.red, 0);
        EXPECT_EQ(messages[0].pixel.green, 0);
        EXPECT_EQ(messages[0].pixel.blue, 0);

        EXPECT_EQ(messages[359].type, EType::Pixel);
        EXPECT_EQ(
            messages[359].pixel.panelId,
            M30::Types::ELedPanelId::Strips5x72);
        EXPECT_EQ(messages[359].pixel.xPosition, 71);
        EXPECT_EQ(messages[359].pixel.yPosition, 4);

        EXPECT_EQ(messages[360].type, EType::FrameReady);
        EXPECT_EQ(
            messages[360].frameReady.panelId,
            M30::Types::ELedPanelId::Strips5x72);

        EXPECT_EQ(messages[361].type, EType::Pixel);
        EXPECT_EQ(
            messages[361].pixel.panelId,
            M30::Types::ELedPanelId::MatrixPlayer1);
        EXPECT_EQ(messages[361].pixel.xPosition, 0);
        EXPECT_EQ(messages[361].pixel.yPosition, 0);

        EXPECT_EQ(messages[616].type, EType::Pixel);
        EXPECT_EQ(
            messages[616].pixel.panelId,
            M30::Types::ELedPanelId::MatrixPlayer1);
        EXPECT_EQ(messages[616].pixel.xPosition, 15);
        EXPECT_EQ(messages[616].pixel.yPosition, 15);

        EXPECT_EQ(messages[617].type, EType::FrameReady);
        EXPECT_EQ(
            messages[617].frameReady.panelId,
            M30::Types::ELedPanelId::MatrixPlayer1);

        EXPECT_EQ(messages[618].type, EType::Pixel);
        EXPECT_EQ(
            messages[618].pixel.panelId,
            M30::Types::ELedPanelId::MatrixPlayer2);
        EXPECT_EQ(messages[618].pixel.xPosition, 0);
        EXPECT_EQ(messages[618].pixel.yPosition, 0);

        EXPECT_EQ(messages[873].type, EType::Pixel);
        EXPECT_EQ(
            messages[873].pixel.panelId,
            M30::Types::ELedPanelId::MatrixPlayer2);
        EXPECT_EQ(messages[873].pixel.xPosition, 15);
        EXPECT_EQ(messages[873].pixel.yPosition, 15);

        EXPECT_EQ(messages[874].type, EType::FrameReady);
        EXPECT_EQ(
            messages[874].frameReady.panelId,
            M30::Types::ELedPanelId::MatrixPlayer2);

        const auto& displayMessages = fixture.sevenSegmentsMessages.sent;
        ASSERT_EQ(displayMessages.size(), 6U);
        EXPECT_EQ(
            displayMessages[3].tm1637Value.value,
            16U);
        EXPECT_EQ(
            displayMessages[4].tm1637Value.value,
            100208U);
    }

    TEST(AutoRunTest, HundredthTickUpdatesValuesClockAndLeds)
    {
        SendFixture fixture;
        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        autoRun.Start();

        for (int tick = 0; tick < 99; tick++)
        {
            autoRun.Tick();
            ClearQueues(fixture);
        }

        ClearQueues(fixture);
        autoRun.Tick();

        using EType = SevenSegmentsMessage::EType;
        const auto& displayMessages = fixture.sevenSegmentsMessages.sent;
        ASSERT_EQ(displayMessages.size(), 6U);

        EXPECT_EQ(displayMessages[3].type, EType::Tm1637Value);
        EXPECT_EQ(displayMessages[3].tm1637Value.value, 100U);
        EXPECT_EQ(displayMessages[4].type, EType::Tm1637Value);
        EXPECT_EQ(displayMessages[4].tm1637Value.value, 101300U);
        EXPECT_EQ(displayMessages[5].type, EType::Tm1637Time);
        EXPECT_EQ(displayMessages[5].tm1637Time.first, 0);
        EXPECT_EQ(displayMessages[5].tm1637Time.second, 1);

        const auto& i2cMessages = fixture.i2cOutputMessages.sent;
        ASSERT_EQ(i2cMessages.size(), 5U);

        EXPECT_EQ(i2cMessages[0].led.id, M30::Types::ELedId::PlayPause);
        EXPECT_FALSE(i2cMessages[0].led.state);
        EXPECT_EQ(i2cMessages[1].led.id, M30::Types::ELedId::Select);
        EXPECT_FALSE(i2cMessages[1].led.state);
        EXPECT_EQ(i2cMessages[2].led.id, M30::Types::ELedId::Player1);
        EXPECT_TRUE(i2cMessages[2].led.state);
        EXPECT_EQ(i2cMessages[3].led.id, M30::Types::ELedId::Player2);
        EXPECT_TRUE(i2cMessages[3].led.state);
        EXPECT_EQ(i2cMessages[4].led.id, M30::Types::ELedId::Setup);
        EXPECT_FALSE(i2cMessages[4].led.state);
    }

    TEST(AutoRunTest, PlayPauseLedTurnsOnAtStepThreeHundred)
    {
        SendFixture fixture;
        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        autoRun.Start();

        for (int tick = 0; tick < 299; tick++)
        {
            autoRun.Tick();
            ClearQueues(fixture);
        }

        ClearQueues(fixture);
        autoRun.Tick();

        const auto& i2cMessages = fixture.i2cOutputMessages.sent;
        ASSERT_EQ(i2cMessages.size(), 5U);
        EXPECT_EQ(i2cMessages[0].led.id, M30::Types::ELedId::PlayPause);
        EXPECT_TRUE(i2cMessages[0].led.state);
    }

    TEST(AutoRunTest, Player1ValueWrapsAfterTenThousandTicks)
    {
        SendFixture fixture;
        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        autoRun.Start();

        for (int tick = 0; tick < 9999; tick++)
        {
            autoRun.Tick();
            ClearQueues(fixture);
        }

        ClearQueues(fixture);
        autoRun.Tick();

        const auto& displayMessages = fixture.sevenSegmentsMessages.sent;
        ASSERT_EQ(displayMessages.size(), 6U);
        EXPECT_EQ(displayMessages[3].tm1637Value.id, M30::Types::ETm1637Id::Player1);
        EXPECT_EQ(displayMessages[3].tm1637Value.value, 100U);
        EXPECT_EQ(displayMessages[4].tm1637Value.id, M30::Types::ETm1637Id::Player2);
        EXPECT_EQ(displayMessages[4].tm1637Value.value, 230000U);
        EXPECT_EQ(displayMessages[5].tm1637Time.first, 0);
        EXPECT_EQ(displayMessages[5].tm1637Time.second, 1);
    }

    TEST(AutoRunTest, AppliesBrightnessAndLabelFromSelectedPreset)
    {
        SendFixture fixture;
        auto& presets = fixture.highscoresRepository.EditPresets(
            M20::Applications::EApplicationId::AutoRun);
        auto& settings = presets.GetSelectedPreset().GetSettings();
        settings.GetValue("Brightness")->SetInt(25);
        settings.GetValue("Label")->SetString("DEMO");

        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        autoRun.Start();

        const auto& ledStripMessages = fixture.ledStripsMessages.sent;
        ASSERT_FALSE(ledStripMessages.empty());
        EXPECT_EQ(ledStripMessages[0].type, LedStripsMessage::EType::Brightness);
        EXPECT_EQ(ledStripMessages[0].brightness.percentage, 25U);

        const auto& displayMessages = fixture.sevenSegmentsMessages.sent;
        ASSERT_EQ(displayMessages.size(), 3U);
        for (const auto& message : displayMessages)
        {
            EXPECT_EQ(message.type,
                SevenSegmentsMessage::EType::Tm1637Brightness);
            // 25% of 7 rounded is 2.
            EXPECT_EQ(message.tm1637Brightness.brightness, 2U);
        }

        const auto& lcdMessages = fixture.i2cOutputMessages.sent;
        ASSERT_EQ(lcdMessages.size(), 5U);
        EXPECT_EQ(lcdMessages[4].type, I2cMessage::EType::Lcd2004Line);
        EXPECT_EQ(lcdMessages[4].lcd2004Line.number, 1U);
        EXPECT_EQ(std::string(lcdMessages[4].lcd2004Line.content.data()),
            "DEMO                ");
    }

    TEST(AutoRunTest, SpeedChangesSimulationRate)
    {
        SendFixture fixture;
        auto& presets = fixture.highscoresRepository.EditPresets(
            M20::Applications::EApplicationId::AutoRun);
        presets.GetSelectedPreset().GetSettings()
            .GetValue("Speed")->SetFloat(2.0F);

        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        autoRun.Start();
        ClearQueues(fixture);

        autoRun.Tick();

        const auto& displayMessages = fixture.sevenSegmentsMessages.sent;
        ASSERT_EQ(displayMessages.size(), 6U);
        EXPECT_EQ(displayMessages[3].tm1637Value.value, 2U);
        EXPECT_EQ(displayMessages[4].tm1637Value.value, 100026U);
    }

    TEST(AutoRunTest, ShowClockFalseSkipsClockMessage)
    {
        SendFixture fixture;
        auto& presets = fixture.highscoresRepository.EditPresets(
            M20::Applications::EApplicationId::AutoRun);
        presets.GetSelectedPreset().GetSettings()
            .GetValue("Show Clock")->SetBool(false);

        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        autoRun.Start();
        ClearQueues(fixture);

        autoRun.Tick();

        const auto& displayMessages = fixture.sevenSegmentsMessages.sent;
        ASSERT_EQ(displayMessages.size(), 5U);
        for (const auto& message : displayMessages)
        {
            EXPECT_NE(message.type, SevenSegmentsMessage::EType::Tm1637Time);
        }
    }

    TEST(AutoRunTest, SequencedDemoModeFillsDeterministicPixels)
    {
        SendFixture fixture;
        auto& presets = fixture.highscoresRepository.EditPresets(
            M20::Applications::EApplicationId::AutoRun);
        presets.GetSelectedPreset().GetSettings()
            .GetValue("Demo Mode")->SetEnumIndex(1);

        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        autoRun.Start();

        for (int tick = 0; tick < 15; tick++)
        {
            autoRun.Tick();
            ClearQueues(fixture);
        }
        ClearQueues(fixture);
        autoRun.Tick();

        const auto& messages = fixture.ledStripsMessages.sent;
        ASSERT_EQ(messages.size(), 875U);
        EXPECT_EQ(messages[0].type, LedStripsMessage::EType::Pixel);
        EXPECT_EQ(messages[0].pixel.xPosition, 0U);
        EXPECT_EQ(messages[0].pixel.yPosition, 0U);
        // Sequenced at step 16 uses x, y and the step value.
        EXPECT_EQ(messages[0].pixel.red, 16U);
        EXPECT_EQ(messages[0].pixel.green, 16U);
        EXPECT_EQ(messages[0].pixel.blue, 16U);
    }

    TEST(AutoRunTest, InputEventsDoNotChangeStateOrSendMessages)
    {
        SendFixture fixture;
        M24::AutoRun::AutoRun autoRun(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        autoRun.Start();
        ClearQueues(fixture);

        autoRun.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Up);
        autoRun.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        autoRun.OnSystemButtonChanged(true);

        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Running);
        EXPECT_TRUE(fixture.i2cOutputMessages.sent.empty());
        EXPECT_TRUE(fixture.sevenSegmentsMessages.sent.empty());
        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());
    }
}
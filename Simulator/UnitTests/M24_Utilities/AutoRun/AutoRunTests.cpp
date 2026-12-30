// @file AutoRunTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M24_Utilities/AutoRun/AutoRun.hpp"
#include "../../M20_Applications/ApplicationTestSupport.hpp"

namespace M24::AutoRunTests
{
    using M20::UnitTests::ApplicationTestEnvironment;
    using SevenSegmentsMessage =
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message;
    using LedStripsMessage = M30::LedStrips::LedStripsQueue::Message;
    using I2cMessage = M30::I2c::I2cOutputQueue::Message;

    TEST(AutoRunTest, ConstructorInitializesApplicationState)
    {
        ApplicationTestEnvironment environment;
        M24::AutoRun::AutoRun autoRun(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Idle);
        EXPECT_NE(
            dynamic_cast<M20::Applications::Application*>(&autoRun),
            nullptr);
        EXPECT_EQ(&autoRun.GetSend(), &environment.send);
        EXPECT_EQ(&autoRun.GetRandom(), &environment.randomService);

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
        ApplicationTestEnvironment environment;
        M24::AutoRun::AutoRun autoRun(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        autoRun.Start();

        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Running);
        EXPECT_EQ(environment.i2cRtosQueue.messages.size(), 4U);
        M20::UnitTests::ExpectDisplayNameLines(environment, "AutoRun", 0U);

        autoRun.Pause();
        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Paused);

        autoRun.Resume();
        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Running);
        EXPECT_EQ(environment.i2cRtosQueue.messages.size(), 8U);
        M20::UnitTests::ExpectDisplayNameLines(environment, "AutoRun", 4U);

        autoRun.Stop();
        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Idle);
    }

    TEST(AutoRunTest, TickDoesNothingWhenNotRunning)
    {
        ApplicationTestEnvironment environment;
        M24::AutoRun::AutoRun autoRun(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        autoRun.Tick();

        EXPECT_TRUE(environment.i2cRtosQueue.messages.empty());
        EXPECT_TRUE(environment.sevenSegmentsRtosQueue.messages.empty());
        EXPECT_TRUE(environment.ledStripsRtosQueue.messages.empty());

        autoRun.Start();
        autoRun.Pause();
        environment.ClearQueues();

        autoRun.Tick();

        EXPECT_TRUE(environment.i2cRtosQueue.messages.empty());
        EXPECT_TRUE(environment.sevenSegmentsRtosQueue.messages.empty());
        EXPECT_TRUE(environment.ledStripsRtosQueue.messages.empty());
    }

    TEST(AutoRunTest, FirstTickUpdatesDisplaysAndLeds)
    {
        ApplicationTestEnvironment environment;
        M24::AutoRun::AutoRun autoRun(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        autoRun.Start();
        environment.ClearQueues();

        autoRun.Tick();

        using EType = SevenSegmentsMessage::EType;
        const auto& displayMessages = environment.sevenSegmentsRtosQueue.messages;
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

        const auto& i2cMessages = environment.i2cRtosQueue.messages;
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

        EXPECT_TRUE(environment.ledStripsRtosQueue.messages.empty());
    }

    TEST(AutoRunTest, EverySixteenthTickFillsAllPanelsAndSendsFrameReady)
    {
        ApplicationTestEnvironment environment;
        environment.randomService.value = 100;
        M24::AutoRun::AutoRun autoRun(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        autoRun.Start();

        for (int tick = 0; tick < 15; tick++)
        {
            autoRun.Tick();
        }

        environment.ClearQueues();
        autoRun.Tick();

        using EType = LedStripsMessage::EType;
        const auto& messages = environment.ledStripsRtosQueue.messages;
        ASSERT_EQ(messages.size(), 875U);

        EXPECT_EQ(messages[0].type, EType::Pixel);
        EXPECT_EQ(
            messages[0].pixel.panelId,
            M30::Types::ELedPanelId::Strips5x72);
        EXPECT_EQ(messages[0].pixel.xPosition, 0);
        EXPECT_EQ(messages[0].pixel.yPosition, 0);
        EXPECT_EQ(messages[0].pixel.red, 100);
        EXPECT_EQ(messages[0].pixel.green, 100);
        EXPECT_EQ(messages[0].pixel.blue, 100);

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

        const auto& displayMessages = environment.sevenSegmentsRtosQueue.messages;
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
        ApplicationTestEnvironment environment;
        M24::AutoRun::AutoRun autoRun(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        autoRun.Start();

        for (int tick = 0; tick < 99; tick++)
        {
            autoRun.Tick();
        }

        environment.ClearQueues();
        autoRun.Tick();

        using EType = SevenSegmentsMessage::EType;
        const auto& displayMessages = environment.sevenSegmentsRtosQueue.messages;
        ASSERT_EQ(displayMessages.size(), 6U);

        EXPECT_EQ(displayMessages[3].type, EType::Tm1637Value);
        EXPECT_EQ(displayMessages[3].tm1637Value.value, 100U);
        EXPECT_EQ(displayMessages[4].type, EType::Tm1637Value);
        EXPECT_EQ(displayMessages[4].tm1637Value.value, 101300U);
        EXPECT_EQ(displayMessages[5].type, EType::Tm1637Time);
        EXPECT_EQ(displayMessages[5].tm1637Time.first, 0);
        EXPECT_EQ(displayMessages[5].tm1637Time.second, 1);

        const auto& i2cMessages = environment.i2cRtosQueue.messages;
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
        ApplicationTestEnvironment environment;
        M24::AutoRun::AutoRun autoRun(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        autoRun.Start();
        environment.SetRecording(false);

        for (int tick = 0; tick < 299; tick++)
        {
            autoRun.Tick();
        }

        environment.ClearQueues();
        environment.SetRecording(true);
        autoRun.Tick();

        const auto& i2cMessages = environment.i2cRtosQueue.messages;
        ASSERT_EQ(i2cMessages.size(), 5U);
        EXPECT_EQ(i2cMessages[0].led.id, M30::Types::ELedId::PlayPause);
        EXPECT_TRUE(i2cMessages[0].led.state);
    }

    TEST(AutoRunTest, Player1ValueWrapsAfterTenThousandTicks)
    {
        ApplicationTestEnvironment environment;
        M24::AutoRun::AutoRun autoRun(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        autoRun.Start();
        environment.ClearQueues();
        environment.SetRecording(false);

        for (int tick = 0; tick < 9999; tick++)
        {
            autoRun.Tick();
        }

        environment.sevenSegmentsRtosQueue.Clear();
        environment.sevenSegmentsRtosQueue.recordMessages = true;
        autoRun.Tick();

        const auto& displayMessages = environment.sevenSegmentsRtosQueue.messages;
        ASSERT_EQ(displayMessages.size(), 6U);
        EXPECT_EQ(displayMessages[3].tm1637Value.id, M30::Types::ETm1637Id::Player1);
        EXPECT_EQ(displayMessages[3].tm1637Value.value, 100U);
        EXPECT_EQ(displayMessages[4].tm1637Value.id, M30::Types::ETm1637Id::Player2);
        EXPECT_EQ(displayMessages[4].tm1637Value.value, 230000U);
        EXPECT_EQ(displayMessages[5].tm1637Time.first, 0);
        EXPECT_EQ(displayMessages[5].tm1637Time.second, 1);
    }

    TEST(AutoRunTest, InputEventsDoNotChangeStateOrSendMessages)
    {
        ApplicationTestEnvironment environment;
        M24::AutoRun::AutoRun autoRun(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        autoRun.Start();
        environment.ClearQueues();

        autoRun.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Up);
        autoRun.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        autoRun.OnSystemButtonChanged(true);

        EXPECT_EQ(
            autoRun.GetState(),
            M20::Applications::IApplication::EState::Running);
        EXPECT_TRUE(environment.i2cRtosQueue.messages.empty());
        EXPECT_TRUE(environment.sevenSegmentsRtosQueue.messages.empty());
        EXPECT_TRUE(environment.ledStripsRtosQueue.messages.empty());
    }
}

// @file PongTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M21_Games/Pong/Pong.hpp"
#include "../../../../main/M20_Applications/Games/Game.hpp"
#include "../../M20_Applications/ApplicationTestSupport.hpp"

namespace M21::PongTests
{
    using M20::UnitTests::ApplicationTestEnvironment;

    TEST(PongTest, ConstructorInitializesGameState)
    {
        ApplicationTestEnvironment environment;
        M21::Pong::Pong pong(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Idle);
        EXPECT_NE(dynamic_cast<M20::Applications::Application*>(&pong), nullptr);
        EXPECT_NE(dynamic_cast<M20::Games::Game*>(&pong), nullptr);
        EXPECT_EQ(&pong.GetSend(), &environment.send);
        EXPECT_EQ(&pong.GetRandom(), &environment.randomService);

        EXPECT_FALSE(pong.IsFavorite());
        pong.SetFavorite(true);
        EXPECT_TRUE(pong.IsFavorite());

        EXPECT_EQ(pong.GetNumberOfStarts(), 0U);
        pong.SetNumberOfStarts(4U);
        EXPECT_EQ(pong.GetNumberOfStarts(), 4U);

        EXPECT_EQ(pong.GetLastStartTime(), 0U);
        pong.SetLastStartTime(12345U);
        EXPECT_EQ(pong.GetLastStartTime(), 12345U);

        const auto& entries = pong.GetHighscores().GetEntries();
        EXPECT_EQ(
            entries.size(),
            M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES);

        for (const auto& entry : entries)
        {
            EXPECT_EQ(entry.GetScore(), 0U);
            EXPECT_TRUE(entry.GetName().empty());
        }
    }

    TEST(PongTest, StartDisplaysNameAndHandlesStateTransitions)
    {
        ApplicationTestEnvironment environment;
        M21::Pong::Pong pong(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        EXPECT_TRUE(environment.i2cRtosQueue.messages.empty());

        pong.Start();

        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Running);
        EXPECT_EQ(environment.i2cRtosQueue.messages.size(), 4U);
        M20::UnitTests::ExpectDisplayNameLines(environment, "Pong", 0U);

        pong.Pause();
        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Paused);

        pong.Resume();
        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Running);
        EXPECT_EQ(environment.i2cRtosQueue.messages.size(), 8U);
        M20::UnitTests::ExpectDisplayNameLines(environment, "Pong", 4U);

        pong.Stop();
        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Idle);
    }

    TEST(PongTest, TickEnablesDisplaysOnlyWhenRunning)
    {
        ApplicationTestEnvironment environment;
        M21::Pong::Pong pong(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        pong.Tick();
        EXPECT_TRUE(environment.i2cRtosQueue.messages.empty());
        EXPECT_TRUE(environment.sevenSegmentsRtosQueue.messages.empty());

        pong.Start();
        environment.ClearQueues();

        pong.Tick();

        using EType =
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message::EType;
        const auto& messages = environment.sevenSegmentsRtosQueue.messages;
        ASSERT_EQ(messages.size(), 4U);

        EXPECT_EQ(messages[0].type, EType::Tm1637Enable);
        EXPECT_EQ(
            messages[0].tm1637Enable.id,
            M30::Types::ETm1637Id::CentralPanel);
        EXPECT_TRUE(messages[0].tm1637Enable.on);

        EXPECT_EQ(messages[1].type, EType::Tm1637Enable);
        EXPECT_EQ(messages[1].tm1637Enable.id, M30::Types::ETm1637Id::Player1);
        EXPECT_TRUE(messages[1].tm1637Enable.on);

        EXPECT_EQ(messages[2].type, EType::Tm1637Enable);
        EXPECT_EQ(messages[2].tm1637Enable.id, M30::Types::ETm1637Id::Player2);
        EXPECT_TRUE(messages[2].tm1637Enable.on);

        EXPECT_EQ(messages[3].type, EType::Tm1637Value);
        EXPECT_EQ(messages[3].tm1637Value.id, M30::Types::ETm1637Id::Player1);
        EXPECT_EQ(messages[3].tm1637Value.value, 50000U);

        EXPECT_TRUE(environment.i2cRtosQueue.messages.empty());
        EXPECT_TRUE(environment.ledStripsRtosQueue.messages.empty());

        pong.Pause();
        environment.ClearQueues();
        pong.Tick();
        EXPECT_TRUE(environment.sevenSegmentsRtosQueue.messages.empty());
    }

    TEST(PongTest, InputEventsDoNotChangeStateOrSendMessages)
    {
        ApplicationTestEnvironment environment;
        M21::Pong::Pong pong(
            environment.send,
            environment.randomService,
            environment.stringUtilities);

        pong.Start();
        environment.ClearQueues();

        pong.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Left);
        pong.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        pong.OnSystemButtonChanged(true);

        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Running);
        EXPECT_TRUE(environment.i2cRtosQueue.messages.empty());
        EXPECT_TRUE(environment.sevenSegmentsRtosQueue.messages.empty());
    }
}

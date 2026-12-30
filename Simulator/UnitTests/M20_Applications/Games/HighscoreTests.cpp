// @file HighscoreTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M20_Applications/Games/Game.hpp"
#include "../../../../main/M20_Applications/Games/Highscore.hpp"
#include "../../../../main/M20_Applications/Games/Highscores.hpp"
#include "../TestSupport.hpp"

namespace M20::GamesTests
{
    namespace
    {
        class TestGame final : public M20::Games::Game
        {
        public:
            using M20::Games::Game::Game;

            void Tick() override { ++tickCalls; }

            void OnJoystickDirectionChanged(
                M30::Types::EJoystickId /*joystickId*/,
                M30::Types::EJoystickDirection /*direction*/) override
            {
                ++directionCalls;
            }

            void OnJoystickButtonChanged(
                M30::Types::EJoystickId /*joystickId*/,
                bool /*state*/) override
            {
                ++buttonCalls;
            }

            void OnSystemButtonChanged(bool /*state*/) override
            {
                ++systemButtonCalls;
            }

            int tickCalls = 0;
            int directionCalls = 0;
            int buttonCalls = 0;
            int systemButtonCalls = 0;
        };
    }

    TEST(HighscoreTest, DefaultsToEmptyNameAndZeroScore)
    {
        M20::Games::Highscore highscore;

        EXPECT_EQ(M20::Games::Highscore::MAX_NAME_LENGTH, 8);
        EXPECT_TRUE(highscore.GetName().empty());
        EXPECT_EQ(highscore.GetScore(), 0U);
    }

    TEST(HighscoresTest, DefaultsToMaximumEmptyEntries)
    {
        M20::Games::Highscores highscores;

        EXPECT_EQ(M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES, 25);
        const auto& entries = highscores.GetEntries();
        EXPECT_EQ(entries.size(),
            static_cast<size_t>(M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES));
        for (const auto& entry : entries)
        {
            EXPECT_TRUE(entry.GetName().empty());
            EXPECT_EQ(entry.GetScore(), 0U);
        }
    }

    TEST(GameTest, IsAnApplicationWithEmptyHighscores)
    {
        M20::UnitTests::SendFixture fixture;
        TestGame game{
            M20::Applications::EApplicationId::Pong,
            fixture.send,
            fixture.randomService,
            fixture.strings };

        EXPECT_EQ(game.GetHighscores().GetEntries().size(),
            static_cast<size_t>(M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES));
        EXPECT_TRUE(game.GetState() ==
            M20::Applications::IApplication::EState::Idle);

        M20::Applications::IApplication& application = game;
        application.Tick();
        EXPECT_EQ(game.tickCalls, 1);

        M20::IEventListener& listener = game;
        listener.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Up);
        listener.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        listener.OnSystemButtonChanged(true);
        EXPECT_EQ(game.directionCalls, 1);
        EXPECT_EQ(game.buttonCalls, 1);
        EXPECT_EQ(game.systemButtonCalls, 1);
    }
}

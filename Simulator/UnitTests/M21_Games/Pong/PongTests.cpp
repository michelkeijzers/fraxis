// @file PongTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M21_Games/Pong/Pong.hpp"
#include "../../../../main/M20_Applications/Games/Game.hpp"
#include "../../M20_Applications/TestSupport.hpp"
#include <algorithm>
#include <string>

namespace M21::PongTests
{
    namespace
    {
        std::string PaddedName(const std::string& name)
        {
            return name + std::string(20 - name.size(), ' ');
        }
    }

    using M20::UnitTests::SendFixture;

    TEST(PongTest, ConstructorInitializesGameState)
    {
        SendFixture fixture;
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Idle);
        EXPECT_NE(
            dynamic_cast<M20::Applications::Application*>(&pong),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M20::Games::Game*>(&pong),
            nullptr);
        EXPECT_EQ(&pong.GetSend(), &fixture.send);
        EXPECT_EQ(&pong.GetRandom(), &fixture.randomService);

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
        SendFixture fixture;
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        EXPECT_TRUE(fixture.i2cOutputMessages.sent.empty());

        pong.Start();

        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Running);
        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 5U);
        for (uint8_t index = 0; index < 4; ++index)
        {
            const auto& message = fixture.i2cOutputMessages.sent[index];
            EXPECT_TRUE(message.type ==
                M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line);
            EXPECT_EQ(message.lcd2004Line.number, index);
            const std::string expected = (index == 0)
                ? PaddedName("Pong")
                : PaddedName("");
            EXPECT_EQ(
                std::string(message.lcd2004Line.content.data()),
                expected);
        }
        EXPECT_EQ(fixture.i2cOutputMessages.sent[4].lcd2004Line.number, 1U);
        EXPECT_EQ(
            std::string(fixture.i2cOutputMessages.sent[4]
                .lcd2004Line.content.data()),
            PaddedName("PLAYER"));

        pong.Pause();
        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Paused);

        pong.Resume();
        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Running);
        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 10U);

        pong.Stop();
        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Idle);
    }

    TEST(PongTest, TickEnablesDisplaysOnlyWhenRunning)
    {
        SendFixture fixture;
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        pong.Tick();
        EXPECT_TRUE(fixture.sevenSegmentsMessages.sent.empty());

        pong.Start();
        fixture.sevenSegmentsMessages.Clear();

        pong.Tick();

        using EType =
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message::EType;
        const auto& messages = fixture.sevenSegmentsMessages.sent;
        ASSERT_EQ(messages.size(), 5U);

        EXPECT_EQ(messages[0].type, EType::Tm1637Enable);
        EXPECT_EQ(
            messages[0].tm1637Enable.id,
            M30::Types::ETm1637Id::CentralPanel);
        EXPECT_TRUE(messages[0].tm1637Enable.on);

        EXPECT_EQ(messages[1].type, EType::Tm1637Enable);
        EXPECT_EQ(
            messages[1].tm1637Enable.id,
            M30::Types::ETm1637Id::Player1);
        EXPECT_TRUE(messages[1].tm1637Enable.on);

        EXPECT_EQ(messages[2].type, EType::Tm1637Enable);
        EXPECT_EQ(
            messages[2].tm1637Enable.id,
            M30::Types::ETm1637Id::Player2);
        EXPECT_TRUE(messages[2].tm1637Enable.on);

        EXPECT_EQ(messages[3].type, EType::Tm1637Value);
        EXPECT_EQ(
            messages[3].tm1637Value.id,
            M30::Types::ETm1637Id::Player1);
        EXPECT_EQ(messages[3].tm1637Value.value, 0U);

        EXPECT_EQ(messages[4].type, EType::Tm1637Value);
        EXPECT_EQ(
            messages[4].tm1637Value.id,
            M30::Types::ETm1637Id::Player2);
        EXPECT_EQ(messages[4].tm1637Value.value, 0U);

        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());

        pong.Pause();
        fixture.sevenSegmentsMessages.Clear();
        pong.Tick();
        EXPECT_TRUE(fixture.sevenSegmentsMessages.sent.empty());
    }

    TEST(PongTest, PlayerNameAppearsOnLcdAtStart)
    {
        SendFixture fixture;
        fixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Player Name")->SetString("ACE");
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        pong.Start();

        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 5U);
        EXPECT_EQ(fixture.i2cOutputMessages.sent[4].lcd2004Line.number, 1U);
        EXPECT_EQ(
            std::string(fixture.i2cOutputMessages.sent[4]
                .lcd2004Line.content.data()),
            PaddedName("ACE"));
    }

    TEST(PongTest, BallSpeedChangesMoveRate)
    {
        SendFixture slowFixture;
        slowFixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Ball Speed")->SetEnumIndex(0);
        M21::Pong::Pong slow(
            slowFixture.send,
            slowFixture.randomService,
            slowFixture.strings,
            slowFixture.highscoresRepository);
        slow.Start();
        for (int tick = 0; tick < 3; tick++)
        {
            slow.Tick();
        }
        EXPECT_EQ(slow.GetBallX(), 5);
        slow.Tick();
        EXPECT_EQ(slow.GetBallX(), 4);

        SendFixture normalFixture;
        M21::Pong::Pong normal(
            normalFixture.send,
            normalFixture.randomService,
            normalFixture.strings,
            normalFixture.highscoresRepository);
        normal.Start();
        normal.Tick();
        EXPECT_EQ(normal.GetBallX(), 5);
        normal.Tick();
        EXPECT_EQ(normal.GetBallX(), 4);

        SendFixture fastFixture;
        fastFixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Ball Speed")->SetEnumIndex(2);
        M21::Pong::Pong fast(
            fastFixture.send,
            fastFixture.randomService,
            fastFixture.strings,
            fastFixture.highscoresRepository);
        fast.Start();
        fast.Tick();
        EXPECT_EQ(fast.GetBallX(), 4);
    }

    TEST(PongTest, PaddleSizeChangesWhetherBallIsMissed)
    {
        SendFixture smallFixture;
        M21::Pong::Pong small(
            smallFixture.send,
            smallFixture.randomService,
            smallFixture.strings,
            smallFixture.highscoresRepository);
        smallFixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Paddle Size")->SetInt(1);
        smallFixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Ball Speed")->SetEnumIndex(2);
        small.Start();
        for (int tick = 0; tick < 20; tick++)
        {
            small.Tick();
        }
        EXPECT_GT(small.GetPlayer2Score(), 0U);

        SendFixture fullFixture;
        fullFixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Paddle Size")->SetInt(8);
        fullFixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Ball Speed")->SetEnumIndex(2);
        M21::Pong::Pong full(
            fullFixture.send,
            fullFixture.randomService,
            fullFixture.strings,
            fullFixture.highscoresRepository);
        full.Start();
        for (int tick = 0; tick < 40; tick++)
        {
            full.Tick();
        }
        EXPECT_EQ(full.GetPlayer2Score(), 0U);
        EXPECT_EQ(full.GetPlayer1Score(), 0U);
    }

    TEST(PongTest, MaxScoreResetsScoresAtLimit)
    {
        SendFixture fixture;
        auto& settings = fixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings();
        settings.GetValue("Max Score")->SetInt(2);
        settings.GetValue("Ball Speed")->SetEnumIndex(2);
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        pong.Start();

        uint32_t maxSeen = 0;
        bool sawPoint = false;
        for (int tick = 0; tick < 60; tick++)
        {
            pong.Tick();
            if (pong.GetPlayer2Score() > 0U)
            {
                sawPoint = true;
            }
            maxSeen = std::max(maxSeen, pong.GetPlayer2Score());
        }
        EXPECT_TRUE(sawPoint);
        EXPECT_EQ(maxSeen, 1U);
    }

    TEST(PongTest, SoundSettingControlsBuzzerMessages)
    {
        SendFixture mutedFixture;
        mutedFixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Sound")->SetBool(false);
        mutedFixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Ball Speed")->SetEnumIndex(2);
        M21::Pong::Pong muted(
            mutedFixture.send,
            mutedFixture.randomService,
            mutedFixture.strings,
            mutedFixture.highscoresRepository);
        muted.Start();
        for (int tick = 0; tick < 20; tick++)
        {
            muted.Tick();
        }
        EXPECT_TRUE(mutedFixture.passiveBuzzerMessages.sent.empty());

        SendFixture soundFixture;
        soundFixture.highscoresRepository.EditPresets(
                M20::Applications::EApplicationId::Pong)
            .GetSelectedPreset().GetSettings()
            .GetValue("Ball Speed")->SetEnumIndex(2);
        M21::Pong::Pong sound(
            soundFixture.send,
            soundFixture.randomService,
            soundFixture.strings,
            soundFixture.highscoresRepository);
        sound.Start();
        for (int tick = 0; tick < 20; tick++)
        {
            sound.Tick();
        }
        EXPECT_FALSE(soundFixture.passiveBuzzerMessages.sent.empty());
    }

    TEST(PongTest, InputEventsDoNotChangeStateOrSendMessages)
    {
        SendFixture fixture;
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        pong.Start();
        fixture.i2cOutputMessages.Clear();
        fixture.sevenSegmentsMessages.Clear();
        fixture.ledStripsMessages.Clear();

        pong.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Left);
        pong.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        pong.OnSystemButtonChanged(true);

        EXPECT_EQ(
            pong.GetState(),
            M20::Applications::IApplication::EState::Running);
        EXPECT_TRUE(fixture.i2cOutputMessages.sent.empty());
        EXPECT_TRUE(fixture.sevenSegmentsMessages.sent.empty());
        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());
    }
}
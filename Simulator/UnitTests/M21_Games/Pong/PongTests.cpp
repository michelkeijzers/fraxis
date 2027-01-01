// @file PongTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M21_Games/Pong/Pong.hpp"
#include "../../../../main/M20_Applications/Games/Game.hpp"
#include "../../M20_Applications/TestSupport.hpp"
#include <algorithm>
#include <array>
#include <string>
#include <vector>

namespace M21::PongTests
{
    namespace
    {
        constexpr uint32_t LOW_MOVE_INTERVAL = 200U;
        constexpr uint32_t MEDIUM_MOVE_INTERVAL = 100U;
        constexpr uint32_t HIGH_MOVE_INTERVAL = 50U;

        void TickTimes(
            M21::Pong::Pong& pong,
            uint32_t numberOfTicks)
        {
            for (uint32_t tick = 0; tick < numberOfTicks; ++tick)
            {
                pong.Tick();
            }
        }

        std::string PaddedName(const std::string& name)
        {
            return name + std::string(20 - name.size(), ' ');
        }

        void SetIntSetting(
            M20::UnitTests::SendFixture& fixture,
            const char* name,
            int32_t value)
        {
            auto* setting = fixture.highscoresRepository
                .EditPresets(M20::Applications::EApplicationId::Pong)
                .GetSelectedPreset().GetSettings().GetValue(name);
            ASSERT_NE(setting, nullptr) << name;
            setting->SetInt(value);
        }

        void SetEnumSetting(
            M20::UnitTests::SendFixture& fixture,
            const char* name,
            uint8_t index)
        {
            auto* setting = fixture.highscoresRepository
                .EditPresets(M20::Applications::EApplicationId::Pong)
                .GetSelectedPreset().GetSettings().GetValue(name);
            ASSERT_NE(setting, nullptr) << name;
            setting->SetEnumIndex(index);
        }

        void SetBoolSetting(
            M20::UnitTests::SendFixture& fixture,
            const char* name,
            bool value)
        {
            auto* setting = fixture.highscoresRepository
                .EditPresets(M20::Applications::EApplicationId::Pong)
                .GetSelectedPreset().GetSettings().GetValue(name);
            ASSERT_NE(setting, nullptr) << name;
            setting->SetBool(value);
        }

        void SetStringSetting(
            M20::UnitTests::SendFixture& fixture,
            const char* name,
            std::string_view value)
        {
            auto* setting = fixture.highscoresRepository
                .EditPresets(M20::Applications::EApplicationId::Pong)
                .GetSelectedPreset().GetSettings().GetValue(name);
            ASSERT_NE(setting, nullptr) << name;
            setting->SetString(value);
        }

        std::string LastLcdLine(
            const M20::UnitTests::SendFixture& fixture,
            uint8_t lineNumber)
        {
            using Message = M30::I2c::I2cOutputQueue::Message;
            const auto& messages = fixture.i2cOutputMessages.sent;
            for (auto it = messages.rbegin(); it != messages.rend(); ++it)
            {
                if ((it->type == Message::EType::Lcd2004Line) &&
                    (it->lcd2004Line.number == lineNumber))
                {
                    return std::string(it->lcd2004Line.content.data());
                }
            }
            return {};
        }

        using Frame = std::array<uint8_t, 16U * 16U * 3U>;

        Frame BuildMatrixFrame(
            const M20::UnitTests::SendFixture& fixture,
            M30::Types::ELedPanelId panelId)
        {
            using Message = M30::LedStrips::LedStripsQueue::Message;
            Frame frame{};
            for (const auto& message : fixture.ledStripsMessages.sent)
            {
                if ((message.type != Message::EType::Pixel) ||
                    (message.pixel.panelId != panelId))
                {
                    continue;
                }
                const size_t index =
                    ((static_cast<size_t>(message.pixel.yPosition) * 16U) +
                        message.pixel.xPosition) * 3U;
                frame[index] = message.pixel.red;
                frame[index + 1U] = message.pixel.green;
                frame[index + 2U] = message.pixel.blue;
            }
            return frame;
        }

        struct PanelEvent
        {
            uint8_t type;
            uint8_t x;
            uint8_t y;
            uint8_t red;
            uint8_t green;
            uint8_t blue;
        };

        std::vector<PanelEvent> PanelEvents(
            const M20::UnitTests::SendFixture& fixture,
            M30::Types::ELedPanelId panelId)
        {
            using Message = M30::LedStrips::LedStripsQueue::Message;
            std::vector<PanelEvent> events;
            for (const auto& message : fixture.ledStripsMessages.sent)
            {
                if (message.type == Message::EType::Pixel)
                {
                    if (message.pixel.panelId == panelId)
                    {
                        events.push_back(PanelEvent{
                            static_cast<uint8_t>(message.type),
                            message.pixel.xPosition,
                            message.pixel.yPosition,
                            message.pixel.red,
                            message.pixel.green,
                            message.pixel.blue });
                    }
                }
                else if ((message.type == Message::EType::FrameReady) &&
                    (message.frameReady.panelId == panelId))
                {
                    events.push_back(PanelEvent{
                        static_cast<uint8_t>(message.type),
                        0U, 0U, 0U, 0U, 0U });
                }
            }
            return events;
        }

        void ExpectSamePanelEvents(
            const M20::UnitTests::SendFixture& fixture)
        {
            const auto first =
                PanelEvents(fixture, M30::Types::ELedPanelId::MatrixPlayer1);
            const auto second =
                PanelEvents(fixture, M30::Types::ELedPanelId::MatrixPlayer2);
            ASSERT_EQ(first.size(), second.size());
            for (size_t index = 0; index < first.size(); index++)
            {
                EXPECT_EQ(first[index].type, second[index].type);
                EXPECT_EQ(first[index].x, second[index].x);
                EXPECT_EQ(first[index].y, second[index].y);
                EXPECT_EQ(first[index].red, second[index].red);
                EXPECT_EQ(first[index].green, second[index].green);
                EXPECT_EQ(first[index].blue, second[index].blue);
            }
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

        EXPECT_EQ(pong.GetPlayer1Score(), 0U);
        EXPECT_EQ(pong.GetPlayer2Score(), 0U);
        EXPECT_EQ(pong.GetMaxScore(), 11);
        EXPECT_EQ(pong.GetPaddleSize(), 2U);
        EXPECT_EQ(pong.GetBallX(), 8);
        EXPECT_EQ(pong.GetBallY(), 8);
        EXPECT_EQ(pong.GetPlayer1Lives(), 0U);
        EXPECT_EQ(pong.GetPlayer2Lives(), 0U);
        EXPECT_EQ(pong.GetRemainingSeconds(), 0U);
        EXPECT_EQ(pong.GetWinner(), 0U);
        EXPECT_FALSE(pong.IsGameOver());
        EXPECT_TRUE(pong.IsSoundEnabled());
        EXPECT_EQ(pong.GetVolumePercentage(), 50U);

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

        // A full 16x16 frame is sent to both matrices.
        EXPECT_EQ(fixture.ledStripsMessages.sent.size(), 514U);
        ExpectSamePanelEvents(fixture);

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
        fixture.ledStripsMessages.Clear();

        // Default Medium speed moves every 100 ms.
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
        SetStringSetting(fixture, "Player Name", "ACE");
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

    TEST(PongTest, BothMatricesShowTheSameFrame)
    {
        SendFixture fixture;
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        pong.Start();

        ExpectSamePanelEvents(fixture);
        Frame first =
            BuildMatrixFrame(fixture, M30::Types::ELedPanelId::MatrixPlayer1);
        const Frame second =
            BuildMatrixFrame(fixture, M30::Types::ELedPanelId::MatrixPlayer2);
        EXPECT_EQ(first, second);

        auto colorAt = [](const Frame& frame, uint8_t x, uint8_t y)
        {
            const size_t index =
                ((static_cast<size_t>(y) * 16U) + x) * 3U;
            return std::array<uint8_t, 3>{
                frame[index], frame[index + 1U], frame[index + 2U] };
        };
        EXPECT_EQ(colorAt(first, 0U, 7U),
            (std::array<uint8_t, 3>{ 0U, 255U, 0U }));
        EXPECT_EQ(colorAt(first, 0U, 8U),
            (std::array<uint8_t, 3>{ 0U, 255U, 0U }));
        EXPECT_EQ(colorAt(first, 15U, 7U),
            (std::array<uint8_t, 3>{ 0U, 128U, 255U }));
        EXPECT_EQ(colorAt(first, 15U, 8U),
            (std::array<uint8_t, 3>{ 0U, 128U, 255U }));
        EXPECT_EQ(colorAt(first, 8U, 7U),
            (std::array<uint8_t, 3>{ 255U, 255U, 255U }));

        // After a ball move, both matrices still receive the same changes.
        fixture.ledStripsMessages.Clear();
        TickTimes(pong, MEDIUM_MOVE_INTERVAL - 1U);
        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());
        pong.Tick();
        EXPECT_EQ(pong.GetBallX(), 7);
        EXPECT_EQ(pong.GetBallY(), 9);
        ExpectSamePanelEvents(fixture);
        first =
            BuildMatrixFrame(fixture, M30::Types::ELedPanelId::MatrixPlayer1);
        const Frame moved =
            BuildMatrixFrame(fixture, M30::Types::ELedPanelId::MatrixPlayer2);
        EXPECT_EQ(first, moved);
        EXPECT_EQ(colorAt(first, 8U, 7U),
            (std::array<uint8_t, 3>{ 0U, 0U, 0U }));
        EXPECT_EQ(colorAt(first, 7U, 6U),
            (std::array<uint8_t, 3>{ 255U, 255U, 255U }));
    }

    TEST(PongTest, BallSpeedChangesMoveRate)
    {
        SendFixture slowFixture;
        SetEnumSetting(slowFixture, "Ball Speed", 0U);
        M21::Pong::Pong slow(
            slowFixture.send,
            slowFixture.randomService,
            slowFixture.strings,
            slowFixture.highscoresRepository);
        slow.Start();
        TickTimes(slow, LOW_MOVE_INTERVAL - 1U);
        EXPECT_EQ(slow.GetBallX(), 8);
        slow.Tick();
        EXPECT_EQ(slow.GetBallX(), 7);

        SendFixture normalFixture;
        M21::Pong::Pong normal(
            normalFixture.send,
            normalFixture.randomService,
            normalFixture.strings,
            normalFixture.highscoresRepository);
        normal.Start();
        TickTimes(normal, MEDIUM_MOVE_INTERVAL - 1U);
        EXPECT_EQ(normal.GetBallX(), 8);
        normal.Tick();
        EXPECT_EQ(normal.GetBallX(), 7);

        SendFixture fastFixture;
        SetEnumSetting(fastFixture, "Ball Speed", 2U);
        M21::Pong::Pong fast(
            fastFixture.send,
            fastFixture.randomService,
            fastFixture.strings,
            fastFixture.highscoresRepository);
        fast.Start();
        TickTimes(fast, HIGH_MOVE_INTERVAL - 1U);
        EXPECT_EQ(fast.GetBallX(), 8);
        fast.Tick();
        EXPECT_EQ(fast.GetBallX(), 7);
    }

    TEST(PongTest, DynamicBallSpeedIncreasesAfterPaddleHit)
    {
        SendFixture fixture;
        SetEnumSetting(fixture, "Ball Speed", 3U);
        SetEnumSetting(fixture, "Paddle Size", 0U);
        SetIntSetting(fixture, "Target Score", 0);
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        pong.Start();
        ASSERT_EQ(pong.GetPaddleSize(), 1U);

        // Move player 1's paddle to where the ball returns to the left edge.
        for (int step = 0; step < 6; step++)
        {
            pong.OnJoystickDirectionChanged(
                M30::Types::EJoystickId::Player1,
                M30::Types::EJoystickDirection::Down);
        }
        ASSERT_EQ(pong.GetPaddle1Top(), 13U);

        // Dynamic starts at Medium speed (one move every 100 ms).
        TickTimes(pong, 9U * MEDIUM_MOVE_INTERVAL);
        // Move 9 hits the paddle at (0, 13).
        EXPECT_EQ(pong.GetBallX(), 0);
        EXPECT_EQ(pong.GetBallY(), 13);
        // High speed moves the ball every 50 ms after the hit.
        TickTimes(pong, HIGH_MOVE_INTERVAL - 1U);
        EXPECT_EQ(pong.GetBallX(), 0);
        pong.Tick();
        EXPECT_EQ(pong.GetBallX(), 1);
        EXPECT_EQ(pong.GetBallY(), 12);
    }

    TEST(PongTest, JoysticksMoveTheirOwnPaddle)
    {
        SendFixture fixture;
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        pong.Start();
        ASSERT_EQ(pong.GetPaddle1Top(), 7U);
        ASSERT_EQ(pong.GetPaddle2Top(), 7U);

        pong.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Up);
        EXPECT_EQ(pong.GetPaddle1Top(), 6U);
        EXPECT_EQ(pong.GetPaddle2Top(), 7U);
        pong.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Down);
        pong.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Down);
        EXPECT_EQ(pong.GetPaddle1Top(), 8U);

        pong.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::Down);
        EXPECT_EQ(pong.GetPaddle2Top(), 8U);
        EXPECT_EQ(pong.GetPaddle1Top(), 8U);
        pong.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::Up);
        EXPECT_EQ(pong.GetPaddle2Top(), 7U);

        for (int step = 0; step < 20; step++)
        {
            pong.OnJoystickDirectionChanged(
                M30::Types::EJoystickId::Player1,
                M30::Types::EJoystickDirection::Up);
        }
        EXPECT_EQ(pong.GetPaddle1Top(), 0U);
        for (int step = 0; step < 20; step++)
        {
            pong.OnJoystickDirectionChanged(
                M30::Types::EJoystickId::Player2,
                M30::Types::EJoystickDirection::Down);
        }
        EXPECT_EQ(pong.GetPaddle2Top(), 14U);

        pong.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Left);
        pong.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::Right);
        EXPECT_EQ(pong.GetPaddle1Top(), 0U);
        EXPECT_EQ(pong.GetPaddle2Top(), 14U);
    }

    TEST(PongTest, TargetScoreEndsGameWithWinnerAndHighscore)
    {
        SendFixture fixture;
        SetIntSetting(fixture, "Target Score", 1);
        SetEnumSetting(fixture, "Ball Speed", 2U);
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        pong.Start();

        // The default paddle misses the ball at the left edge.
        TickTimes(pong, 9U * HIGH_MOVE_INTERVAL);

        EXPECT_TRUE(pong.IsGameOver());
        EXPECT_EQ(pong.GetWinner(), 2U);
        EXPECT_EQ(pong.GetPlayer2Score(), 1U);
        EXPECT_EQ(pong.GetPlayer1Score(), 0U);
        ASSERT_TRUE(pong.GetPendingHighscore().has_value());
        EXPECT_EQ(*pong.GetPendingHighscore(), 1U);
        EXPECT_EQ(LastLcdLine(fixture, 2U), PaddedName("PLAYER 2 WINS"));

        const int8_t ballX = pong.GetBallX();
        const int8_t ballY = pong.GetBallY();
        for (int tick = 0; tick < 5; tick++)
        {
            pong.Tick();
        }
        EXPECT_EQ(pong.GetBallX(), ballX);
        EXPECT_EQ(pong.GetBallY(), ballY);
        EXPECT_EQ(pong.GetPlayer2Score(), 1U);
    }

    TEST(PongTest, MaxLivesEndsGameWhenLivesRunOut)
    {
        SendFixture fixture;
        SetIntSetting(fixture, "Target Score", 0);
        SetIntSetting(fixture, "Max Lives", 2);
        SetEnumSetting(fixture, "Ball Speed", 2U);
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        pong.Start();
        ASSERT_EQ(pong.GetPlayer1Lives(), 2U);
        ASSERT_EQ(pong.GetPlayer2Lives(), 2U);

        TickTimes(pong, 9U * HIGH_MOVE_INTERVAL);
        EXPECT_EQ(pong.GetPlayer1Lives(), 1U);
        EXPECT_FALSE(pong.IsGameOver());
        EXPECT_EQ(pong.GetPlayer2Score(), 1U);

        TickTimes(pong, 9U * HIGH_MOVE_INTERVAL);
        EXPECT_EQ(pong.GetPlayer1Lives(), 0U);
        EXPECT_TRUE(pong.IsGameOver());
        EXPECT_EQ(pong.GetWinner(), 2U);
        EXPECT_EQ(pong.GetPlayer2Score(), 2U);
        ASSERT_TRUE(pong.GetPendingHighscore().has_value());
        EXPECT_EQ(*pong.GetPendingHighscore(), 2U);
        EXPECT_EQ(LastLcdLine(fixture, 2U), PaddedName("PLAYER 2 WINS"));
    }

    TEST(PongTest, UnlimitedSettingsKeepGameRunning)
    {
        SendFixture fixture;
        SetIntSetting(fixture, "Target Score", 0);
        SetIntSetting(fixture, "Max Lives", 0);
        SetIntSetting(fixture, "Timed", 0);
        SetEnumSetting(fixture, "Ball Speed", 2U);
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        pong.Start();

        TickTimes(pong, 1000U);
        EXPECT_FALSE(pong.IsGameOver());
        EXPECT_EQ(pong.GetWinner(), 0U);
        EXPECT_GT(pong.GetPlayer2Score(), 1U);
        EXPECT_EQ(pong.GetPlayer1Lives(), 0U);
        EXPECT_EQ(pong.GetPlayer2Lives(), 0U);
        EXPECT_FALSE(pong.GetPendingHighscore().has_value());
    }

    TEST(PongTest, TimedShowsRemainingSecondsAndEndsGame)
    {
        SendFixture fixture;
        SetIntSetting(fixture, "Target Score", 0);
        SetIntSetting(fixture, "Timed", 10);
        SetEnumSetting(fixture, "Ball Speed", 0U);
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        pong.Start();
        fixture.sevenSegmentsMessages.Clear();

        pong.Tick();
        bool sawTime = false;
        for (const auto& message : fixture.sevenSegmentsMessages.sent)
        {
            if (message.type == M30::SevenSegmentsDisplays::
                    SevenSegmentsDisplaysQueue::Message::EType::Tm1637Time)
            {
                sawTime = true;
                EXPECT_EQ(
                    message.tm1637Time.id,
                    M30::Types::ETm1637Id::CentralPanel);
                EXPECT_EQ(message.tm1637Time.first, 0U);
                EXPECT_EQ(message.tm1637Time.second, 10U);
            }
        }
        EXPECT_TRUE(sawTime);

        for (int tick = 1; tick < 1000; tick++)
        {
            fixture.sevenSegmentsMessages.Clear();
            fixture.ledStripsMessages.Clear();
            pong.Tick();
        }
        EXPECT_EQ(pong.GetRemainingSeconds(), 9U);
        EXPECT_FALSE(pong.IsGameOver());

        for (int tick = 1000; tick < 10000; tick++)
        {
            fixture.sevenSegmentsMessages.Clear();
            fixture.ledStripsMessages.Clear();
            pong.Tick();
        }
        EXPECT_EQ(pong.GetRemainingSeconds(), 0U);
        EXPECT_TRUE(pong.IsGameOver());
        EXPECT_EQ(pong.GetWinner(), 2U);
        EXPECT_GT(pong.GetPlayer2Score(), 0U);
        ASSERT_TRUE(pong.GetPendingHighscore().has_value());
        EXPECT_EQ(*pong.GetPendingHighscore(), pong.GetPlayer2Score());
        EXPECT_EQ(LastLcdLine(fixture, 2U), PaddedName("PLAYER 2 WINS"));
    }

    TEST(PongTest, OpeningPlaysShortBeepAndStops)
    {
        SendFixture fixture;
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        pong.Start();

        using Message = M30::PassiveBuzzer::PassiveBuzzerQueue::Message;
        const auto& messages = fixture.passiveBuzzerMessages.sent;
        ASSERT_EQ(messages.size(), 3U);
        EXPECT_TRUE(messages[0].type == Message::EType::SetDutyCycle);
        EXPECT_EQ(messages[0].setDutyCycle.dutyCyclePercentage, 50U);
        EXPECT_TRUE(messages[1].type == Message::EType::SetFrequency);
        EXPECT_EQ(messages[1].setFrequency.frequency, 880U);
        EXPECT_TRUE(messages[2].type == Message::EType::Play);

        // The beep stays on for a short time, then stops.
        for (int tick = 0; tick < 10; tick++)
        {
            pong.Tick();
        }
        const auto& early = fixture.passiveBuzzerMessages.sent;
        EXPECT_FALSE(std::any_of(early.begin(), early.end(),
            [](const Message& message)
            {
                return message.type == Message::EType::Stop;
            }));

        for (int tick = 0; tick < 200; tick++)
        {
            pong.Tick();
        }
        const auto& late = fixture.passiveBuzzerMessages.sent;
        EXPECT_TRUE(std::any_of(late.begin(), late.end(),
            [](const Message& message)
            {
                return message.type == Message::EType::Stop;
            }));
    }

    TEST(PongTest, PauseAndStopEndARunningTone)
    {
        SendFixture fixture;
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        using Message = M30::PassiveBuzzer::PassiveBuzzerQueue::Message;
        auto hasStop = [&fixture]()
        {
            const auto& messages = fixture.passiveBuzzerMessages.sent;
            return std::any_of(messages.begin(), messages.end(),
                [](const Message& message)
                {
                    return message.type == Message::EType::Stop;
                });
        };

        pong.Start();
        ASSERT_EQ(fixture.passiveBuzzerMessages.sent.size(), 3U);
        EXPECT_FALSE(hasStop());

        // Pause stops the opening beep right away.
        pong.Pause();
        ASSERT_EQ(fixture.passiveBuzzerMessages.sent.size(), 4U);
        EXPECT_TRUE(fixture.passiveBuzzerMessages.sent[3].type ==
            Message::EType::Stop);

        // No tone is active after resume, so a second pause sends nothing.
        pong.Resume();
        fixture.passiveBuzzerMessages.Clear();
        pong.Pause();
        EXPECT_TRUE(fixture.passiveBuzzerMessages.sent.empty());

        // Stop also ends a running tone.
        pong.Resume();
        pong.Start();
        ASSERT_EQ(fixture.passiveBuzzerMessages.sent.size(), 3U);
        EXPECT_FALSE(hasStop());
        pong.Stop();
        ASSERT_EQ(fixture.passiveBuzzerMessages.sent.size(), 4U);
        EXPECT_TRUE(fixture.passiveBuzzerMessages.sent[3].type ==
            Message::EType::Stop);
    }

    TEST(PongTest, OpeningIsSilentWhenSoundIsOff)
    {
        SendFixture fixture;
        SetBoolSetting(fixture, "Sound", false);
        M21::Pong::Pong pong(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        pong.Start();
        for (int tick = 0; tick < 200; tick++)
        {
            pong.Tick();
        }
        EXPECT_TRUE(fixture.passiveBuzzerMessages.sent.empty());
    }

    TEST(PongTest, SoundSettingControlsBuzzerMessages)
    {
        SendFixture mutedFixture;
        SetBoolSetting(mutedFixture, "Sound", false);
        SetEnumSetting(mutedFixture, "Ball Speed", 2U);
        M21::Pong::Pong muted(
            mutedFixture.send,
            mutedFixture.randomService,
            mutedFixture.strings,
            mutedFixture.highscoresRepository);
        muted.Start();
        mutedFixture.passiveBuzzerMessages.Clear();
        TickTimes(muted, 8U * HIGH_MOVE_INTERVAL);
        EXPECT_TRUE(mutedFixture.passiveBuzzerMessages.sent.empty());

        SendFixture soundFixture;
        SetEnumSetting(soundFixture, "Ball Speed", 2U);
        M21::Pong::Pong sound(
            soundFixture.send,
            soundFixture.randomService,
            soundFixture.strings,
            soundFixture.highscoresRepository);
        sound.Start();
        soundFixture.passiveBuzzerMessages.Clear();
        TickTimes(sound, 8U * HIGH_MOVE_INTERVAL);
        EXPECT_FALSE(soundFixture.passiveBuzzerMessages.sent.empty());
    }

    TEST(PongTest, VolumeSettingControlsBuzzerDutyCycle)
    {
        struct VolumeCase
        {
            uint8_t index;
            uint8_t expectedDutyCycle;
        };
        const std::array<VolumeCase, 3> cases{{
            { 0U, 10U },
            { 1U, 25U },
            { 2U, 50U }
        }};

        for (const VolumeCase& volumeCase : cases)
        {
            SendFixture fixture;
            SetEnumSetting(fixture, "Volume", volumeCase.index);
            M21::Pong::Pong pong(
                fixture.send,
                fixture.randomService,
                fixture.strings,
                fixture.highscoresRepository);

            pong.Start();
            EXPECT_EQ(
                pong.GetVolumePercentage(), volumeCase.expectedDutyCycle);

            using Message = M30::PassiveBuzzer::PassiveBuzzerQueue::Message;
            const auto& messages = fixture.passiveBuzzerMessages.sent;
            ASSERT_EQ(messages.size(), 3U);
            EXPECT_TRUE(messages[0].type == Message::EType::SetDutyCycle);
            EXPECT_EQ(
                messages[0].setDutyCycle.dutyCyclePercentage,
                volumeCase.expectedDutyCycle);
            EXPECT_TRUE(messages[1].type == Message::EType::SetFrequency);
            EXPECT_TRUE(messages[2].type == Message::EType::Play);
        }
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

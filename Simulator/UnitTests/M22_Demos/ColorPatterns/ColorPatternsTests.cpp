// @file ColorPatternsTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M22_Demos/ColorPatterns/ColorPatterns.hpp"
#include "../../M20_Applications/TestSupport.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace M22::ColorPatternsTests
{
    namespace
    {
        using M20::UnitTests::SendFixture;
        using ColorPatterns = M22::ColorPatterns::ColorPatterns;
        using EPattern = ColorPatterns::EPattern;
        using EPalette = ColorPatterns::EPalette;
        using EDensity = ColorPatterns::EDensity;
        using EDirection = ColorPatterns::EDirection;
        using LedStripsMessage = M30::LedStrips::LedStripsQueue::Message;
        using I2cMessage = M30::I2c::I2cOutputQueue::Message;

        constexpr uint8_t MATRIX_SIZE = 16U;
        constexpr uint8_t STRIP_WIDTH = 72U;
        constexpr uint8_t STRIP_HEIGHT = 5U;
        constexpr size_t MATRIX_FRAME_SIZE =
            MATRIX_SIZE * MATRIX_SIZE * 3U;
        constexpr size_t STRIP_FRAME_SIZE =
            STRIP_WIDTH * STRIP_HEIGHT * 3U;
        constexpr uint32_t FRAME_MESSAGE_COUNT = 875U;

        using MatrixFrame = std::array<uint8_t, MATRIX_FRAME_SIZE>;
        using StripFrame = std::array<uint8_t, STRIP_FRAME_SIZE>;

        void SetEnumSetting(
            SendFixture& fixture,
            const char* name,
            uint8_t index)
        {
            auto* setting = fixture.highscoresRepository
                .EditPresets(M20::Applications::EApplicationId::ColorPatterns)
                .GetSelectedPreset().GetSettings().GetValue(name);
            ASSERT_NE(setting, nullptr) << name;
            setting->SetEnumIndex(index);
        }

        void SetIntSetting(
            SendFixture& fixture,
            const char* name,
            int32_t value)
        {
            auto* setting = fixture.highscoresRepository
                .EditPresets(M20::Applications::EApplicationId::ColorPatterns)
                .GetSelectedPreset().GetSettings().GetValue(name);
            ASSERT_NE(setting, nullptr) << name;
            setting->SetInt(value);
        }

        std::string LastLcdLine(
            const SendFixture& fixture,
            uint8_t lineNumber)
        {
            const auto& messages = fixture.i2cOutputMessages.sent;
            for (auto it = messages.rbegin(); it != messages.rend(); ++it)
            {
                if ((it->type == I2cMessage::EType::Lcd2004Line) &&
                    (it->lcd2004Line.number == lineNumber))
                {
                    return std::string(it->lcd2004Line.content.data());
                }
            }
            return {};
        }

        std::string Padded(const std::string& text)
        {
            return text + std::string(20U - text.size(), ' ');
        }

        MatrixFrame BuildMatrixFrame(
            const SendFixture& fixture,
            M30::Types::ELedPanelId panelId)
        {
            MatrixFrame frame{};
            for (const auto& message : fixture.ledStripsMessages.sent)
            {
                if ((message.type != LedStripsMessage::EType::Pixel) ||
                    (message.pixel.panelId != panelId))
                {
                    continue;
                }
                const size_t index =
                    ((static_cast<size_t>(message.pixel.yPosition) *
                        MATRIX_SIZE) +
                        message.pixel.xPosition) * 3U;
                frame[index] = message.pixel.red;
                frame[index + 1U] = message.pixel.green;
                frame[index + 2U] = message.pixel.blue;
            }
            return frame;
        }

        StripFrame BuildStripFrame(const SendFixture& fixture)
        {
            StripFrame frame{};
            for (const auto& message : fixture.ledStripsMessages.sent)
            {
                if ((message.type != LedStripsMessage::EType::Pixel) ||
                    (message.pixel.panelId !=
                        M30::Types::ELedPanelId::Strips5x72))
                {
                    continue;
                }
                const size_t index =
                    ((static_cast<size_t>(message.pixel.yPosition) *
                        STRIP_WIDTH) +
                        message.pixel.xPosition) * 3U;
                frame[index] = message.pixel.red;
                frame[index + 1U] = message.pixel.green;
                frame[index + 2U] = message.pixel.blue;
            }
            return frame;
        }

        uint64_t ChannelSum(const MatrixFrame& frame)
        {
            uint64_t sum = 0U;
            for (const uint8_t channel : frame)
            {
                sum += channel;
            }
            return sum;
        }

        uint64_t ChannelSum(const StripFrame& frame)
        {
            uint64_t sum = 0U;
            for (const uint8_t channel : frame)
            {
                sum += channel;
            }
            return sum;
        }

        std::vector<uint8_t> PanelEventBytes(
            const SendFixture& fixture,
            M30::Types::ELedPanelId panelId)
        {
            std::vector<uint8_t> events;
            for (const auto& message : fixture.ledStripsMessages.sent)
            {
                if (message.type == LedStripsMessage::EType::Pixel)
                {
                    if (message.pixel.panelId == panelId)
                    {
                        events.push_back(1U);
                        events.push_back(message.pixel.xPosition);
                        events.push_back(message.pixel.yPosition);
                        events.push_back(message.pixel.red);
                        events.push_back(message.pixel.green);
                        events.push_back(message.pixel.blue);
                    }
                }
                else if ((message.type ==
                        LedStripsMessage::EType::FrameReady) &&
                    (message.frameReady.panelId == panelId))
                {
                    events.push_back(2U);
                }
            }
            return events;
        }

        void TickTimes(ColorPatterns& app, uint32_t numberOfTicks)
        {
            for (uint32_t tick = 0U; tick < numberOfTicks; ++tick)
            {
                app.Tick();
            }
        }

        void ClearQueues(SendFixture& fixture)
        {
            fixture.i2cOutputMessages.Clear();
            fixture.ledStripsMessages.Clear();
        }
    }

    TEST(ColorPatternsTest, ConstructorInitializesApplicationState)
    {
        SendFixture fixture;
        ColorPatterns app(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        EXPECT_EQ(
            app.GetState(),
            M20::Applications::IApplication::EState::Idle);
        EXPECT_NE(
            dynamic_cast<M20::Applications::Application*>(&app),
            nullptr);
        EXPECT_EQ(&app.GetSend(), &fixture.send);
        EXPECT_EQ(&app.GetRandom(), &fixture.randomService);
        EXPECT_TRUE(app.GetPattern() == EPattern::Rainbow);
        EXPECT_TRUE(app.GetPalette() == EPalette::Spectrum);
        EXPECT_EQ(app.GetSpeedPercent(), 100U);
        EXPECT_TRUE(app.GetDensity() == EDensity::Medium);
        EXPECT_TRUE(app.GetDirection() == EDirection::Forward);
        EXPECT_EQ(app.GetBrightness(), 100U);
        EXPECT_EQ(app.GetAutoCycleSeconds(), 0U);
        EXPECT_FALSE(app.IsPaused());
    }

    TEST(ColorPatternsTest, StartAppliesBrightnessRendersPanelsAndUpdatesLcd)
    {
        SendFixture fixture;
        ColorPatterns app(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        app.Start();

        EXPECT_EQ(
            app.GetState(),
            M20::Applications::IApplication::EState::Running);
        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 8U);
        EXPECT_EQ(LastLcdLine(fixture, 0U), Padded("PATTERN: Rainbow"));
        EXPECT_EQ(LastLcdLine(fixture, 1U), Padded("PALETTE: Spectrum"));
        EXPECT_EQ(LastLcdLine(fixture, 2U),
            Padded("SPEED: 100% DENS: 2"));
        EXPECT_EQ(LastLcdLine(fixture, 3U),
            std::string(" [J2-Btn: Randomize]"));

        const auto& messages = fixture.ledStripsMessages.sent;
        ASSERT_EQ(messages.size(), 1U + FRAME_MESSAGE_COUNT);
        EXPECT_EQ(messages[0].type, LedStripsMessage::EType::Brightness);
        EXPECT_EQ(messages[0].brightness.percentage, 100U);
        EXPECT_EQ(messages[1].type, LedStripsMessage::EType::Pixel);
        EXPECT_EQ(
            messages[1].pixel.panelId,
            M30::Types::ELedPanelId::Strips5x72);

        const MatrixFrame matrix1 =
            BuildMatrixFrame(fixture, M30::Types::ELedPanelId::MatrixPlayer1);
        const MatrixFrame matrix2 =
            BuildMatrixFrame(fixture, M30::Types::ELedPanelId::MatrixPlayer2);
        const StripFrame strip = BuildStripFrame(fixture);
        EXPECT_EQ(matrix1, matrix2);
        EXPECT_GT(ChannelSum(matrix1), 0U);
        EXPECT_GT(ChannelSum(strip), 0U);
        EXPECT_EQ(
            PanelEventBytes(
                fixture, M30::Types::ELedPanelId::MatrixPlayer1),
            PanelEventBytes(
                fixture, M30::Types::ELedPanelId::MatrixPlayer2));
    }

    TEST(ColorPatternsTest, TickRendersAtSpeedIntervalAndPauseStopsFrames)
    {
        SendFixture fixture;
        ColorPatterns app(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        app.Tick();
        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());

        app.Start();
        ClearQueues(fixture);
        TickTimes(app, 49U);
        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());
        app.Tick();
        EXPECT_EQ(fixture.ledStripsMessages.sent.size(), FRAME_MESSAGE_COUNT);

        ClearQueues(fixture);
        app.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        EXPECT_TRUE(app.IsPaused());
        EXPECT_EQ(LastLcdLine(fixture, 3U),
            std::string(" [PAUSED] J1: Resume"));
        ClearQueues(fixture);
        TickTimes(app, 100U);
        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());

        app.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        EXPECT_FALSE(app.IsPaused());
        EXPECT_EQ(LastLcdLine(fixture, 3U),
            std::string(" [J2-Btn: Randomize]"));
        EXPECT_EQ(fixture.ledStripsMessages.sent.size(), FRAME_MESSAGE_COUNT);
    }

    TEST(ColorPatternsTest, AppliesSettingsFromSelectedPreset)
    {
        SendFixture fixture;
        SetEnumSetting(fixture, "Pattern Type", 1U);
        SetEnumSetting(fixture, "Color Palette", 3U);
        SetIntSetting(fixture, "Animation Speed", 150);
        SetEnumSetting(fixture, "Pattern Density", 3U);
        SetEnumSetting(fixture, "Direction", 2U);
        SetIntSetting(fixture, "Brightness", 50);
        SetEnumSetting(fixture, "Auto-Cycle", 1U);

        ColorPatterns app(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        app.Start();

        EXPECT_TRUE(app.GetPattern() == EPattern::Plasma);
        EXPECT_TRUE(app.GetPalette() == EPalette::Neon);
        EXPECT_EQ(app.GetSpeedPercent(), 150U);
        EXPECT_TRUE(app.GetDensity() == EDensity::Ultra);
        EXPECT_TRUE(app.GetDirection() == EDirection::Bounce);
        EXPECT_EQ(app.GetBrightness(), 50U);
        EXPECT_EQ(app.GetAutoCycleSeconds(), 5U);
        EXPECT_EQ(fixture.ledStripsMessages.sent[0].brightness.percentage, 50U);
        EXPECT_EQ(LastLcdLine(fixture, 0U), Padded("PATTERN: Plasma"));
        EXPECT_EQ(LastLcdLine(fixture, 1U), Padded("PALETTE: Neon"));
        EXPECT_EQ(LastLcdLine(fixture, 2U),
            Padded("SPEED: 150% DENS: 4"));

        const MatrixFrame matrix =
            BuildMatrixFrame(fixture, M30::Types::ELedPanelId::MatrixPlayer1);
        const StripFrame strip = BuildStripFrame(fixture);
        EXPECT_GT(ChannelSum(matrix), 0U);
        EXPECT_GT(ChannelSum(strip), 0U);
        for (size_t index = 0U; index < matrix.size(); ++index)
        {
            EXPECT_LE(matrix[index], 127U);
        }
        for (size_t index = 0U; index < strip.size(); ++index)
        {
            EXPECT_LE(strip[index], 127U);
        }
    }

    TEST(ColorPatternsTest, JoysticksChangePatternPaletteSpeedAndDensity)
    {
        SendFixture fixture;
        ColorPatterns app(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        app.Start();

        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Down);
        EXPECT_TRUE(app.GetPattern() == EPattern::Plasma);
        EXPECT_EQ(LastLcdLine(fixture, 0U), Padded("PATTERN: Plasma"));

        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Up);
        EXPECT_TRUE(app.GetPattern() == EPattern::Rainbow);

        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Left);
        EXPECT_TRUE(app.GetPalette() == EPalette::Cyberpunk);
        EXPECT_EQ(LastLcdLine(fixture, 1U), Padded("PALETTE: Cyberpunk"));

        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Right);
        EXPECT_TRUE(app.GetPalette() == EPalette::Spectrum);

        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::Up);
        EXPECT_EQ(app.GetSpeedPercent(), 110U);
        EXPECT_EQ(LastLcdLine(fixture, 2U),
            Padded("SPEED: 110% DENS: 2"));

        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::Down);
        EXPECT_EQ(app.GetSpeedPercent(), 100U);

        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::Left);
        EXPECT_TRUE(app.GetDensity() == EDensity::Low);
        EXPECT_EQ(LastLcdLine(fixture, 2U),
            Padded("SPEED: 100% DENS: 1"));

        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::Right);
        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::Right);
        EXPECT_TRUE(app.GetDensity() == EDensity::High);
        EXPECT_EQ(LastLcdLine(fixture, 2U),
            Padded("SPEED: 100% DENS: 3"));
    }

    TEST(ColorPatternsTest, SpeedClampsToDocumentedRange)
    {
        SendFixture fixture;
        ColorPatterns app(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        app.Start();

        for (int step = 0; step < 30; ++step)
        {
            app.OnJoystickDirectionChanged(
                M30::Types::EJoystickId::Player2,
                M30::Types::EJoystickDirection::Down);
        }
        EXPECT_EQ(app.GetSpeedPercent(), 10U);
        EXPECT_EQ(LastLcdLine(fixture, 2U),
            Padded("SPEED: 10% DENS: 2"));

        for (int step = 0; step < 30; ++step)
        {
            app.OnJoystickDirectionChanged(
                M30::Types::EJoystickId::Player2,
                M30::Types::EJoystickDirection::Up);
        }
        EXPECT_EQ(app.GetSpeedPercent(), 200U);
        EXPECT_EQ(LastLcdLine(fixture, 2U),
            Padded("SPEED: 200% DENS: 2"));
    }

    TEST(ColorPatternsTest, SpeedChangesFrameRate)
    {
        SendFixture fastFixture;
        SetIntSetting(fastFixture, "Animation Speed", 200);
        ColorPatterns fast(
            fastFixture.send,
            fastFixture.randomService,
            fastFixture.strings,
            fastFixture.highscoresRepository);
        fast.Start();
        ClearQueues(fastFixture);
        TickTimes(fast, 24U);
        EXPECT_TRUE(fastFixture.ledStripsMessages.sent.empty());
        fast.Tick();
        EXPECT_EQ(
            fastFixture.ledStripsMessages.sent.size(), FRAME_MESSAGE_COUNT);

        SendFixture slowFixture;
        SetIntSetting(slowFixture, "Animation Speed", 10);
        ColorPatterns slow(
            slowFixture.send,
            slowFixture.randomService,
            slowFixture.strings,
            slowFixture.highscoresRepository);
        slow.Start();
        ClearQueues(slowFixture);
        TickTimes(slow, 499U);
        EXPECT_TRUE(slowFixture.ledStripsMessages.sent.empty());
        slow.Tick();
        EXPECT_EQ(
            slowFixture.ledStripsMessages.sent.size(), FRAME_MESSAGE_COUNT);
    }

    TEST(ColorPatternsTest, PaletteMapsOutputColors)
    {
        SendFixture monoFixture;
        SetEnumSetting(monoFixture, "Color Palette", 5U);
        ColorPatterns mono(
            monoFixture.send,
            monoFixture.randomService,
            monoFixture.strings,
            monoFixture.highscoresRepository);
        mono.Start();
        const MatrixFrame monoMatrix =
            BuildMatrixFrame(monoFixture, M30::Types::ELedPanelId::MatrixPlayer1);
        const StripFrame monoStrip = BuildStripFrame(monoFixture);
        EXPECT_GT(ChannelSum(monoMatrix), 0U);
        EXPECT_GT(ChannelSum(monoStrip), 0U);
        for (size_t index = 0U; index < monoMatrix.size(); index += 3U)
        {
            EXPECT_EQ(monoMatrix[index], monoMatrix[index + 1U]);
            EXPECT_EQ(monoMatrix[index], monoMatrix[index + 2U]);
        }
        for (size_t index = 0U; index < monoStrip.size(); index += 3U)
        {
            EXPECT_EQ(monoStrip[index], monoStrip[index + 1U]);
            EXPECT_EQ(monoStrip[index], monoStrip[index + 2U]);
        }

        SendFixture spectrumFixture;
        ColorPatterns spectrum(
            spectrumFixture.send,
            spectrumFixture.randomService,
            spectrumFixture.strings,
            spectrumFixture.highscoresRepository);
        spectrum.Start();
        const MatrixFrame spectrumMatrix = BuildMatrixFrame(
            spectrumFixture, M30::Types::ELedPanelId::MatrixPlayer1);
        bool hasColor = false;
        for (size_t index = 0U; index < spectrumMatrix.size(); index += 3U)
        {
            if ((spectrumMatrix[index] != spectrumMatrix[index + 1U]) ||
                (spectrumMatrix[index] != spectrumMatrix[index + 2U]))
            {
                hasColor = true;
                break;
            }
        }
        EXPECT_TRUE(hasColor);
    }

    TEST(ColorPatternsTest, EveryPatternRendersOnStripsAndBothMatrices)
    {
        for (uint8_t pattern = 0U;
             pattern < static_cast<uint8_t>(EPattern::Count);
             pattern++)
        {
            SendFixture fixture;
            SetEnumSetting(
                fixture,
                "Pattern Type",
                pattern);
            ColorPatterns app(
                fixture.send,
                fixture.randomService,
                fixture.strings,
                fixture.highscoresRepository);
            app.Start();

            const MatrixFrame matrix1 = BuildMatrixFrame(
                fixture, M30::Types::ELedPanelId::MatrixPlayer1);
            const MatrixFrame matrix2 = BuildMatrixFrame(
                fixture, M30::Types::ELedPanelId::MatrixPlayer2);
            const StripFrame strip = BuildStripFrame(fixture);
            EXPECT_EQ(matrix1, matrix2) << "pattern " <<
                static_cast<int>(pattern);
            EXPECT_GT(ChannelSum(matrix1), 0U) << "pattern " <<
                static_cast<int>(pattern);
            EXPECT_GT(ChannelSum(strip), 0U) << "pattern " <<
                static_cast<int>(pattern);
            EXPECT_EQ(
                PanelEventBytes(
                    fixture, M30::Types::ELedPanelId::MatrixPlayer1),
                PanelEventBytes(
                    fixture, M30::Types::ELedPanelId::MatrixPlayer2))
                << "pattern " << static_cast<int>(pattern);
        }
    }

    TEST(ColorPatternsTest, DirectionsAndDensityChangeRenderedOutput)
    {
        SendFixture forwardFixture;
        ColorPatterns forward(
            forwardFixture.send,
            forwardFixture.randomService,
            forwardFixture.strings,
            forwardFixture.highscoresRepository);
        forward.Start();
        const MatrixFrame forwardMatrix = BuildMatrixFrame(
            forwardFixture, M30::Types::ELedPanelId::MatrixPlayer1);
        const StripFrame forwardStrip = BuildStripFrame(forwardFixture);

        for (uint8_t direction = 1U;
             direction < static_cast<uint8_t>(EDirection::Count);
             direction++)
        {
            SendFixture fixture;
            SetEnumSetting(fixture, "Direction", direction);
            ColorPatterns app(
                fixture.send,
                fixture.randomService,
                fixture.strings,
                fixture.highscoresRepository);
            app.Start();
            EXPECT_TRUE(app.GetDirection() ==
                static_cast<EDirection>(direction));
            const MatrixFrame matrix = BuildMatrixFrame(
                fixture, M30::Types::ELedPanelId::MatrixPlayer1);
            const StripFrame strip = BuildStripFrame(fixture);
            EXPECT_NE(matrix, forwardMatrix) << "direction " <<
                static_cast<int>(direction);
            EXPECT_NE(strip, forwardStrip) << "direction " <<
                static_cast<int>(direction);
        }

        SendFixture lowFixture;
        SetEnumSetting(lowFixture, "Pattern Density", 0U);
        ColorPatterns low(
            lowFixture.send,
            lowFixture.randomService,
            lowFixture.strings,
            lowFixture.highscoresRepository);
        low.Start();
        const MatrixFrame lowMatrix = BuildMatrixFrame(
            lowFixture, M30::Types::ELedPanelId::MatrixPlayer1);
        const StripFrame lowStrip = BuildStripFrame(lowFixture);

        SendFixture ultraFixture;
        SetEnumSetting(ultraFixture, "Pattern Density", 3U);
        ColorPatterns ultra(
            ultraFixture.send,
            ultraFixture.randomService,
            ultraFixture.strings,
            ultraFixture.highscoresRepository);
        ultra.Start();
        EXPECT_NE(
            BuildMatrixFrame(
                ultraFixture, M30::Types::ELedPanelId::MatrixPlayer1),
            lowMatrix);
        EXPECT_NE(BuildStripFrame(ultraFixture), lowStrip);
    }

    TEST(ColorPatternsTest, AutoCycleAdvancesPatternAfterConfiguredTime)
    {
        SendFixture fixture;
        SetEnumSetting(fixture, "Auto-Cycle", 1U);
        SetIntSetting(fixture, "Animation Speed", 10);
        ColorPatterns app(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        app.Start();
        ASSERT_EQ(app.GetAutoCycleSeconds(), 5U);
        ASSERT_TRUE(app.GetPattern() == EPattern::Rainbow);

        TickTimes(app, 4999U);
        EXPECT_TRUE(app.GetPattern() == EPattern::Rainbow);
        app.Tick();
        EXPECT_TRUE(app.GetPattern() == EPattern::Plasma);
        EXPECT_EQ(LastLcdLine(fixture, 0U), Padded("PATTERN: Plasma"));
    }

    TEST(ColorPatternsTest, Joystick2ButtonRandomizesAndDoublePressResets)
    {
        SendFixture fixture;
        ColorPatterns app(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);
        app.Start();

        app.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player2, true);
        EXPECT_TRUE(app.GetPattern() == EPattern::BouncingBalls);
        EXPECT_TRUE(app.GetPalette() == EPalette::Cyberpunk);
        EXPECT_EQ(app.GetSpeedPercent(), 200U);
        EXPECT_TRUE(app.GetDensity() == EDensity::Ultra);
        EXPECT_TRUE(app.GetDirection() == EDirection::Radial);
        EXPECT_EQ(LastLcdLine(fixture, 0U),
            Padded("PATTERN: Bouncing Ba"));
        EXPECT_EQ(LastLcdLine(fixture, 1U),
            Padded("PALETTE: Cyberpunk"));
        EXPECT_EQ(LastLcdLine(fixture, 2U),
            Padded("SPEED: 200% DENS: 4"));

        app.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player2, false);
        ClearQueues(fixture);
        app.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player2, true);
        EXPECT_TRUE(app.GetPattern() == EPattern::Rainbow);
        EXPECT_TRUE(app.GetPalette() == EPalette::Spectrum);
        EXPECT_EQ(app.GetSpeedPercent(), 100U);
        EXPECT_TRUE(app.GetDensity() == EDensity::Medium);
        EXPECT_TRUE(app.GetDirection() == EDirection::Forward);
        EXPECT_EQ(app.GetBrightness(), 100U);
        ASSERT_FALSE(fixture.ledStripsMessages.sent.empty());
        EXPECT_EQ(
            fixture.ledStripsMessages.sent[0].type,
            LedStripsMessage::EType::Brightness);
        EXPECT_EQ(fixture.ledStripsMessages.sent[0].brightness.percentage, 100U);
    }

    TEST(ColorPatternsTest, InputIgnoredWhenNotRunning)
    {
        SendFixture fixture;
        ColorPatterns app(
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository);

        app.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Down);
        app.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        app.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player2, true);
        app.OnSystemButtonChanged(true);

        EXPECT_TRUE(app.GetPattern() == EPattern::Rainbow);
        EXPECT_FALSE(app.IsPaused());
        EXPECT_TRUE(fixture.i2cOutputMessages.sent.empty());
        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());
    }
}

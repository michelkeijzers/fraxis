// @file AutoRun.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "AutoRun.hpp"
#include "../../M20_Applications/Games/HighscoresRepository.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M80_Services/RandomService/RandomService.hpp"
#include <algorithm>
#include <array>
#include <cstddef>

using M20::Applications::Application;
using M20::Applications::EApplicationId;
using M20::Applications::IApplication;
using M20::Applications::Send;

namespace
{
    constexpr size_t LINE_WIDTH = 20U;
    constexpr uint8_t DISPLAY_MAX_BRIGHTNESS = 7U;

    std::string MakeDisplayLine(std::string_view text)
    {
        std::string line(text.substr(0U, LINE_WIDTH));
        line.append(LINE_WIDTH - line.size(), ' ');
        return line;
    }
}

namespace M24::AutoRun
{
    AutoRun::AutoRun(
        M20::Applications::Send& send,
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities,
        M20::Games::HighscoresRepository& highscoresRepository)
    :
        Application(EApplicationId::AutoRun, send, randomService, stringUtilities),
        _highscoresRepository(highscoresRepository),
        _step(0),
        _cpTime(0),
        _player1(0),
        _player2(100000),
        _brightness(50),
        _speedTenths(10),
        _demoMode(0),
        _showClock(true),
        _label("AUTORUN"),
        _speedAccumulator(0)
    {
        // No function
    }

    void AutoRun::Start()
    {
        Application::Start();
        ApplySettings();
        Send& send = GetSend();
        send.Line(1, MakeDisplayLine(_label));
        ApplyBrightness();
    }

    void AutoRun::Resume()
    {
        Application::Resume();
        ApplySettings();
        Send& send = GetSend();
        send.Line(1, MakeDisplayLine(_label));
        ApplyBrightness();
    }

    void AutoRun::ApplyBrightness()
    {
        Send& send = GetSend();
        send.LedStripsBrightness(_brightness);
        const uint8_t displayBrightness = static_cast<uint8_t>(
            (static_cast<uint16_t>(_brightness) * DISPLAY_MAX_BRIGHTNESS +
                50U) / 100U);
        using enum M30::Types::ETm1637Id;
        send.Tm1637Brightness(CentralPanel, displayBrightness);
        send.Tm1637Brightness(Player1, displayBrightness);
        send.Tm1637Brightness(Player2, displayBrightness);
    }

    void AutoRun::ApplySettings()
    {
        _brightness = 50;
        _speedTenths = 10;
        _demoMode = 0;
        _showClock = true;
        _label = "AUTORUN";

        const auto applicationId = GetApplicationId();
        if (const auto value =
                _highscoresRepository.GetSetting(applicationId, "Brightness");
            value.has_value())
        {
            _brightness = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetInt(),
                static_cast<int32_t>(0),
                static_cast<int32_t>(100)));
        }
        if (const auto value =
                _highscoresRepository.GetSetting(applicationId, "Speed");
            value.has_value())
        {
            const int32_t tenths = static_cast<int32_t>(
                value->GetFloat() * 10.0F + 0.5F);
            _speedTenths = static_cast<uint8_t>(std::clamp<int32_t>(
                tenths,
                static_cast<int32_t>(5),
                static_cast<int32_t>(100)));
        }
        if (const auto value =
                _highscoresRepository.GetSetting(applicationId, "Demo Mode");
            value.has_value())
        {
            _demoMode = static_cast<uint8_t>(
                std::min<uint8_t>(value->GetEnumIndex(), 2U));
        }
        if (const auto value =
                _highscoresRepository.GetSetting(applicationId, "Show Clock");
            value.has_value())
        {
            _showClock = value->GetBool();
        }
        if (const auto value =
                _highscoresRepository.GetSetting(applicationId, "Label");
            value.has_value())
        {
            _label.assign(value->GetString());
        }
    }

    void AutoRun::AdvanceSimulation()
    {
        Send& send = GetSend();

        _step++;
        if (_step % 1000 == 0)
        {
            _cpTime = (_cpTime + 24 * 60 - 1) % (24 * 60);
        }

        if (_step % 16 == 0)
        {
            const auto fillPanel =
                [this, &send](M30::Types::ELedPanelId panelId,
                              uint8_t width,
                              uint8_t height)
                {
                    for (uint8_t x = 0; x < width; x++)
                    {
                        for (uint8_t y = 0; y < height; y++)
                        {
                            uint8_t red = 0;
                            uint8_t green = 0;
                            uint8_t blue = 0;
                            if (_demoMode == 1U)
                            {
                                red = static_cast<uint8_t>(
                                    (x * 4U + y * 8U + _step) & 0xFFU);
                                green = static_cast<uint8_t>(
                                    (x * 8U + y * 4U + _step) & 0xFFU);
                                blue = static_cast<uint8_t>(
                                    (x + y * 16U + _step) & 0xFFU);
                            }
                            else if (_demoMode == 2U)
                            {
                                red = static_cast<uint8_t>(
                                    ((_cpTime / 60U) * 10U + x) & 0xFFU);
                                green = static_cast<uint8_t>(
                                    (_cpTime % 60U + y) & 0xFFU);
                                blue = 128U;
                            }
                            else
                            {
                                red = static_cast<uint8_t>(
                                    GetRandom().GetNext() % 255);
                                green = static_cast<uint8_t>(
                                    GetRandom().GetNext() % 255);
                                blue = static_cast<uint8_t>(
                                    GetRandom().GetNext() % 255);
                            }
                            send.Pixel(panelId, x, y, red, green, blue);
                        }
                    }
                    send.FrameReady(panelId);
                };
            using PanelId = M30::Types::ELedPanelId;
            fillPanel(PanelId::Strips5x72, 72, 5);
            fillPanel(PanelId::MatrixPlayer1, 16, 16);
            fillPanel(PanelId::MatrixPlayer2, 16, 16);
        }

        _player1++;
        if (_player1 > 9999)
        {
            _player1 = 100;
        }
        _player2 += 13;
    }

    void AutoRun::Tick()
    {
        if (GetState() != IApplication::EState::Running)
        {
            return;
        }

        Send& send = GetSend();
        send.Tm1637Enable(M30::Types::ETm1637Id::CentralPanel, true);
        send.Tm1637Enable(M30::Types::ETm1637Id::Player1, true);
        send.Tm1637Enable(M30::Types::ETm1637Id::Player2, true);

        _speedAccumulator = static_cast<uint16_t>(
            _speedAccumulator + _speedTenths);
        while (_speedAccumulator >= 10U)
        {
            _speedAccumulator = static_cast<uint16_t>(_speedAccumulator - 10U);
            AdvanceSimulation();
        }

        send.Value(M30::Types::ETm1637Id::Player1, _player1);
        send.Value(M30::Types::ETm1637Id::Player2, _player2);
        if (_showClock)
        {
            send.Time(
                M30::Types::ETm1637Id::CentralPanel,
                static_cast<uint8_t>((_player1 / 100) / 60),
                static_cast<uint8_t>((_player1 / 100) % 60));
        }

        if (_step % 100 == 0)
        {
            send.Led(M30::Types::ELedId::PlayPause, _step % 30 == 0);
        }
        send.Led(M30::Types::ELedId::Select, _step % 300 < 50);
        send.Led(M30::Types::ELedId::Player1, _step % 500 < 250);
        send.Led(M30::Types::ELedId::Player2, _step % 1000 < 800);
        send.Led(M30::Types::ELedId::Setup, _step % 1000 < 10);
    }

    void AutoRun::OnJoystickDirectionChanged(
        M30::Types::EJoystickId,
        M30::Types::EJoystickDirection)
    {
        // No actions required
    }

    void AutoRun::OnJoystickButtonChanged(
        M30::Types::EJoystickId,
        bool)
    {
        // No actions required
    }

    void AutoRun::OnSystemButtonChanged(
        bool)
    {
        // No actions required
    }
}

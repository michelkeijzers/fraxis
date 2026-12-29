// @file AutoRun.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "AutoRun.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M80_Services/RandomService/RandomService.hpp"

using M20::Applications::Application;
using M20::Applications::EApplicationId;
using M20::Applications::IApplication;
using M20::Applications::Send;
using M20::ApplicationsManager;

static constexpr std::array<IApplication::ETag, 3> TAGS =
{
    IApplication::ETag::LedStrips,
    IApplication::ETag::Leds,
    IApplication::ETag::Displays
};

namespace M24::AutoRun
{
    AutoRun::AutoRun(
        M20::Applications::Send& send,
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities)
    :
        Application(EApplicationId::AutoRun, send, randomService, stringUtilities),
        _step(0),
        _cpTime(0),
        _player1(0),
        _player2(100000)
    {
        // No functionality required.
    }

    void AutoRun::Tick()
    {
        if (GetState() != IApplication::EState::Running)
        {
            return;
        }

        // TODO GetApplicationsManager().GetQueueWriters();

        Send& send = GetSend();
        send.Tm1637Enable(M30::Types::ETm1637Id::CentralPanel, true);
        send.Tm1637Enable(M30::Types::ETm1637Id::Player1, true);
        send.Tm1637Enable(M30::Types::ETm1637Id::Player2, true);

        //send.Value(M30::Types::ETm1637Id::Player1, 50000);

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
                            send.Pixel(
                                panelId,
                                x,
                                y,
                                static_cast<uint8_t>(GetRandom().GetNext() % 255),
                                static_cast<uint8_t>(GetRandom().GetNext() % 255),
                                static_cast<uint8_t>(GetRandom().GetNext() % 255));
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
        send.Value(M30::Types::ETm1637Id::Player1, _player1);
        send.Value(M30::Types::ETm1637Id::Player2, _player2);
        send.Time(
            M30::Types::ETm1637Id::CentralPanel,
            static_cast<uint8_t>((_player1 / 100) / 60),
            static_cast<uint8_t>((_player1 / 100) % 60));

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

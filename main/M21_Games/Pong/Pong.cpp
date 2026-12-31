// @file Pong.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Pong.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M80_Services/RandomService/RandomService.hpp"
#include "../../M90_Utilities/Time/TimeUtilities.hpp" 

using M20::Applications::EApplicationId;
using M20::Applications::IApplication;
using M20::Applications::Send;
using M20::ApplicationsManager;
using M20::Games::Game;

static constexpr std::array<IApplication::ETag, 3> TAGS =
{
    IApplication::ETag::Arcade,
    IApplication::ETag::Vertical,
    IApplication::ETag::TwoPlayers
};

namespace M21::Pong
{
    Pong::Pong(
        M20::Applications::Send& send,
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities,
        M20::Games::HighscoresRepository& highscoresRepository)
    :
        Game(EApplicationId::Pong, send, randomService, stringUtilities,
            highscoresRepository),
        _step(0),
        _cpTime(0),
        _player1(0),
        _player2(100000)
    {}

    void Pong::Tick()
    {
        if (GetState() != IApplication::EState::Running)
        {
            return;
        }

        //TODO GetApplicationsManager().GetQueueWriters();

        Send& send = GetSend();
        using enum M30::Types::ETm1637Id;
        send.Tm1637Enable(CentralPanel, true);
        send.Tm1637Enable(Player1, true);
        send.Tm1637Enable(Player2, true);

        send.Value(Player1, 50000);
    }

    void Pong::OnJoystickDirectionChanged(
        M30::Types::EJoystickId,
        M30::Types::EJoystickDirection)
    {
        // NOSONAR TODO
    }

    void Pong::OnJoystickButtonChanged(
        M30::Types::EJoystickId /* NOSONAR TODO id */,
        bool /* NOSONAR TODO state */)
    {
        // NOSONAR TODO state
    }

    void Pong::OnSystemButtonChanged(
        bool /* NOSONAR TODO state */)
    {
        // NOSONAR TODO state
    }
}

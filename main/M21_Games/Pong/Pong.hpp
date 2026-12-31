// @file Pong.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "../../M20_Applications/Games/Game.hpp"
#include "../../M30_Messages/Types.hpp"

#include <string>

namespace M20::Games
{
    class HighscoresRepository;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M21::Pong
{
    class Pong : public M20::Games::Game
    {
    public:
        Pong(
            M20::Applications::Send& send,
            M80::RandomService::IRandomService& randomService,
            M90::String::IStringUtilities& stringUtilities,
            M20::Games::HighscoresRepository& highscoresRepository);

        void Tick() override;

        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId id,
            M30::Types::EJoystickDirection direction) override;

        void OnJoystickButtonChanged(
            M30::Types::EJoystickId id,
            bool state) override;

        void OnSystemButtonChanged(
            bool state) override;

    private:
        uint32_t _step;

        uint32_t _cpTime;

        uint32_t _player1;

        uint32_t _player2;
    };
}

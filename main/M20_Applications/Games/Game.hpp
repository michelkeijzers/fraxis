// @file Game.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Applications/Application.hpp"
#include "Highscores.hpp"
#include <string>

namespace M80::RandomService
{
    class IRandomService;
}

namespace M20::Games
{
    class Game : public M20::Applications::Application
    {
    public:
        Game(M20::Applications::EApplicationId id,
             M80::RandomService::IRandomService& randomService,
             M90::String::IStringUtilities& stringUtilities,
             M20::ApplicationsManager& applicationsManager);

        ~Game() = default;

        const Highscores& GetHighscores() const;

    private:
        const Highscores _highscores;
    };
} // namespace M20::Games

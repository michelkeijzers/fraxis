// @file Game.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Game.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M30_Messages/Types.hpp"

namespace M20::Games
{
    using M20::Applications::EApplicationId;

    Game::Game(EApplicationId id,
               M80::RandomService::IRandomService& randomService,
               M90::String::IStringUtilities& stringUtilities,
               ApplicationsManager& applicationsManager)
        : M20::Applications::Application(id, randomService, stringUtilities,
                                         applicationsManager)
    {
    }

    const Highscores& Game::GetHighscores() const { return _highscores; }
} // namespace M20::Games

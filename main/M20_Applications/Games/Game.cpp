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

    Game::Game(
        EApplicationId id,
        M20::Applications::Send& send,
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities,
        HighscoresRepository& highscoresRepository)
    :
        M20::Applications::Application(id, send, randomService, stringUtilities),
        _highscoresRepository(highscoresRepository),
        _pendingHighscore(std::nullopt)
    {
        // No functionality required.
    }

    const Highscores& Game::GetHighscores() const
    {
        return _highscoresRepository.Get(GetApplicationId());
    }

    void Game::SubmitHighscore(
        std::string_view name,
        uint32_t score)
    {
        _highscoresRepository.Submit(GetApplicationId(), name, score);
    }

    void Game::ReportHighscore(uint32_t score)
    {
        _pendingHighscore = score;
    }

    std::optional<uint32_t> Game::GetPendingHighscore() const
    {
        return _pendingHighscore;
    }
} // namespace M20::Games

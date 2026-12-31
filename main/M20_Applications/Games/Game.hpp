// @file Game.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Applications/Application.hpp"
#include "Highscores.hpp"
#include "HighscoresRepository.hpp"
#include <cstdint>
#include <optional>
#include <string_view>

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M20::Games
{
    class Game : public M20::Applications::Application
    {
    public:
        Game(
            M20::Applications::EApplicationId id,
            M20::Applications::Send& send,
            M80::RandomService::IRandomService& randomService,
            M90::String::IStringUtilities& stringUtilities,
            HighscoresRepository& highscoresRepository);

        ~Game() = default;

        /// @brief Returns the highscores of this game.
        [[nodiscard]] const Highscores& GetHighscores() const;

        /// @brief Adds a score to the highscores and stores it on the SD card.
        void SubmitHighscore(
            std::string_view name,
            uint32_t score);

        /// @brief Hands the score of a finished run to the menu.
        /// The menu asks for the player initials and then stores the score.
        void ReportHighscore(uint32_t score);

        [[nodiscard]] std::optional<uint32_t> GetPendingHighscore() const override;

    protected:
        [[nodiscard]] HighscoresRepository& GetHighscoresRepository() const
        {
            return _highscoresRepository;
        }

    private:
        HighscoresRepository& _highscoresRepository;

        std::optional<uint32_t> _pendingHighscore;
    };
}

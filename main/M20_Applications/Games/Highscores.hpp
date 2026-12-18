// @file Highscores.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Highscore.hpp"
#include <array>
#include <cstdint>

namespace M20::Games
{
    class Highscores
    {
    public:
        static constexpr uint8_t MAX_NUMBER_OF_ENTRIES = 25;

        Highscores();

        const std::array<Highscore, MAX_NUMBER_OF_ENTRIES>& GetEntries() const;

    private:
        std::array<Highscore, MAX_NUMBER_OF_ENTRIES> _entries;
    };
} // namespace M20::Games

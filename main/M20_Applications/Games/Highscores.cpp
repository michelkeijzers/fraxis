// @file Highscores.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Highscores.hpp"

namespace M20::Games
{
    Highscores::Highscores() 
    :
        _entries{} 
    {
        //TODO?
    }

    const std::array<Highscore, Highscores::MAX_NUMBER_OF_ENTRIES>& Highscores::GetEntries() const
    {
        return _entries;
    }
} // namespace M20::Games

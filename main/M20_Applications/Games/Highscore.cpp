// @file Highscore.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Highscore.hpp"
#include "../../M90_Utilities/String/StringUtilities.hpp"
#include <cstring>

namespace M20::Games
{
    Highscore::Highscore() : _name{}, _score(0) {}

    std::string_view Highscore::GetName() const { return _name.data(); }

    uint32_t Highscore::GetScore() const { return _score; }
} // namespace M20::Games

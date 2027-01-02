// @file Highscore.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Highscore.hpp"
#include <algorithm>

namespace M20::Games
{
    Highscore::Highscore()
    :
        _name{},
        _score(0)
    {
        // No functionality required.
    }

    Highscore::Highscore(
        std::string_view name,
        uint32_t score)
    :
        _name{},
        _score(0)
    {
        Set(name, score);
    }

    void Highscore::Set(
        std::string_view name,
        uint32_t score)
    {
        _name.fill('\0');
        const size_t length = std::min(name.size(),
            static_cast<size_t>(MAX_NAME_LENGTH));
        for (size_t index = 0; index < length; index++)
        {
            _name[index] = name[index];
        }
        _score = score;
    }

    std::string_view Highscore::GetName() const
    {
        size_t length = 0;
        while ((length < _name.size()) && (_name[length] != '\0'))
        {
            ++length;
        }
        return std::string_view(_name.data(), length);
    }

    uint32_t Highscore::GetScore() const
    {
        return _score;
    }
} // namespace M20::Games

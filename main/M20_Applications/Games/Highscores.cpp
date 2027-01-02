// @file Highscores.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Highscores.hpp"

namespace M20::Games
{
    Highscores::Highscores()
    :
        _entries{},
        _count(0)
    {
        // No functionality required.
    }

    const std::array<Highscore, Highscores::MAX_NUMBER_OF_ENTRIES>&
        Highscores::GetEntries() const
    {
        return _entries;
    }

    uint8_t Highscores::GetCount() const
    {
        return _count;
    }

    void Highscores::Clear()
    {
        _entries.fill(Highscore());
        _count = 0;
    }

    bool Highscores::Insert(
        std::string_view name,
        uint32_t score)
    {
        if (name.empty())
        {
            return false;
        }

        uint8_t position = 0;
        while ((position < _count) &&
            (_entries[position].GetScore() >= score))
        {
            ++position;
        }

        if (position >= MAX_NUMBER_OF_ENTRIES)
        {
            return false;
        }

        if (_count < MAX_NUMBER_OF_ENTRIES)
        {
            ++_count;
        }

        for (uint8_t index = static_cast<uint8_t>(_count - 1);
            index > position;
            --index)
        {
            _entries[index] = _entries[static_cast<uint8_t>(index - 1)];
        }

        _entries[position].Set(name, score);
        return true;
    }

    void Highscores::SetEntry(
        uint8_t index,
        std::string_view name,
        uint32_t score)
    {
        if (index < MAX_NUMBER_OF_ENTRIES)
        {
            _entries[index].Set(name, score);
        }
    }

    void Highscores::SetCount(uint8_t count)
    {
        _count = (count <= MAX_NUMBER_OF_ENTRIES)
            ? count
            : MAX_NUMBER_OF_ENTRIES;
    }
} // namespace M20::Games

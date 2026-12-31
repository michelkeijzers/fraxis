// @file Highscores.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Highscore.hpp"
#include <array>
#include <cstdint>
#include <string_view>

namespace M20::Games
{
    /// @brief Loading status of the highscores of one application.
    enum class EHighscoresStatus : uint8_t
    {
        NotLoaded,
        Loading,
        Loaded,
        NoCard,
        Error
    };

    class Highscores
    {
    public:
        static constexpr uint8_t MAX_NUMBER_OF_ENTRIES = 10;

        Highscores();

        const std::array<Highscore, MAX_NUMBER_OF_ENTRIES>& GetEntries() const;

        [[nodiscard]] uint8_t GetCount() const;

        void Clear();

        /// @brief Inserts an entry in descending score order.
        /// @return True when the entry is placed in the list.
        bool Insert(
            std::string_view name,
            uint32_t score);

        void SetEntry(
            uint8_t index,
            std::string_view name,
            uint32_t score);

        void SetCount(uint8_t count);

    private:
        std::array<Highscore, MAX_NUMBER_OF_ENTRIES> _entries;

        uint8_t _count;
    };
} // namespace M20::Games

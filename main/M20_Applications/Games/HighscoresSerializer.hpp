// @file HighscoresSerializer.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Highscores.hpp"
#include "../Applications/ApplicationIds.hpp"
#include <cstddef>
#include <cstdint>

namespace M20::Games
{
    /// @brief Converts highscores to and from the app_XX.bin file format.
    class HighscoresSerializer
    {
    public:
        HighscoresSerializer() = delete;

        /// @brief Encodes the highscores into buffer.
        /// @return Number of bytes written, or 0 when it does not fit.
        static uint16_t Encode(
            const Highscores& highscores,
            M20::Applications::EApplicationId applicationId,
            uint8_t* buffer,
            size_t capacity);

        /// @brief Decodes a file image into highscores.
        /// @return True when the length, checksum, version and id are valid.
        static bool Decode(
            const uint8_t* buffer,
            size_t length,
            M20::Applications::EApplicationId applicationId,
            Highscores& highscores);

    private:
        static uint16_t CalculateCrc16(
            const uint8_t* data,
            size_t length);
    };
}

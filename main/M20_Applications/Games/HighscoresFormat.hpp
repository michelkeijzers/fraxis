// @file HighscoresFormat.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Highscores.hpp"
#include "../Applications/ApplicationIds.hpp"
#include <cstdint>
#include <string>

namespace M20::Games::HighscoresFormat
{
    inline constexpr uint8_t FORMAT_VERSION = 1;
    inline constexpr uint8_t APPLICATION_VERSION = 1;
    inline constexpr uint8_t NUMBER_OF_VERSIONS = 1;
    inline constexpr uint8_t NUMBER_OF_PRESETS = 1;
    inline constexpr uint8_t LAST_SELECTED_PRESET_INDEX = 0;
    inline constexpr char PRESET_NAME[] = "Default";

    inline constexpr uint16_t CHECKSUM_OFFSET = 0x000;
    inline constexpr uint16_t FORMAT_VERSION_OFFSET = 0x002;
    inline constexpr uint16_t RESERVED0_OFFSET = 0x003;
    inline constexpr uint16_t NUMBER_OF_VERSIONS_OFFSET = 0x004;
    inline constexpr uint16_t RESERVED1_OFFSET = 0x005;
    inline constexpr uint16_t APPLICATION_ID_OFFSET = 0x006;
    inline constexpr uint16_t NUMBER_OF_PRESETS_OFFSET = 0x008;
    inline constexpr uint16_t LAST_SELECTED_PRESET_OFFSET = 0x009;
    inline constexpr uint16_t APPLICATION_VERSION_OFFSET = 0x00A;
    inline constexpr uint16_t RESERVED2_OFFSET = 0x00B;
    inline constexpr uint16_t PRESET_NAME_OFFSET = 0x00C;
    inline constexpr uint16_t PRESET_NAME_LENGTH = 8;
    inline constexpr uint16_t SETTINGS_OFFSET = 0x014;
    inline constexpr uint16_t SETTINGS_LENGTH = 256;
    inline constexpr uint16_t NUMBER_OF_HIGHSCORES_OFFSET = 0x114;
    inline constexpr uint16_t RESERVED3_OFFSET = 0x115;
    inline constexpr uint16_t HIGHSCORES_OFFSET = 0x116;
    inline constexpr uint16_t HIGHSCORE_NAME_LENGTH = 8;
    inline constexpr uint16_t HIGHSCORE_ENTRY_SIZE =
        HIGHSCORE_NAME_LENGTH + sizeof(uint32_t);

    inline constexpr uint16_t FILE_SIZE = static_cast<uint16_t>(
        HIGHSCORES_OFFSET +
        (Highscores::MAX_NUMBER_OF_ENTRIES * HIGHSCORE_ENTRY_SIZE));

    /// @brief Maximum size of a read buffer; the file always fits in one chunk.
    inline constexpr uint16_t MAX_FILE_SIZE = 512;

    static_assert(FILE_SIZE <= MAX_FILE_SIZE, "Highscore file must fit in one chunk");

    /// @brief Returns /apps/app_XX.bin for the application id (two digits).
    inline std::string GetFilePath(
        M20::Applications::EApplicationId applicationId)
    {
        const uint8_t number = static_cast<uint8_t>(applicationId);
        std::string path = "/apps/app_";
        path.push_back(static_cast<char>('0' + ((number / 10U) % 10U)));
        path.push_back(static_cast<char>('0' + (number % 10U)));
        path += ".bin";
        return path;
    }
}

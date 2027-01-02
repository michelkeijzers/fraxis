// @file ApplicationFileFormat.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Presets.hpp"
#include "../Applications/ApplicationIds.hpp"
#include <cstdint>
#include <string>

namespace M20::Settings::ApplicationFileFormat
{
    /// @brief Current file format version (preset list, settings stored by
    /// name).
    inline constexpr uint8_t FORMAT_VERSION = 3;

    /// @brief Older file format version 2 (preset list, settings stored by
    /// position).
    inline constexpr uint8_t LEGACY_FORMAT_VERSION_2 = 2;

    /// @brief Legacy file format version (one preset, fixed size).
    inline constexpr uint8_t LEGACY_FORMAT_VERSION = 1;

    inline constexpr uint8_t MIN_NUMBER_OF_PRESETS = 1;

    inline constexpr uint8_t MAX_NUMBER_OF_PRESETS =
        Presets::MAX_NUMBER_OF_PRESETS;

    inline constexpr uint8_t NUMBER_OF_VERSIONS = 1;

    // File header.
    inline constexpr uint16_t CHECKSUM_OFFSET = 0x000;
    inline constexpr uint16_t FORMAT_VERSION_OFFSET = 0x002;
    inline constexpr uint16_t RESERVED0_OFFSET = 0x003;
    inline constexpr uint16_t NUMBER_OF_VERSIONS_OFFSET = 0x004;
    inline constexpr uint16_t RESERVED1_OFFSET = 0x005;
    inline constexpr uint16_t APPLICATION_ID_OFFSET = 0x006;
    inline constexpr uint16_t NUMBER_OF_PRESETS_OFFSET = 0x008;
    inline constexpr uint16_t LAST_SELECTED_PRESET_OFFSET = 0x009;
    inline constexpr uint16_t RESERVED2_OFFSET = 0x00A;
    inline constexpr uint16_t PRESETS_OFFSET = 0x00C;
    inline constexpr uint16_t HEADER_SIZE = PRESETS_OFFSET;

    // Preset record (offsets relative to the start of the record).
    inline constexpr uint16_t PRESET_APPLICATION_VERSION_OFFSET = 0x000;
    inline constexpr uint16_t PRESET_RESERVED0_OFFSET = 0x001;
    inline constexpr uint16_t PRESET_NAME_OFFSET = 0x002;
    inline constexpr uint16_t PRESET_NAME_LENGTH = Preset::MAX_NAME_LENGTH;
    inline constexpr uint16_t PRESET_SETTINGS_OFFSET = 0x00A;
    inline constexpr uint16_t SETTINGS_BLOCK_LENGTH = 256;
    inline constexpr uint16_t PRESET_NUMBER_OF_HIGHSCORES_OFFSET = 0x10A;
    inline constexpr uint16_t PRESET_RESERVED1_OFFSET = 0x10B;
    inline constexpr uint16_t PRESET_HIGHSCORES_OFFSET = 0x10C;
    inline constexpr uint16_t HIGHSCORE_NAME_LENGTH = 8;
    inline constexpr uint16_t HIGHSCORE_ENTRY_SIZE =
        HIGHSCORE_NAME_LENGTH + sizeof(uint32_t);

    inline constexpr uint16_t PRESET_RECORD_SIZE = static_cast<uint16_t>(
        PRESET_HIGHSCORES_OFFSET +
        (M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES *
            HIGHSCORE_ENTRY_SIZE));

    /// @brief Size of a file with one preset (400 bytes).
    inline constexpr uint16_t SINGLE_PRESET_FILE_SIZE =
        static_cast<uint16_t>(PRESETS_OFFSET + PRESET_RECORD_SIZE);

    /// @brief Maximum size of an application file (12 + 8 * 388 = 3116).
    inline constexpr uint16_t MAX_FILE_SIZE = static_cast<uint16_t>(
        PRESETS_OFFSET + (MAX_NUMBER_OF_PRESETS * PRESET_RECORD_SIZE));

    /// @brief Maximum number of bytes in one read or write chunk.
    inline constexpr uint16_t SPI_CHUNK_SIZE = 512;

    // Legacy version 1 layout (single preset, file size 398).
    inline constexpr uint16_t LEGACY_APPLICATION_VERSION_OFFSET = 0x00A;
    inline constexpr uint16_t LEGACY_PRESET_NAME_OFFSET = 0x00C;
    inline constexpr uint16_t LEGACY_SETTINGS_OFFSET = 0x014;
    inline constexpr uint16_t LEGACY_NUMBER_OF_HIGHSCORES_OFFSET = 0x114;
    inline constexpr uint16_t LEGACY_HIGHSCORES_OFFSET = 0x116;
    inline constexpr uint16_t LEGACY_FILE_SIZE = static_cast<uint16_t>(
        LEGACY_HIGHSCORES_OFFSET +
        (M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES *
            HIGHSCORE_ENTRY_SIZE));

    static_assert(PRESET_RECORD_SIZE == 388, "Preset record size must be 388");
    static_assert(MAX_FILE_SIZE == 3116, "Maximum file size must be 3116");
    static_assert(LEGACY_FILE_SIZE == 398, "Legacy file size must be 398");
    static_assert(SINGLE_PRESET_FILE_SIZE == 400,
        "Single preset file size must be 400");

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
} // namespace M20::Settings::ApplicationFileFormat

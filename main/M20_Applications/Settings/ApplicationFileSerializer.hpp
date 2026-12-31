// @file ApplicationFileSerializer.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Presets.hpp"
#include "../Applications/ApplicationIds.hpp"
#include <cstddef>
#include <cstdint>

namespace M20::Settings
{
    /// @brief Converts presets, settings and highscores to and from the
    /// /apps/app_XX.bin file (format version 2).
    class ApplicationFileSerializer
    {
    public:
        ApplicationFileSerializer() = delete;

        /// @brief Encodes all presets into buffer.
        /// @return Number of bytes written, or 0 when it does not fit or a
        /// setting value cannot be serialized.
        static uint16_t Encode(
            const Presets& presets,
            M20::Applications::EApplicationId applicationId,
            uint8_t* buffer,
            size_t capacity);

        /// @brief Decodes a file image into presets.
        /// Accepts format version 2 and converts a version 1 file.
        /// @return True when the checksum, version, id and length are valid.
        static bool Decode(
            const uint8_t* buffer,
            size_t length,
            M20::Applications::EApplicationId applicationId,
            const SettingsSchema& schema,
            Presets& presets);

        static uint16_t CalculateCrc16(
            const uint8_t* data,
            size_t length);

    private:
        static bool DecodeVersion2(
            const uint8_t* buffer,
            size_t length,
            const SettingsSchema& schema,
            Presets& presets);

        static bool DecodeLegacyVersion1(
            const uint8_t* buffer,
            const SettingsSchema& schema,
            Presets& presets);

        static bool DecodeSettings(
            const uint8_t* block,
            size_t blockLength,
            Settings& settings);

        static bool EncodeSettings(
            const Settings& settings,
            uint8_t* block,
            size_t blockLength);
    };
} // namespace M20::Settings

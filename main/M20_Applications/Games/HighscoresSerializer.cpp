// @file HighscoresSerializer.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "HighscoresSerializer.hpp"
#include "HighscoresFormat.hpp"
#include <algorithm>
#include <cstring>

namespace M20::Games
{
    namespace
    {
        using namespace HighscoresFormat;

        void WriteUint16(uint8_t* buffer, uint16_t value)
        {
            buffer[0] = static_cast<uint8_t>(value & 0xFFU);
            buffer[1] = static_cast<uint8_t>((value >> 8U) & 0xFFU);
        }

        void WriteUint32(uint8_t* buffer, uint32_t value)
        {
            buffer[0] = static_cast<uint8_t>(value & 0xFFU);
            buffer[1] = static_cast<uint8_t>((value >> 8U) & 0xFFU);
            buffer[2] = static_cast<uint8_t>((value >> 16U) & 0xFFU);
            buffer[3] = static_cast<uint8_t>((value >> 24U) & 0xFFU);
        }

        uint16_t ReadUint16(const uint8_t* buffer)
        {
            return static_cast<uint16_t>(
                static_cast<uint16_t>(buffer[0]) |
                (static_cast<uint16_t>(buffer[1]) << 8U));
        }

        uint32_t ReadUint32(const uint8_t* buffer)
        {
            return static_cast<uint32_t>(buffer[0]) |
                (static_cast<uint32_t>(buffer[1]) << 8U) |
                (static_cast<uint32_t>(buffer[2]) << 16U) |
                (static_cast<uint32_t>(buffer[3]) << 24U);
        }

        void WriteFixedString(
            uint8_t* destination,
            size_t length,
            std::string_view text)
        {
            std::memset(destination, 0, length);
            const size_t copyLength = std::min(length, text.size());
            for (size_t index = 0; index < copyLength; index++)
            {
                destination[index] = static_cast<uint8_t>(text[index]);
            }
        }

        std::string ReadFixedName(
            const uint8_t* source,
            size_t length)
        {
            size_t nameLength = 0;
            while ((nameLength < length) && (source[nameLength] != 0))
            {
                ++nameLength;
            }
            return std::string(
                reinterpret_cast<const char*>(source), nameLength);
        }
    }

    /* static */ uint16_t HighscoresSerializer::CalculateCrc16(
        const uint8_t* data,
        size_t length)
    {
        uint16_t crc = 0xFFFFU;
        for (size_t index = 0; index < length; index++)
        {
            crc ^= static_cast<uint16_t>(static_cast<uint16_t>(data[index]) << 8U);
            for (uint8_t bit = 0; bit < 8U; bit++)
            {
                if ((crc & 0x8000U) != 0U)
                {
                    crc = static_cast<uint16_t>(
                        static_cast<uint16_t>(crc << 1U) ^ 0x1021U);
                }
                else
                {
                    crc = static_cast<uint16_t>(crc << 1U);
                }
            }
        }
        return crc;
    }

    /* static */ uint16_t HighscoresSerializer::Encode(
        const Highscores& highscores,
        M20::Applications::EApplicationId applicationId,
        uint8_t* buffer,
        size_t capacity)
    {
        if ((buffer == nullptr) || (capacity < FILE_SIZE))
        {
            return 0;
        }

        std::memset(buffer, 0, FILE_SIZE);

        buffer[FORMAT_VERSION_OFFSET] = FORMAT_VERSION;
        buffer[NUMBER_OF_VERSIONS_OFFSET] = NUMBER_OF_VERSIONS;
        WriteUint16(buffer + APPLICATION_ID_OFFSET,
            static_cast<uint16_t>(applicationId));
        buffer[NUMBER_OF_PRESETS_OFFSET] = NUMBER_OF_PRESETS;
        buffer[LAST_SELECTED_PRESET_OFFSET] = LAST_SELECTED_PRESET_INDEX;
        buffer[APPLICATION_VERSION_OFFSET] = APPLICATION_VERSION;
        WriteFixedString(buffer + PRESET_NAME_OFFSET, PRESET_NAME_LENGTH,
            PRESET_NAME);

        const uint8_t count = std::min<uint8_t>(
            highscores.GetCount(), Highscores::MAX_NUMBER_OF_ENTRIES);
        buffer[NUMBER_OF_HIGHSCORES_OFFSET] = count;

        for (uint8_t index = 0; index < count; index++)
        {
            const Highscore& entry = highscores.GetEntries()[index];
            uint8_t* entryBuffer = buffer + HIGHSCORES_OFFSET +
                (static_cast<size_t>(index) * HIGHSCORE_ENTRY_SIZE);
            WriteFixedString(entryBuffer, HIGHSCORE_NAME_LENGTH,
                entry.GetName());
            WriteUint32(entryBuffer + HIGHSCORE_NAME_LENGTH, entry.GetScore());
        }

        const uint16_t crc = CalculateCrc16(
            buffer + FORMAT_VERSION_OFFSET, FILE_SIZE - FORMAT_VERSION_OFFSET);
        WriteUint16(buffer + CHECKSUM_OFFSET, crc);
        return FILE_SIZE;
    }

    /* static */ bool HighscoresSerializer::Decode(
        const uint8_t* buffer,
        size_t length,
        M20::Applications::EApplicationId applicationId,
        Highscores& highscores)
    {
        if ((buffer == nullptr) || (length != FILE_SIZE))
        {
            return false;
        }

        const uint16_t storedCrc = ReadUint16(buffer + CHECKSUM_OFFSET);
        const uint16_t calculatedCrc = CalculateCrc16(
            buffer + FORMAT_VERSION_OFFSET, FILE_SIZE - FORMAT_VERSION_OFFSET);
        if (storedCrc != calculatedCrc)
        {
            return false;
        }

        if (buffer[FORMAT_VERSION_OFFSET] != FORMAT_VERSION)
        {
            return false;
        }

        if (ReadUint16(buffer + APPLICATION_ID_OFFSET) !=
            static_cast<uint16_t>(applicationId))
        {
            return false;
        }

        if ((buffer[NUMBER_OF_VERSIONS_OFFSET] == 0U) ||
            (buffer[NUMBER_OF_PRESETS_OFFSET] == 0U))
        {
            return false;
        }

        const uint8_t count = buffer[NUMBER_OF_HIGHSCORES_OFFSET];
        if (count > Highscores::MAX_NUMBER_OF_ENTRIES)
        {
            return false;
        }

        highscores.Clear();
        highscores.SetCount(count);
        for (uint8_t index = 0; index < count; index++)
        {
            const uint8_t* entryBuffer = buffer + HIGHSCORES_OFFSET +
                (static_cast<size_t>(index) * HIGHSCORE_ENTRY_SIZE);
            const std::string name = ReadFixedName(
                entryBuffer, HIGHSCORE_NAME_LENGTH);
            const uint32_t score =
                ReadUint32(entryBuffer + HIGHSCORE_NAME_LENGTH);
            highscores.SetEntry(index, name, score);
        }
        return true;
    }
} // namespace M20::Games

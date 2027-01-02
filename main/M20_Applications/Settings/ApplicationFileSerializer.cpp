// @file ApplicationFileSerializer.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationFileSerializer.hpp"
#include "ApplicationFileFormat.hpp"
#include <algorithm>
#include <cstring>

namespace M20::Settings
{
    namespace
    {
        using namespace ApplicationFileFormat;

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

        void WriteFloat(uint8_t* buffer, float value)
        {
            static_assert(sizeof(float) == 4, "Float must be 32 bits");
            std::memcpy(buffer, &value, sizeof(float));
        }

        float ReadFloat(const uint8_t* buffer)
        {
            float value = 0.0F;
            std::memcpy(&value, buffer, sizeof(float));
            return value;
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

        void WriteHighscores(
            uint8_t* record,
            const M20::Games::Highscores& highscores)
        {
            const uint8_t count = std::min<uint8_t>(
                highscores.GetCount(),
                M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES);
            record[PRESET_NUMBER_OF_HIGHSCORES_OFFSET] = count;

            for (uint8_t index = 0; index < count; index++)
            {
                const M20::Games::Highscore& entry =
                    highscores.GetEntries()[index];
                uint8_t* entryBuffer = record + PRESET_HIGHSCORES_OFFSET +
                    (static_cast<size_t>(index) * HIGHSCORE_ENTRY_SIZE);
                WriteFixedString(entryBuffer, HIGHSCORE_NAME_LENGTH,
                    entry.GetName());
                WriteUint32(entryBuffer + HIGHSCORE_NAME_LENGTH,
                    entry.GetScore());
            }
        }

        bool ReadHighscores(
            const uint8_t* record,
            size_t recordLength,
            M20::Games::Highscores& highscores)
        {
            if (recordLength < PRESET_RECORD_SIZE)
            {
                return false;
            }
            const uint8_t count = record[PRESET_NUMBER_OF_HIGHSCORES_OFFSET];
            if (count > M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES)
            {
                return false;
            }

            highscores.Clear();
            highscores.SetCount(count);
            for (uint8_t index = 0; index < count; index++)
            {
                const uint8_t* entryBuffer = record + PRESET_HIGHSCORES_OFFSET +
                    (static_cast<size_t>(index) * HIGHSCORE_ENTRY_SIZE);
                const std::string name = ReadFixedName(
                    entryBuffer, HIGHSCORE_NAME_LENGTH);
                const uint32_t score =
                    ReadUint32(entryBuffer + HIGHSCORE_NAME_LENGTH);
                highscores.SetEntry(index, name, score);
            }
            return true;
        }
    }

    /* static */ uint16_t ApplicationFileSerializer::CalculateCrc16(
        const uint8_t* data,
        size_t length)
    {
        uint16_t crc = 0xFFFFU;
        for (size_t index = 0; index < length; index++)
        {
            crc ^= static_cast<uint16_t>(
                static_cast<uint16_t>(data[index]) << 8U);
            for (uint8_t bit = 0; bit < 8; bit++)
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

    /* static */ bool ApplicationFileSerializer::EncodeSettings(
        const Settings& settings,
        uint8_t* block,
        size_t blockLength)
    {
        std::memset(block, 0, blockLength);
        size_t offset = 0;

        const uint8_t count = settings.GetCount();
        if (blockLength < 1U)
        {
            return false;
        }
        block[offset] = count;
        ++offset;

        for (uint8_t index = 0; index < count; index++)
        {
            const SettingValue* value = settings.GetValue(index);
            if ((value == nullptr) || !value->IsValid())
            {
                return false;
            }

            const SettingDefinition* definition = value->GetDefinition();
            if ((definition == nullptr) || definition->name.empty() ||
                (definition->name.size() > MAX_SETTING_NAME_LENGTH))
            {
                return false;
            }
            if ((offset + 1U + definition->name.size() + 1U) > blockLength)
            {
                return false;
            }
            block[offset] = static_cast<uint8_t>(definition->name.size());
            ++offset;
            for (const char character : definition->name)
            {
                block[offset] = static_cast<uint8_t>(character);
                ++offset;
            }
            const ESettingType type = value->GetType();
            block[offset] = static_cast<uint8_t>(type);
            ++offset;

            switch (type)
            {
            case ESettingType::Int:
                if ((offset + sizeof(int32_t)) > blockLength)
                {
                    return false;
                }
                WriteUint32(block + offset,
                    static_cast<uint32_t>(value->GetInt()));
                offset += sizeof(int32_t);
                break;

            case ESettingType::Float:
                if ((offset + sizeof(float)) > blockLength)
                {
                    return false;
                }
                WriteFloat(block + offset, value->GetFloat());
                offset += sizeof(float);
                break;

            case ESettingType::String:
            {
                const std::string_view text = value->GetString();
                if ((offset + 1U + text.size()) > blockLength)
                {
                    return false;
                }
                block[offset] = static_cast<uint8_t>(text.size());
                ++offset;
                for (const char character : text)
                {
                    block[offset] = static_cast<uint8_t>(character);
                    ++offset;
                }
                break;
            }

            case ESettingType::Bool:
                if ((offset + 1U) > blockLength)
                {
                    return false;
                }
                block[offset] = value->GetBool() ? 1U : 0U;
                ++offset;
                break;

            case ESettingType::Enum:
            {
                if ((definition == nullptr) ||
                    (value->GetEnumIndex() >= definition->enumOptions.size()))
                {
                    return false;
                }
                if ((offset + 1U) > blockLength)
                {
                    return false;
                }
                block[offset] = value->GetEnumIndex();
                ++offset;
                break;
            }

            default:
                return false;
            }
        }
        return true;
    }

    /* static */ bool ApplicationFileSerializer::DecodeSettings(
        const uint8_t* block,
        size_t blockLength,
        Settings& settings)
    {
        size_t offset = 0;
        if (blockLength < 1U)
        {
            return false;
        }

        const uint8_t count = block[offset];
        ++offset;
        if (count > MAX_NUMBER_OF_SETTINGS)
        {
            return false;
        }

        for (uint8_t entry = 0; entry < count; entry++)
        {
            if ((offset + 1U) > blockLength)
            {
                return false;
            }
            const size_t nameLength = block[offset];
            ++offset;
            if ((nameLength == 0U) ||
                (nameLength > MAX_SETTING_NAME_LENGTH) ||
                ((offset + nameLength + 1U) > blockLength))
            {
                return false;
            }
            const std::string_view name(
                reinterpret_cast<const char*>(block + offset), nameLength);
            offset += nameLength;
            const uint8_t storedType = block[offset];
            ++offset;
            if (storedType > static_cast<uint8_t>(ESettingType::Enum))
            {
                return false;
            }
            const auto type = static_cast<ESettingType>(storedType);

            SettingValue* value = settings.GetValue(name);
            const bool apply = (value != nullptr) && value->IsValid() &&
                (value->GetType() == type);

            switch (type)
            {
            case ESettingType::Int:
                if ((offset + sizeof(int32_t)) > blockLength)
                {
                    return false;
                }
                if (apply)
                {
                    value->SetInt(static_cast<int32_t>(
                        ReadUint32(block + offset)));
                }
                offset += sizeof(int32_t);
                break;

            case ESettingType::Float:
                if ((offset + sizeof(float)) > blockLength)
                {
                    return false;
                }
                if (apply)
                {
                    value->SetFloat(ReadFloat(block + offset));
                }
                offset += sizeof(float);
                break;

            case ESettingType::String:
            {
                if ((offset + 1U) > blockLength)
                {
                    return false;
                }
                const size_t length = block[offset];
                ++offset;
                if ((offset + length) > blockLength)
                {
                    return false;
                }
                if (apply)
                {
                    const std::string_view text(
                        reinterpret_cast<const char*>(block + offset),
                        length);
                    value->SetString(text);
                }
                offset += length;
                break;
            }

            case ESettingType::Bool:
                if ((offset + 1U) > blockLength)
                {
                    return false;
                }
                if (apply)
                {
                    value->SetBool(block[offset] != 0U);
                }
                ++offset;
                break;

            case ESettingType::Enum:
            {
                if ((offset + 1U) > blockLength)
                {
                    return false;
                }
                if (apply)
                {
                    const SettingDefinition* definition =
                        value->GetDefinition();
                    if ((definition == nullptr) ||
                        definition->enumOptions.empty() ||
                        (block[offset] >= definition->enumOptions.size()))
                    {
                        return false;
                    }
                    value->SetEnumIndex(block[offset]);
                }
                ++offset;
                break;
            }

            default:
                return false;
            }
        }

        return offset <= blockLength;
    }

    /* static */ bool ApplicationFileSerializer::DecodeSettingsByPosition(
        const uint8_t* block,
        size_t blockLength,
        Settings& settings)
    {
        size_t offset = 0;

        for (uint8_t index = 0; index < settings.GetCount(); index++)
        {
            SettingValue* value = settings.GetValue(index);
            if ((value == nullptr) || !value->IsValid())
            {
                return false;
            }

            switch (value->GetType())
            {
            case ESettingType::Int:
                if ((offset + sizeof(int32_t)) > blockLength)
                {
                    return false;
                }
                value->SetInt(static_cast<int32_t>(
                    ReadUint32(block + offset)));
                offset += sizeof(int32_t);
                break;

            case ESettingType::Float:
                if ((offset + sizeof(float)) > blockLength)
                {
                    return false;
                }
                value->SetFloat(ReadFloat(block + offset));
                offset += sizeof(float);
                break;

            case ESettingType::String:
            {
                if ((offset + 1U) > blockLength)
                {
                    return false;
                }
                const size_t length = block[offset];
                ++offset;
                if ((offset + length) > blockLength)
                {
                    return false;
                }
                const std::string_view text(
                    reinterpret_cast<const char*>(block + offset), length);
                value->SetString(text);
                offset += length;
                break;
            }

            case ESettingType::Bool:
                if ((offset + 1U) > blockLength)
                {
                    return false;
                }
                value->SetBool(block[offset] != 0U);
                ++offset;
                break;

            case ESettingType::Enum:
            {
                const SettingDefinition* definition = value->GetDefinition();
                if ((definition == nullptr) ||
                    definition->enumOptions.empty())
                {
                    return false;
                }
                if ((offset + 1U) > blockLength)
                {
                    return false;
                }
                if (block[offset] >= definition->enumOptions.size())
                {
                    return false;
                }
                value->SetEnumIndex(block[offset]);
                ++offset;
                break;
            }

            default:
                return false;
            }
        }

        return offset <= blockLength;
    }

    /* static */ uint16_t ApplicationFileSerializer::Encode(
        const Presets& presets,
        M20::Applications::EApplicationId applicationId,
        uint8_t* buffer,
        size_t capacity)
    {
        const uint8_t count = std::min<uint8_t>(
            presets.GetCount(), MAX_NUMBER_OF_PRESETS);
        if ((buffer == nullptr) || (count < MIN_NUMBER_OF_PRESETS))
        {
            return 0;
        }

        const uint16_t length = static_cast<uint16_t>(
            PRESETS_OFFSET + (static_cast<size_t>(count) * PRESET_RECORD_SIZE));
        if (capacity < length)
        {
            return 0;
        }

        std::memset(buffer, 0, length);

        uint8_t numberOfVersions = NUMBER_OF_VERSIONS;
        for (uint8_t index = 0; index < count; index++)
        {
            numberOfVersions = std::max(
                numberOfVersions,
                presets.GetPreset(index).GetApplicationVersion());
        }

        buffer[FORMAT_VERSION_OFFSET] = FORMAT_VERSION;
        buffer[NUMBER_OF_VERSIONS_OFFSET] = numberOfVersions;
        WriteUint16(buffer + APPLICATION_ID_OFFSET,
            static_cast<uint16_t>(applicationId));
        buffer[NUMBER_OF_PRESETS_OFFSET] = count;
        buffer[LAST_SELECTED_PRESET_OFFSET] =
            std::min<uint8_t>(presets.GetLastSelectedIndex(),
                static_cast<uint8_t>(count - 1U));

        for (uint8_t index = 0; index < count; index++)
        {
            const Preset& preset = presets.GetPreset(index);
            uint8_t* record = buffer + PRESETS_OFFSET +
                (static_cast<size_t>(index) * PRESET_RECORD_SIZE);

            record[PRESET_APPLICATION_VERSION_OFFSET] =
                preset.GetApplicationVersion();
            if (!EncodeSettings(preset.GetSettings(),
                    record + PRESET_SETTINGS_OFFSET, SETTINGS_BLOCK_LENGTH))
            {
                return 0;
            }
            WriteHighscores(record, preset.GetHighscores());
            WriteFixedString(record + PRESET_NAME_OFFSET,
                PRESET_NAME_LENGTH, preset.GetName());
        }

        const uint16_t crc = CalculateCrc16(
            buffer + FORMAT_VERSION_OFFSET, length - FORMAT_VERSION_OFFSET);
        WriteUint16(buffer + CHECKSUM_OFFSET, crc);
        return length;
    }

    /* static */ bool ApplicationFileSerializer::DecodeLegacyVersion1(
        const uint8_t* buffer,
        const SettingsSchema& schema,
        Presets& presets)
    {
        presets.SetLoaded(schema, 1, 0);
        Preset& preset = presets.GetPreset(0);

        const std::string name = ReadFixedName(
            buffer + LEGACY_PRESET_NAME_OFFSET, PRESET_NAME_LENGTH);
        if (!name.empty())
        {
            preset.SetName(name);
        }
        preset.SetApplicationVersion(
            buffer[LEGACY_APPLICATION_VERSION_OFFSET]);

        const uint8_t count = buffer[LEGACY_NUMBER_OF_HIGHSCORES_OFFSET];
        if (count > M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES)
        {
            return false;
        }
        preset.GetHighscores().Clear();
        preset.GetHighscores().SetCount(count);
        for (uint8_t index = 0; index < count; index++)
        {
            const uint8_t* entryBuffer =
                buffer + LEGACY_HIGHSCORES_OFFSET +
                (static_cast<size_t>(index) * HIGHSCORE_ENTRY_SIZE);
            preset.GetHighscores().SetEntry(
                index,
                ReadFixedName(entryBuffer, HIGHSCORE_NAME_LENGTH),
                ReadUint32(entryBuffer + HIGHSCORE_NAME_LENGTH));
        }
        presets.MergeFixedPresets();
        return true;
    }

    /* static */ bool ApplicationFileSerializer::DecodeVersion3(
        const uint8_t* buffer,
        size_t length,
        const SettingsSchema& schema,
        Presets& presets)
    {
        if (length < SINGLE_PRESET_FILE_SIZE)
        {
            return false;
        }

        const uint8_t count = buffer[NUMBER_OF_PRESETS_OFFSET];
        if ((count < MIN_NUMBER_OF_PRESETS) ||
            (count > MAX_NUMBER_OF_PRESETS))
        {
            return false;
        }

        const size_t expectedLength =
            PRESETS_OFFSET + (static_cast<size_t>(count) * PRESET_RECORD_SIZE);
        if (length != expectedLength)
        {
            return false;
        }

        if (buffer[LAST_SELECTED_PRESET_OFFSET] >= count)
        {
            return false;
        }

        presets.SetLoaded(schema, count, buffer[LAST_SELECTED_PRESET_OFFSET]);
        for (uint8_t index = 0; index < count; index++)
        {
            Preset& preset = presets.GetPreset(index);
            const uint8_t* record = buffer + PRESETS_OFFSET +
                (static_cast<size_t>(index) * PRESET_RECORD_SIZE);

            preset.SetApplicationVersion(
                record[PRESET_APPLICATION_VERSION_OFFSET]);
            std::string name = ReadFixedName(
                record + PRESET_NAME_OFFSET, PRESET_NAME_LENGTH);
            if (name.empty())
            {
                name = Presets::DEFAULT_NAME;
            }
            preset.SetName(name);

            if (!DecodeSettings(
                    record + PRESET_SETTINGS_OFFSET,
                    SETTINGS_BLOCK_LENGTH,
                    preset.GetSettings()))
            {
                return false;
            }

            if (!ReadHighscores(record, PRESET_RECORD_SIZE,
                    preset.GetHighscores()))
            {
                return false;
            }
        }
        presets.MergeFixedPresets();
        return true;
    }

    /* static */ bool ApplicationFileSerializer::DecodeVersion2(
        const uint8_t* buffer,
        size_t length,
        const SettingsSchema& schema,
        Presets& presets)
    {
        if (length < SINGLE_PRESET_FILE_SIZE)
        {
            return false;
        }

        const uint8_t count = buffer[NUMBER_OF_PRESETS_OFFSET];
        if ((count < MIN_NUMBER_OF_PRESETS) ||
            (count > MAX_NUMBER_OF_PRESETS))
        {
            return false;
        }

        const size_t expectedLength =
            PRESETS_OFFSET + (static_cast<size_t>(count) * PRESET_RECORD_SIZE);
        if (length != expectedLength)
        {
            return false;
        }

        if (buffer[LAST_SELECTED_PRESET_OFFSET] >= count)
        {
            return false;
        }

        presets.SetLoaded(schema, count, buffer[LAST_SELECTED_PRESET_OFFSET]);
        for (uint8_t index = 0; index < count; index++)
        {
            Preset& preset = presets.GetPreset(index);
            const uint8_t* record = buffer + PRESETS_OFFSET +
                (static_cast<size_t>(index) * PRESET_RECORD_SIZE);

            preset.SetApplicationVersion(
                record[PRESET_APPLICATION_VERSION_OFFSET]);
            std::string name = ReadFixedName(
                record + PRESET_NAME_OFFSET, PRESET_NAME_LENGTH);
            if (name.empty())
            {
                name = Presets::DEFAULT_NAME;
            }
            preset.SetName(name);

            if (!DecodeSettingsByPosition(
                    record + PRESET_SETTINGS_OFFSET,
                    SETTINGS_BLOCK_LENGTH,
                    preset.GetSettings()))
            {
                return false;
            }

            if (!ReadHighscores(record, PRESET_RECORD_SIZE,
                    preset.GetHighscores()))
            {
                return false;
            }
        }
        presets.MergeFixedPresets();
        return true;
    }

    /* static */ bool ApplicationFileSerializer::Decode(
        const uint8_t* buffer,
        size_t length,
        M20::Applications::EApplicationId applicationId,
        const SettingsSchema& schema,
        Presets& presets)
    {
        if ((buffer == nullptr) || (length < HEADER_SIZE))
        {
            return false;
        }

        const uint16_t storedCrc = ReadUint16(buffer + CHECKSUM_OFFSET);
        const uint16_t calculatedCrc = CalculateCrc16(
            buffer + FORMAT_VERSION_OFFSET, length - FORMAT_VERSION_OFFSET);
        if (storedCrc != calculatedCrc)
        {
            return false;
        }

        if (ReadUint16(buffer + APPLICATION_ID_OFFSET) !=
            static_cast<uint16_t>(applicationId))
        {
            return false;
        }

        if (buffer[NUMBER_OF_VERSIONS_OFFSET] == 0U)
        {
            return false;
        }

        const uint8_t version = buffer[FORMAT_VERSION_OFFSET];
        switch (version)
        {
        case FORMAT_VERSION:
            return DecodeVersion3(buffer, length, schema, presets);

        case LEGACY_FORMAT_VERSION_2:
            return DecodeVersion2(buffer, length, schema, presets);

        case LEGACY_FORMAT_VERSION:
            if (length != LEGACY_FILE_SIZE)
            {
                return false;
            }
            return DecodeLegacyVersion1(buffer, schema, presets);

        default:
            return false;
        }
    }
} // namespace M20::Settings

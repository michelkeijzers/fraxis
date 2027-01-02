// @file Presets.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Presets.hpp"
#include <algorithm>
#include <array>

namespace M20::Settings
{
    namespace
    {
        std::array<char, Presets::MAX_NAME_LENGTH> MakePresetNumberName(
            uint8_t number,
            uint8_t& length)
        {
            std::array<char, Presets::MAX_NAME_LENGTH> name{};
            constexpr std::string_view PREFIX = "Preset ";
            length = 0;
            for (const char character : PREFIX)
            {
                name[length] = character;
                ++length;
            }
            if (number >= 10U)
            {
                name[length] = static_cast<char>('0' + (number / 10U));
                ++length;
            }
            name[length] = static_cast<char>('0' + (number % 10U));
            ++length;
            return name;
        }

        void ApplyFixedSettings(
            Preset& preset,
            std::span<const FixedSettingValue> values)
        {
            for (const FixedSettingValue& fixed : values)
            {
                SettingValue* value =
                    preset.GetSettings().GetValue(fixed.settingName);
                if ((value == nullptr) || (value->GetType() != fixed.type))
                {
                    continue;
                }

                switch (fixed.type)
                {
                case ESettingType::Int:
                    value->SetInt(fixed.intValue);
                    break;
                case ESettingType::Float:
                    value->SetFloat(fixed.floatValue);
                    break;
                case ESettingType::String:
                    value->SetString(fixed.stringValue);
                    break;
                case ESettingType::Bool:
                    value->SetBool(fixed.boolValue);
                    break;
                case ESettingType::Enum:
                    value->SetEnumIndex(fixed.enumIndex);
                    break;
                default:
                    break;
                }
            }
        }

        struct FixedPresetEntry
        {
            const FixedPresetDefinition *definition{nullptr};
            M20::Games::Highscores highscores;
            bool hasHighscores{false};
        };

        using FixedEntryArray =
            std::array<FixedPresetEntry, Presets::MAX_NUMBER_OF_PRESETS>;

        FixedPresetEntry *FindFixedEntry(FixedEntryArray &entries,
                                         uint8_t count, std::string_view name)
        {
            uint8_t index = 0;
            for (FixedPresetEntry &entry : entries)
            {
                if (index >= count)
                {
                    break;
                }
                if ((entry.definition != nullptr) &&
                    (entry.definition->name == name))
                {
                    return &entry;
                }
                ++index;
            }
            return nullptr;
        }

        uint8_t CollectFixedEntries(const SettingsSchema &schema,
                                    FixedEntryArray &entries)
        {
            uint8_t count = 0;
            for (const FixedPresetDefinition &definition :
                 schema.GetFixedPresets())
            {
                if (count >= Presets::MAX_NUMBER_OF_PRESETS)
                {
                    break;
                }
                if (!Presets::IsValidName(definition.name) ||
                    (FindFixedEntry(entries, count, definition.name) !=
                     nullptr))
                {
                    continue;
                }
                for (FixedPresetEntry &entry : entries)
                {
                    if (entry.definition != nullptr)
                    {
                        continue;
                    }
                    entry.definition = &definition;
                    ++count;
                    break;
                }
            }
            return count;
        }

        bool HasKeptName(const Presets &presets, uint8_t count,
                         std::string_view name)
        {
            for (uint8_t index = 0; index < count; index++)
            {
                if (presets.GetPreset(index).GetName() == name)
                {
                    return true;
                }
            }
            return false;
        }

        // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
        uint8_t MoveStoredPresets(Presets &presets, uint8_t keptCount,
                                  uint8_t fixedCount)
        {
            const auto maxStored = static_cast<uint8_t>(
                Presets::MAX_NUMBER_OF_PRESETS - fixedCount);
            const auto storedToKeep = std::min<uint8_t>(keptCount, maxStored);
            for (uint8_t index = storedToKeep; index > 0; index--)
            {
                const auto source = static_cast<uint8_t>(index - 1U);
                const auto destination =
                    static_cast<uint8_t>(source + fixedCount);
                if (destination != source)
                {
                    presets.GetPreset(destination) = presets.GetPreset(source);
                }
            }
            return storedToKeep;
        }

        void ApplyFixedEntries(Presets &presets, const FixedEntryArray &entries,
                               uint8_t count, const SettingsSchema &schema)
        {
            uint8_t index = 0;
            for (const FixedPresetEntry &entry : entries)
            {
                if ((index >= count) || (entry.definition == nullptr))
                {
                    break;
                }
                Preset &preset = presets.GetPreset(index);
                preset.Reset(schema);
                preset.SetName(entry.definition->name);
                ApplyFixedSettings(preset, entry.definition->values);
                if (entry.hasHighscores)
                {
                    preset.GetHighscores() = entry.highscores;
                }
                ++index;
            }
        }

        uint8_t FindPresetIndex(const Presets &presets, uint8_t count,
                                std::string_view name)
        {
            for (uint8_t index = 0; index < count; index++)
            {
                if (presets.GetPreset(index).GetName() == name)
                {
                    return index;
                }
            }
            return 0;
        }

        void ClearUnusedPresets(Presets &presets, uint8_t count)
        {
            for (uint8_t index = count; index < Presets::MAX_NUMBER_OF_PRESETS;
                 index++)
            {
                presets.GetPreset(index).Clear();
            }
        }
    }

    void Presets::ClearPresets()
    {
        for (uint8_t index = 0; index < MAX_NUMBER_OF_PRESETS; index++)
        {
            GetPreset(index).Clear();
        }
    }

    bool Presets::HasName(std::string_view name, uint8_t count) const
    {
        for (uint8_t index = 0; index < count; index++)
        {
            if (_presets[index].GetName() == name)
            {
                return true;
            }
        }
        return false;
    }

    uint8_t Presets::AddFixedPresets(
        const Preset* stored,
        uint8_t storedCount)
    {
        _count = 0;
        if (_schema == nullptr)
        {
            return 0;
        }

        for (const FixedPresetDefinition& definition :
            _schema->GetFixedPresets())
        {
            if (_count >= MAX_NUMBER_OF_PRESETS)
            {
                break;
            }
            if (!IsValidName(definition.name) ||
                HasName(definition.name, _count))
            {
                continue;
            }

            Preset& preset = _presets[_count];
            preset.Reset(*_schema);
            preset.SetName(definition.name);
            ApplyFixedSettings(preset, definition.values);
            if (stored != nullptr)
            {
                for (uint8_t index = 0; index < storedCount; index++)
                {
                    if (stored[index].GetName() == definition.name)
                    {
                        preset.GetHighscores() =
                            stored[index].GetHighscores();
                        break;
                    }
                }
            }
            ++_count;
        }
        return _count;
    }

    void Presets::Reset(const SettingsSchema& schema)
    {
        _schema = &schema;
        _lastSelectedIndex = 0;
        ClearPresets();
        _fixedCount = AddFixedPresets(nullptr, 0);

        if (!HasName(DEFAULT_NAME, _count) &&
            (_count < MAX_NUMBER_OF_PRESETS))
        {
            Preset& preset = _presets[_count];
            preset.Reset(schema);
            preset.SetName(DEFAULT_NAME);
            ++_count;
        }
    }

    void Presets::ResetSettings()
    {
        if (_schema == nullptr)
        {
            return;
        }

        for (uint8_t index = 0; index < _count; index++)
        {
            Preset& preset = _presets[index];
            preset.GetSettings().Reset(*_schema);
            if (!IsFixedIndex(index))
            {
                continue;
            }

            for (const FixedPresetDefinition& definition :
                _schema->GetFixedPresets())
            {
                if (definition.name == preset.GetName())
                {
                    ApplyFixedSettings(preset, definition.values);
                    break;
                }
            }
        }
    }

    void Presets::MergeFixedPresets()
    {
        if (_schema == nullptr)
        {
            return;
        }

        const uint8_t storedCount = _count;
        std::array<char, MAX_NAME_LENGTH + 1> storedSelectedName{};
        const uint8_t selectedIndex = _lastSelectedIndex;
        if (selectedIndex < storedCount)
        {
            const std::string_view name = GetPreset(selectedIndex).GetName();
            const size_t length =
                std::min<size_t>(name.size(), MAX_NAME_LENGTH);
            std::copy_n(name.begin(), length, storedSelectedName.begin());
        }

        FixedEntryArray fixedEntries{};
        const uint8_t fixedCount = CollectFixedEntries(*_schema, fixedEntries);

        uint8_t keptCount = 0;
        for (uint8_t storedIndex = 0; storedIndex < storedCount; storedIndex++)
        {
            const Preset &stored = GetPreset(storedIndex);
            const std::string_view name = stored.GetName();
            FixedPresetEntry *fixedEntry =
                FindFixedEntry(fixedEntries, fixedCount, name);
            if (fixedEntry != nullptr)
            {
                if (!fixedEntry->hasHighscores)
                {
                    fixedEntry->highscores = stored.GetHighscores();
                    fixedEntry->hasHighscores = true;
                }
                continue;
            }
            if (HasKeptName(*this, keptCount, name))
            {
                continue;
            }
            if (keptCount != storedIndex)
            {
                GetPreset(keptCount) = stored;
            }
            ++keptCount;
        }

        const uint8_t storedToKeep =
            MoveStoredPresets(*this, keptCount, fixedCount);
        ApplyFixedEntries(*this, fixedEntries, fixedCount, *_schema);
        _fixedCount = fixedCount;
        _count = static_cast<uint8_t>(fixedCount + storedToKeep);
        const std::string_view selectedName(storedSelectedName.data());
        _lastSelectedIndex = FindPresetIndex(*this, _count, selectedName);
        ClearUnusedPresets(*this, _count);
    }

    /* static */ bool Presets::IsValidName(std::string_view name)
    {
        if (name.empty() || (name.size() > MAX_NAME_LENGTH))
        {
            return false;
        }

        for (const char character : name)
        {
            const bool valid =
                ((character >= 'A') && (character <= 'Z')) ||
                ((character >= 'a') && (character <= 'z')) ||
                ((character >= '0') && (character <= '9')) ||
                (character == ' ') ||
                (character == '-');
            if (!valid)
            {
                return false;
            }
        }
        return true;
    }

    /* static */ bool Presets::IsValidFixedPresets(
        const SettingsSchema& schema)
    {
        const auto fixedPresets = schema.GetFixedPresets();
        if (fixedPresets.size() > MAX_NUMBER_OF_PRESETS)
        {
            return false;
        }

        for (size_t presetIndex = 0; presetIndex < fixedPresets.size();
             presetIndex++)
        {
            const FixedPresetDefinition& preset = fixedPresets[presetIndex];
            if (!IsValidName(preset.name))
            {
                return false;
            }
            for (size_t other = 0; other < presetIndex; other++)
            {
                if (fixedPresets[other].name == preset.name)
                {
                    return false;
                }
            }

            for (size_t valueIndex = 0; valueIndex < preset.values.size();
                 valueIndex++)
            {
                const FixedSettingValue& fixed = preset.values[valueIndex];
                for (size_t earlier = 0; earlier < valueIndex; earlier++)
                {
                    if (preset.values[earlier].settingName == fixed.settingName)
                    {
                        return false;
                    }
                }

                const SettingDefinition* definition =
                    schema.Find(fixed.settingName);
                if ((definition == nullptr) ||
                    (definition->type != fixed.type))
                {
                    return false;
                }

                switch (fixed.type)
                {
                case ESettingType::Int:
                    if ((fixed.intValue < definition->minInt) ||
                        (fixed.intValue > definition->maxInt))
                    {
                        return false;
                    }
                    break;

                case ESettingType::Float:
                    if (!(fixed.floatValue >= definition->minFloat) ||
                        !(fixed.floatValue <= definition->maxFloat))
                    {
                        return false;
                    }
                    break;

                case ESettingType::String:
                    if (fixed.stringValue.size() >
                        std::min<size_t>(definition->maxLength,
                            MAX_STRING_LENGTH))
                    {
                        return false;
                    }
                    break;

                case ESettingType::Bool:
                    break;

                case ESettingType::Enum:
                    if (definition->enumOptions.empty() ||
                        (fixed.enumIndex >= definition->enumOptions.size()))
                    {
                        return false;
                    }
                    break;

                default:
                    return false;
                }
            }
        }
        return true;
    }

    bool Presets::Add()
    {
        if (_schema == nullptr)
        {
            return false;
        }
        if (_count >= MAX_NUMBER_OF_PRESETS)
        {
            return false;
        }

        uint8_t nameLength = 0;
        bool found = false;
        std::array<char, Presets::MAX_NAME_LENGTH> name{};
        for (uint8_t number = 1; number <= MAX_NUMBER_OF_PRESETS; number++)
        {
            name = MakePresetNumberName(number, nameLength);
            const std::string_view candidate(name.data(), nameLength);
            if (!HasName(candidate, _count))
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            return false;
        }

        _presets[_count] = _presets[_lastSelectedIndex];
        _presets[_count].GetHighscores().Clear();
        _presets[_count].SetName(
            std::string_view(name.data(), nameLength));
        ++_count;
        return true;
    }

    bool Presets::Rename(uint8_t index, std::string_view name)
    {
        if (!IsValidIndex(index) || IsFixedIndex(index) || !IsValidName(name))
        {
            return false;
        }

        for (uint8_t other = 0; other < _count; other++)
        {
            if ((other != index) && (_presets[other].GetName() == name))
            {
                return false;
            }
        }

        _presets[index].SetName(name);
        return true;
    }

    bool Presets::Delete(uint8_t index)
    {
        if (!IsValidIndex(index) || IsFixedIndex(index))
        {
            return false;
        }
        if (_count <= 1U)
        {
            return false;
        }
        if (index == _lastSelectedIndex)
        {
            return false;
        }

        for (uint8_t current = index; current < (_count - 1U); current++)
        {
            _presets[current] = _presets[current + 1U];
        }
        --_count;
        GetPreset(_count).Clear();

        if (index < _lastSelectedIndex)
        {
            --_lastSelectedIndex;
        }
        return true;
    }
} // namespace M20::Settings

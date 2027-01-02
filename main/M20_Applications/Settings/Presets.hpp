// @file Presets.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "SettingsModel.hpp"
#include "../Games/Highscores.hpp"
#include <array>
#include <cstdint>
#include <string_view>

namespace M20::Settings
{
    class ApplicationFileSerializer;

    /// @brief One preset: a name, a complete set of settings and highscores.
    class Preset
    {
    public:
        Preset() = default;

        explicit Preset(const SettingsSchema& schema)
        :
            _name{},
            _settings(schema),
            _highscores{},
            _applicationVersion(1)
        {
            // No functionality required.
        }

        void Clear()
        {
            _name.fill('\0');
            _settings.Clear();
            _highscores.Clear();
            _applicationVersion = 1;
        }

        void Reset(const SettingsSchema &schema)
        {
            _name.fill('\0');
            _settings.Reset(schema);
            _highscores.Clear();
            _applicationVersion = 1;
        }

        [[nodiscard]] std::string_view GetName() const
        {
            size_t length = 0;
            while ((length < MAX_NAME_LENGTH) && (_name[length] != '\0'))
            {
                ++length;
            }
            return std::string_view(_name.data(), length);
        }

        /// @brief Sets the name; the name is cut to 8 characters.
        void SetName(std::string_view name)
        {
            _name.fill('\0');
            const size_t length = std::min<size_t>(name.size(), MAX_NAME_LENGTH);
            for (size_t index = 0; index < length; index++)
            {
                _name[index] = name[index];
            }
        }

        [[nodiscard]] Settings& GetSettings() { return _settings; }

        [[nodiscard]] const Settings& GetSettings() const { return _settings; }

        [[nodiscard]] M20::Games::Highscores& GetHighscores()
        {
            return _highscores;
        }

        [[nodiscard]] const M20::Games::Highscores& GetHighscores() const
        {
            return _highscores;
        }

        [[nodiscard]] uint8_t GetApplicationVersion() const
        {
            return _applicationVersion;
        }

        void SetApplicationVersion(uint8_t applicationVersion)
        {
            _applicationVersion = applicationVersion;
        }

        static constexpr uint8_t MAX_NAME_LENGTH = 8;

    private:
        std::array<char, MAX_NAME_LENGTH + 1> _name{};

        Settings _settings{};

        M20::Games::Highscores _highscores{};

        uint8_t _applicationVersion{ 1 };
    };

    /// @brief The presets of one application.
    class Presets
    {
    public:
        static constexpr uint8_t MAX_NUMBER_OF_PRESETS = 8;

        static constexpr uint8_t MAX_NAME_LENGTH = Preset::MAX_NAME_LENGTH;

        static constexpr char DEFAULT_NAME[] = "Default";

        Presets() = default;

        explicit Presets(const SettingsSchema& schema)
        {
            Reset(schema);
        }

        /// @brief Sets the fixed presets of the schema, followed by one preset
        /// named Default with the schema defaults when that name is free.
        void Reset(const SettingsSchema& schema);

        [[nodiscard]] bool IsInitialized() const { return _schema != nullptr; }

        [[nodiscard]] uint8_t GetCount() const { return _count; }

        [[nodiscard]] bool IsValidIndex(uint8_t index) const
        {
            return index < _count;
        }

        /// @brief Number of fixed presets defined in firmware. They come first.
        [[nodiscard]] uint8_t GetFixedCount() const { return _fixedCount; }

        [[nodiscard]] bool IsFixedIndex(uint8_t index) const
        {
            return index < _fixedCount;
        }

        [[nodiscard]] Preset& GetPreset(uint8_t index)
        {
            return _presets[index];
        }

        [[nodiscard]] const Preset& GetPreset(uint8_t index) const
        {
            return _presets[index];
        }

        [[nodiscard]] uint8_t GetLastSelectedIndex() const
        {
            return _lastSelectedIndex;
        }

        /// @brief Marks a preset as the last selected preset.
        /// @return True when the index is valid.
        bool SetLastSelectedIndex(uint8_t index)
        {
            if (!IsValidIndex(index))
            {
                return false;
            }
            _lastSelectedIndex = index;
            return true;
        }

        [[nodiscard]] Preset& GetSelectedPreset()
        {
            return _presets[_lastSelectedIndex];
        }

        [[nodiscard]] const Preset& GetSelectedPreset() const
        {
            return _presets[_lastSelectedIndex];
        }

        /// @brief Adds a copy of the selected preset.
        /// The name is Preset 1, Preset 2, ... for the first free number.
        /// @return True when the preset is added; false when the list is full.
        bool Add();

        /// @brief Checks the preset name rules: 1 to 8 characters from
        /// A-Z, 0-9, space and '-'.
        [[nodiscard]] static bool IsValidName(std::string_view name);

        /// @brief Checks the fixed presets of a schema. Names must be valid
        /// and unique. Every fixed value must refer to a schema setting of
        /// the same type, with a value inside the limits of that setting.
        [[nodiscard]] static bool IsValidFixedPresets(
            const SettingsSchema& schema);

        /// @brief Renames a preset.
        /// @return True when the name is valid and not used by another preset.
        bool Rename(uint8_t index, std::string_view name);

        /// @brief Deletes a preset. The last selected preset cannot be deleted.
        /// @return True when the preset is deleted.
        bool Delete(uint8_t index);

        /// @brief Resets the settings of all presets to their defaults.
        /// Fixed presets get their fixed values again. Preset names, the
        /// number of presets, the last selected preset and highscores stay.
        void ResetSettings();

    private:
        friend class ApplicationFileSerializer;

        void ClearPresets();

        /// @brief Adds the fixed presets of the schema.
        /// @param stored Loaded presets to take highscores from, or nullptr.
        /// @param storedCount Number of loaded presets.
        /// @return Number of fixed presets added.
        uint8_t AddFixedPresets(const Preset* stored, uint8_t storedCount);

        [[nodiscard]] bool HasName(
            std::string_view name, uint8_t count) const;

        /// @brief Replaces all presets, used by the serializer.
        void SetLoaded(const SettingsSchema& schema,
            uint8_t count,
            uint8_t lastSelectedIndex)
        {
            _schema = &schema;
            _count = std::min<uint8_t>(count, MAX_NUMBER_OF_PRESETS);
            _fixedCount = 0;
            _lastSelectedIndex = (_count > 0)
                ? std::min<uint8_t>(
                    lastSelectedIndex, static_cast<uint8_t>(_count - 1U))
                : 0;
            ClearPresets();
            for (uint8_t index = 0; index < _count; index++)
            {
                GetPreset(index).Reset(schema);
            }
        }

        /// @brief Mixes the fixed presets from the schema with loaded presets.
        /// Fixed presets keep their code values but retain loaded highscores.
        /// User presets with the same name as a fixed preset are skipped.
        void MergeFixedPresets();

        const SettingsSchema* _schema{ nullptr };

        std::array<Preset, MAX_NUMBER_OF_PRESETS> _presets{};

        uint8_t _count{ 0 };

        uint8_t _fixedCount{ 0 };

        uint8_t _lastSelectedIndex{ 0 };
    };
} // namespace M20::Settings

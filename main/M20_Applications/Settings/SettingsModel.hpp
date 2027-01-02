// @file SettingsModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <string_view>

namespace M20::Settings
{
    inline constexpr uint8_t MAX_NUMBER_OF_SETTINGS = 16;

    inline constexpr uint8_t MAX_SETTING_NAME_LENGTH = 16;

    inline constexpr uint8_t MAX_STRING_LENGTH = 16;

    /// @brief The five setting types of the settings model.
    enum class ESettingType : uint8_t
    {
        Int,
        Float,
        String,
        Bool,
        Enum
    };

    /// @brief One value of an enum setting. Names and values are per app.
    struct EnumOption
    {
        std::string_view name;
        int32_t value;
    };

    /// @brief Describes one setting of an application.
    /// The application defines this in firmware; it is not stored on the SD card.
    struct SettingDefinition
    {
        std::string_view name;

        ESettingType type = ESettingType::Int;

        // Int
        int32_t defaultInt = 0;
        int32_t minInt = 0;
        int32_t maxInt = 0;
        int32_t stepInt = 1;
        std::string_view intZeroText{};

        // Float
        float defaultFloat = 0.0F;
        float minFloat = 0.0F;
        float maxFloat = 0.0F;
        float stepFloat = 1.0F;

        // String
        uint8_t maxLength = MAX_STRING_LENGTH;
        std::string_view defaultString{};

        // Bool
        bool defaultBool = false;
        std::string_view boolOffText = "Off";
        std::string_view boolOnText = "On";

        // Enum
        uint8_t defaultEnumIndex = 0;
        std::span<const EnumOption> enumOptions{};
    };

    inline SettingDefinition MakeIntSetting(
        std::string_view name,
        int32_t defaultValue,
        int32_t minimum,
        int32_t maximum,
        int32_t step = 1,
        std::string_view zeroText = {})
    {
        SettingDefinition definition{};
        definition.name = name;
        definition.type = ESettingType::Int;
        definition.defaultInt = defaultValue;
        definition.minInt = minimum;
        definition.maxInt = maximum;
        definition.stepInt = (step > 0) ? step : 1;
        definition.intZeroText = zeroText;
        return definition;
    }

    inline SettingDefinition MakeFloatSetting(
        std::string_view name,
        float defaultValue,
        float minimum,
        float maximum,
        float step = 1.0F)
    {
        SettingDefinition definition{};
        definition.name = name;
        definition.type = ESettingType::Float;
        definition.defaultFloat = defaultValue;
        definition.minFloat = minimum;
        definition.maxFloat = maximum;
        definition.stepFloat = (step > 0.0F) ? step : 1.0F;
        return definition;
    }

    inline SettingDefinition MakeStringSetting(
        std::string_view name,
        std::string_view defaultValue,
        uint8_t maximumLength = MAX_STRING_LENGTH)
    {
        SettingDefinition definition{};
        definition.name = name;
        definition.type = ESettingType::String;
        definition.defaultString = defaultValue;
        definition.maxLength = (std::min)(maximumLength, MAX_STRING_LENGTH);
        return definition;
    }

    inline SettingDefinition MakeBoolSetting(
        std::string_view name,
        bool defaultValue = false,
        std::string_view offText = "Off",
        std::string_view onText = "On")
    {
        SettingDefinition definition{};
        definition.name = name;
        definition.type = ESettingType::Bool;
        definition.defaultBool = defaultValue;
        definition.boolOffText = offText;
        definition.boolOnText = onText;
        return definition;
    }

    inline SettingDefinition MakeEnumSetting(
        std::string_view name,
        uint8_t defaultIndex,
        std::span<const EnumOption> options)
    {
        SettingDefinition definition{};
        definition.name = name;
        definition.type = ESettingType::Enum;
        definition.defaultEnumIndex = defaultIndex;
        definition.enumOptions = options;
        return definition;
    }

    /// @brief One setting value of a fixed preset. Applied by setting name.
    struct FixedSettingValue
    {
        std::string_view settingName;
        ESettingType type = ESettingType::Int;
        int32_t intValue = 0;
        float floatValue = 0.0F;
        bool boolValue = false;
        uint8_t enumIndex = 0;
        std::string_view stringValue{};
    };

    inline FixedSettingValue MakeFixedIntValue(
        std::string_view settingName,
        int32_t value)
    {
        FixedSettingValue fixed{};
        fixed.settingName = settingName;
        fixed.type = ESettingType::Int;
        fixed.intValue = value;
        return fixed;
    }

    inline FixedSettingValue MakeFixedFloatValue(
        std::string_view settingName,
        float value)
    {
        FixedSettingValue fixed{};
        fixed.settingName = settingName;
        fixed.type = ESettingType::Float;
        fixed.floatValue = value;
        return fixed;
    }

    inline FixedSettingValue MakeFixedStringValue(
        std::string_view settingName,
        std::string_view value)
    {
        FixedSettingValue fixed{};
        fixed.settingName = settingName;
        fixed.type = ESettingType::String;
        fixed.stringValue = value;
        return fixed;
    }

    inline FixedSettingValue MakeFixedBoolValue(
        std::string_view settingName,
        bool value)
    {
        FixedSettingValue fixed{};
        fixed.settingName = settingName;
        fixed.type = ESettingType::Bool;
        fixed.boolValue = value;
        return fixed;
    }

    inline FixedSettingValue MakeFixedEnumValue(
        std::string_view settingName,
        uint8_t enumIndex)
    {
        FixedSettingValue fixed{};
        fixed.settingName = settingName;
        fixed.type = ESettingType::Enum;
        fixed.enumIndex = enumIndex;
        return fixed;
    }

    /// @brief A preset defined in firmware, with fixed name and setting values.
    struct FixedPresetDefinition
    {
        std::string_view name;
        std::span<const FixedSettingValue> values{};
    };

    /// @brief One value of a setting. The value is clamped to the definition.
    class SettingValue
    {
    public:
        SettingValue() = default;

        explicit SettingValue(const SettingDefinition& definition)
        {
            Reset(definition);
        }

        void Reset(const SettingDefinition& definition)
        {
            _definition = &definition;
            _int = definition.defaultInt;
            _float = definition.defaultFloat;
            _bool = definition.defaultBool;
            _enumIndex = definition.defaultEnumIndex;
            _string.fill(0);
            _stringLength = 0;
            SetString(definition.defaultString);
            Clamp();
        }

        [[nodiscard]] const SettingDefinition* GetDefinition() const
        {
            return _definition;
        }

        [[nodiscard]] ESettingType GetType() const
        {
            return (_definition != nullptr) ? _definition->type : ESettingType::Int;
        }

        [[nodiscard]] bool IsValid() const { return _definition != nullptr; }

        [[nodiscard]] int32_t GetInt() const { return _int; }

        void SetInt(int32_t value)
        {
            _int = value;
            Clamp();
        }

        [[nodiscard]] float GetFloat() const { return _float; }

        void SetFloat(float value)
        {
            _float = value;
            Clamp();
        }

        [[nodiscard]] std::string_view GetString() const
        {
            return std::string_view(_string.data(), _stringLength);
        }

        void SetString(std::string_view value)
        {
            const size_t maximum = GetMaximumStringLength();
            const size_t length = (std::min)(value.size(), maximum);
            _string.fill(0);
            for (size_t index = 0; index < length; index++)
            {
                _string[index] = value[index];
            }
            _stringLength = static_cast<uint8_t>(length);
        }

        [[nodiscard]] bool GetBool() const { return _bool; }

        void SetBool(bool value) { _bool = value; }

        void ToggleBool() { _bool = !_bool; }

        [[nodiscard]] uint8_t GetEnumIndex() const { return _enumIndex; }

        void SetEnumIndex(uint8_t index)
        {
            _enumIndex = index;
            Clamp();
        }

        [[nodiscard]] int32_t GetEnumValue() const
        {
            if ((_definition == nullptr) || _definition->enumOptions.empty())
            {
                return 0;
            }
            return _definition->enumOptions[_enumIndex].value;
        }

        [[nodiscard]] std::string_view GetEnumName() const
        {
            if ((_definition == nullptr) || _definition->enumOptions.empty())
            {
                return {};
            }
            return _definition->enumOptions[_enumIndex].name;
        }

        void Clamp()
        {
            if (_definition == nullptr)
            {
                return;
            }

            switch (_definition->type)
            {
            case ESettingType::Int:
                _int = std::clamp(
                    _int, _definition->minInt, _definition->maxInt);
                break;

            case ESettingType::Float:
                _float = std::clamp(
                    _float, _definition->minFloat, _definition->maxFloat);
                break;

            case ESettingType::String:
                if (_stringLength > GetMaximumStringLength())
                {
                    const size_t length = GetMaximumStringLength();
                    for (size_t index = length; index < _string.size(); index++)
                    {
                        _string[index] = 0;
                    }
                    _stringLength = static_cast<uint8_t>(length);
                }
                break;

            case ESettingType::Bool:
                _bool = static_cast<bool>(_bool);
                break;

            case ESettingType::Enum:
                if (_definition->enumOptions.empty())
                {
                    _enumIndex = 0;
                }
                else if (_enumIndex >= _definition->enumOptions.size())
                {
                    _enumIndex = static_cast<uint8_t>(
                        _definition->enumOptions.size() - 1U);
                }
                break;

            default:
                break;
            }
        }

    private:
        [[nodiscard]] size_t GetMaximumStringLength() const
        {
            if (_definition == nullptr)
            {
                return 0;
            }
            return std::min<size_t>(_definition->maxLength, _string.size());
        }

        const SettingDefinition* _definition{ nullptr };

        int32_t _int{ 0 };

        float _float{ 0.0F };

        bool _bool{ false };

        uint8_t _enumIndex{ 0 };

        std::array<char, MAX_STRING_LENGTH> _string{};

        uint8_t _stringLength{ 0 };
    };

    /// @brief The list of setting definitions of one application.
    class SettingsSchema
    {
    public:
        SettingsSchema() = default;

        explicit SettingsSchema(
            std::span<const SettingDefinition> definitions,
            std::span<const FixedPresetDefinition> fixedPresets = {})
        :
            _definitions(definitions),
            _fixedPresets(fixedPresets)
        {
            // No functionality required.
        }

        [[nodiscard]] uint8_t GetCount() const
        {
            return static_cast<uint8_t>(std::min<size_t>(
                _definitions.size(), MAX_NUMBER_OF_SETTINGS));
        }

        [[nodiscard]] bool IsEmpty() const { return _definitions.empty(); }

        [[nodiscard]] const SettingDefinition& Get(uint8_t index) const
        {
            static const SettingDefinition empty{};
            if (index >= GetCount())
            {
                return empty;
            }
            return _definitions[index];
        }

        [[nodiscard]] const SettingDefinition* Find(std::string_view name) const
        {
            for (uint8_t index = 0; index < GetCount(); index++)
            {
                if (_definitions[index].name == name)
                {
                    return &_definitions[index];
                }
            }
            return nullptr;
        }

        /// @brief Fixed presets defined in firmware for this application.
        [[nodiscard]] std::span<const FixedPresetDefinition>
            GetFixedPresets() const
        {
            return _fixedPresets;
        }

    private:
        std::span<const SettingDefinition> _definitions{};

        std::span<const FixedPresetDefinition> _fixedPresets{};
    };

    /// @brief The setting values of one preset, in schema order.
    class Settings
    {
    public:
        Settings() = default;

        explicit Settings(const SettingsSchema& schema)
        {
            Reset(schema);
        }

        void Clear()
        {
            _schema = nullptr;
            _count = 0;
            for (SettingValue &value : _values)
            {
                value = SettingValue{};
            }
        }

        void Reset(const SettingsSchema& schema)
        {
            _schema = &schema;
            _count = schema.GetCount();
            for (uint8_t index = 0; index < _count; index++)
            {
                _values[index].Reset(schema.Get(index));
            }
            for (uint8_t index = _count; index < MAX_NUMBER_OF_SETTINGS; index++)
            {
                _values[index] = SettingValue{};
            }
        }

        [[nodiscard]] uint8_t GetCount() const { return _count; }

        [[nodiscard]] SettingValue* GetValue(uint8_t index)
        {
            if (index >= _count)
            {
                return nullptr;
            }
            return &_values[index];
        }

        [[nodiscard]] const SettingValue* GetValue(uint8_t index) const
        {
            if (index >= _count)
            {
                return nullptr;
            }
            return &_values[index];
        }

        [[nodiscard]] SettingValue* GetValue(std::string_view name)
        {
            if (_schema == nullptr)
            {
                return nullptr;
            }
            for (uint8_t index = 0; index < _count; index++)
            {
                if (_schema->Get(index).name == name)
                {
                    return &_values[index];
                }
            }
            return nullptr;
        }

        [[nodiscard]] const SettingValue* GetValue(
            std::string_view name) const
        {
            if (_schema == nullptr)
            {
                return nullptr;
            }
            for (uint8_t index = 0; index < _count; index++)
            {
                if (_schema->Get(index).name == name)
                {
                    return &_values[index];
                }
            }
            return nullptr;
        }

    private:
        const SettingsSchema* _schema{ nullptr };

        std::array<SettingValue, MAX_NUMBER_OF_SETTINGS> _values{};

        uint8_t _count{ 0 };
    };
} // namespace M20::Settings

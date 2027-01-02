// @file SettingsMenuStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SettingsMenuStates.hpp"
#include "States.hpp"
#include "../../M20_Applications/IApplicationCommands.hpp"
#include "../../M90_Utilities/Time/TimeUtilities.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace M27::States
{
    namespace
    {
        using EState = States::EState;
        using M20::Settings::ESettingType;
        using M20::Settings::Presets;
        using M20::Settings::Preset;
        using M20::Settings::SettingValue;

        constexpr std::chrono::microseconds LONG_PRESS_TIME(500'000);
        constexpr std::chrono::microseconds REPEAT_INTERVAL(200'000);
    }

    SettingsMenuStates::SettingsMenuStates(
        States& states,
        M20::ApplicationCommandsResolver applicationCommandsResolver,
        M90::Time::ITimeUtilities& timeUtilities)
    :
        _states(states),
        _applicationCommandsResolver(applicationCommandsResolver),
        _timeUtilities(timeUtilities),
        _applicationId(M20::Applications::EApplicationId::Count),
        _selectedPresetIndex(0),
        _selectedSettingIndex(0),
        _renaming(false),
        _renameName{},
        _renameLength(0),
        _renameCursor(0),
        _confirmDelete(false),
        _message{},
        _editValue{},
        _editCursor(0),
        _rightHeld(false),
        _rightLongFired(false),
        _rightPressTime(0),
        _leftHeld(false),
        _leftLongFired(false),
        _leftPressTime(0),
        _upHeld(false),
        _downHeld(false),
        _verticalLongFired(false),
        _verticalPressTime(0),
        _nextRepeat(0),
        _verticalDirection(0)
    {
        // No functionality required.
    }

    void SettingsMenuStates::Enter(
        M20::Applications::EApplicationId applicationId)
    {
        _applicationId = applicationId;
        _selectedPresetIndex = 0;
        _selectedSettingIndex = 0;
        _renaming = false;
        _confirmDelete = false;
        _message = {};
        ResetHolds();

        if (_applicationCommandsResolver)
        {
            // Loads the application file (format version 2) with its presets.
            _applicationCommandsResolver().RequestHighscores(applicationId);
        }

        const M20::Settings::Presets* presets = GetActivePresets();
        if (presets != nullptr)
        {
            _selectedPresetIndex = presets->GetLastSelectedIndex();
        }
    }

    M20::Applications::EApplicationId SettingsMenuStates::GetActiveApplicationId() const
    {
        if (static_cast<size_t>(_applicationId) >=
            static_cast<size_t>(M20::Applications::EApplicationId::Count))
        {
            return M20::Applications::EApplicationId::Count;
        }
        return _applicationId;
    }

    const Presets* SettingsMenuStates::GetActivePresets() const
    {
        if (!_applicationCommandsResolver)
        {
            return nullptr;
        }
        const auto applicationId = GetActiveApplicationId();
        if (applicationId == M20::Applications::EApplicationId::Count)
        {
            return nullptr;
        }
        return &_applicationCommandsResolver().GetPresets(applicationId);
    }

    Presets* SettingsMenuStates::GetEditablePresets()
    {
        if (!_applicationCommandsResolver)
        {
            return nullptr;
        }
        const auto applicationId = GetActiveApplicationId();
        if (applicationId == M20::Applications::EApplicationId::Count)
        {
            return nullptr;
        }
        return &_applicationCommandsResolver().EditPresets(applicationId);
    }

    Preset* SettingsMenuStates::GetSelectedPreset()
    {
        Presets* presets = GetEditablePresets();
        if ((presets == nullptr) || !presets->IsValidIndex(_selectedPresetIndex))
        {
            return nullptr;
        }
        return &presets->GetPreset(_selectedPresetIndex);
    }

    const Preset* SettingsMenuStates::GetSelectedPreset() const
    {
        const Presets* presets = GetActivePresets();
        if ((presets == nullptr) || !presets->IsValidIndex(_selectedPresetIndex))
        {
            return nullptr;
        }
        return &presets->GetPreset(_selectedPresetIndex);
    }

    SettingValue* SettingsMenuStates::GetSelectedSetting()
    {
        Preset* preset = GetSelectedPreset();
        if (preset == nullptr)
        {
            return nullptr;
        }
        return preset->GetSettings().GetValue(_selectedSettingIndex);
    }

    const SettingValue* SettingsMenuStates::GetSelectedSetting() const
    {
        const Preset* preset = GetSelectedPreset();
        if (preset == nullptr)
        {
            return nullptr;
        }
        return preset->GetSettings().GetValue(_selectedSettingIndex);
    }

    uint8_t SettingsMenuStates::GetSettingCount() const
    {
        const Preset* preset = GetSelectedPreset();
        return (preset != nullptr) ? preset->GetSettings().GetCount() : 0;
    }

    M20::Applications::EApplicationId SettingsMenuStates::GetApplicationId() const
    {
        return _applicationId;
    }

    const Presets* SettingsMenuStates::GetPresets() const
    {
        return GetActivePresets();
    }

    M20::Games::EHighscoresStatus SettingsMenuStates::GetStatus() const
    {
        if (!_applicationCommandsResolver)
        {
            return M20::Games::EHighscoresStatus::NotLoaded;
        }
        const auto applicationId = GetActiveApplicationId();
        if (applicationId == M20::Applications::EApplicationId::Count)
        {
            return M20::Games::EHighscoresStatus::NotLoaded;
        }
        return _applicationCommandsResolver().GetHighscoresStatus(applicationId);
    }

    uint8_t SettingsMenuStates::GetSelectedPresetIndex() const
    {
        return _selectedPresetIndex;
    }

    uint8_t SettingsMenuStates::GetSelectedSettingIndex() const
    {
        return _selectedSettingIndex;
    }

    bool SettingsMenuStates::IsRenaming() const
    {
        return _renaming;
    }

    std::string_view SettingsMenuStates::GetRenameName() const
    {
        return std::string_view(_renameName.data(), _renameLength);
    }

    uint8_t SettingsMenuStates::GetRenameCursor() const
    {
        return _renameCursor;
    }

    bool SettingsMenuStates::IsConfirmDelete() const
    {
        return _confirmDelete;
    }

    std::string_view SettingsMenuStates::GetMessage() const
    {
        return _message;
    }

    const SettingValue* SettingsMenuStates::GetEditValue() const
    {
        return &_editValue;
    }

    uint8_t SettingsMenuStates::GetEditCursor() const
    {
        return _editCursor;
    }

    /* static */ std::string SettingsMenuStates::FormatValue(
        const SettingValue& value)
    {
        if (!value.IsValid())
        {
            return {};
        }

        switch (value.GetType())
        {
        case ESettingType::Int:
        {
            const auto* definition = value.GetDefinition();
            if ((definition != nullptr) && (value.GetInt() == 0) &&
                !definition->intZeroText.empty())
            {
                return std::string(definition->intZeroText);
            }
            return std::to_string(value.GetInt());
        }

        case ESettingType::Float:
        {
            char buffer[24]{};
            std::snprintf(buffer, sizeof(buffer), "%.2f",
                static_cast<double>(value.GetFloat()));
            std::string text(buffer);
            while ((text.size() > 1U) && (text.back() == '0'))
            {
                text.pop_back();
            }
            if (!text.empty() && (text.back() == '.'))
            {
                text.pop_back();
            }
            return text;
        }

        case ESettingType::String:
            return std::string(value.GetString());

        case ESettingType::Bool:
        {
            const auto* definition = value.GetDefinition();
            if (definition == nullptr)
            {
                return value.GetBool() ? "On" : "Off";
            }
            return std::string(value.GetBool()
                ? definition->boolOnText
                : definition->boolOffText);
        }

        case ESettingType::Enum:
            return std::string(value.GetEnumName());

        default:
            return {};
        }
    }

    /* static */ std::string SettingsMenuStates::FormatLimit(
        const SettingValue& value)
    {
        if (!value.IsValid())
        {
            return {};
        }
        const auto* definition = value.GetDefinition();
        if (definition == nullptr)
        {
            return {};
        }

        switch (value.GetType())
        {
        case ESettingType::Int:
            return "(" + std::to_string(definition->minInt) + ".." +
                std::to_string(definition->maxInt) + ")";

        case ESettingType::Float:
        {
            char buffer[40]{};
            std::snprintf(buffer, sizeof(buffer), "(%.2f..%.2f)",
                static_cast<double>(definition->minFloat),
                static_cast<double>(definition->maxFloat));
            return std::string(buffer);
        }

        case ESettingType::String:
            return "(max " + std::to_string(definition->maxLength) + ")";

        case ESettingType::Bool:
            return "(" + std::string(definition->boolOffText) + "/" +
                std::string(definition->boolOnText) + ")";

        case ESettingType::Enum:
            return "(" + std::to_string(value.GetEnumIndex() + 1U) + "/" +
                std::to_string(definition->enumOptions.size()) + ")";

        default:
            return {};
        }
    }

    std::string SettingsMenuStates::FormatEditValue() const
    {
        return FormatValue(_editValue);
    }

    std::string SettingsMenuStates::FormatEditLimit() const
    {
        return FormatLimit(_editValue);
    }

    void SettingsMenuStates::StartEditSelectedSetting()
    {
        const Presets* presets = GetActivePresets();
        if ((presets != nullptr) &&
            presets->IsFixedIndex(_selectedPresetIndex))
        {
            _message = "Fixed preset";
            return;
        }
        if (SettingValue* setting = GetSelectedSetting(); setting != nullptr)
        {
            _message = {};
            _editValue = *setting;
            _editCursor = 0;
            _states.SetState(EState::S062_EditSetting);
        }
    }

    void SettingsMenuStates::ResetHolds()
    {
        _rightHeld = false;
        _rightLongFired = false;
        _leftHeld = false;
        _leftLongFired = false;
        _upHeld = false;
        _downHeld = false;
        _verticalLongFired = false;
        _verticalDirection = 0;
    }

    void SettingsMenuStates::ClearConfirmation()
    {
        _confirmDelete = false;
        _message = {};
    }

    void SettingsMenuStates::OpenSelectedPreset()
    {
        ClearConfirmation();
        Presets* presets = GetEditablePresets();
        if (presets == nullptr)
        {
            return;
        }
        presets->SetLastSelectedIndex(_selectedPresetIndex);
        if (_applicationCommandsResolver)
        {
            _applicationCommandsResolver().StorePresets(GetActiveApplicationId());
        }
        _selectedSettingIndex = 0;
        _states.SetState(States::EState::S061_SelectSetting);
    }

    void SettingsMenuStates::AddPreset()
    {
        ClearConfirmation();
        Presets* presets = GetEditablePresets();
        if (presets == nullptr)
        {
            return;
        }
        if (!presets->Add())
        {
            _message = "Presets full";
            return;
        }
        _selectedPresetIndex = static_cast<uint8_t>(presets->GetCount() - 1U);
        _message = {};
        if (_applicationCommandsResolver)
        {
            _applicationCommandsResolver().StorePresets(GetActiveApplicationId());
        }
        // Open the name editor directly for the new preset.
        StartRename();
        ResetHolds();
    }

    void SettingsMenuStates::StartRename()
    {
        const Preset* preset = GetSelectedPreset();
        if (preset == nullptr)
        {
            return;
        }
        const Presets* presets = GetActivePresets();
        if ((presets != nullptr) &&
            presets->IsFixedIndex(_selectedPresetIndex))
        {
            _message = "Fixed preset";
            return;
        }
        _renameName.fill(' ');
        const std::string_view name = preset->GetName();
        _renameLength = static_cast<uint8_t>(
            std::min<size_t>(name.size(), _renameName.size()));
        for (size_t index = 0; index < _renameLength; index++)
        {
            _renameName[index] = name[index];
        }
        _renameCursor = 0;
        _renaming = true;
        _confirmDelete = false;
        _message = {};
    }

    void SettingsMenuStates::ConfirmRename()
    {
        Presets* presets = GetEditablePresets();
        if (presets == nullptr)
        {
            return;
        }

        size_t length = _renameLength;
        while ((length > 0U) && (_renameName[length - 1U] == ' '))
        {
            --length;
        }
        const std::string_view name(_renameName.data(), length);
        if (!Presets::IsValidName(name))
        {
            _message = "Invalid name";
            return;
        }
        if (!presets->Rename(_selectedPresetIndex, name))
        {
            _message = "Name in use";
            return;
        }
        _renaming = false;
        _message = {};
        if (_applicationCommandsResolver)
        {
            _applicationCommandsResolver().StorePresets(GetActiveApplicationId());
        }
    }

    void SettingsMenuStates::RequestDelete()
    {
        Presets* presets = GetEditablePresets();
        if (presets == nullptr)
        {
            return;
        }
        if (presets->IsFixedIndex(_selectedPresetIndex) ||
            (presets->GetCount() <= 1U) ||
            (_selectedPresetIndex == presets->GetLastSelectedIndex()))
        {
            _message = "Cannot delete";
            return;
        }
        _confirmDelete = true;
        _message = "Hold Left: Delete";
    }

    void SettingsMenuStates::ConfirmDelete()
    {
        Presets* presets = GetEditablePresets();
        if (presets == nullptr)
        {
            return;
        }
        if (presets->Delete(_selectedPresetIndex))
        {
            if (!presets->IsValidIndex(_selectedPresetIndex))
            {
                _selectedPresetIndex = static_cast<uint8_t>(
                    presets->GetCount() - 1U);
            }
            if (_applicationCommandsResolver)
            {
                _applicationCommandsResolver().StorePresets(
                    GetActiveApplicationId());
            }
            _message = {};
        }
        else
        {
            _message = "Cannot delete";
        }
        _confirmDelete = false;
    }

    void SettingsMenuStates::OnJoystickUp()
    {
        switch (_states.GetCurrentState())
        {
        case EState::S060_SelectPreset:
            if (_renaming)
            {
                StepRenameCharacter(1);
                return;
            }
            ClearConfirmation();
            if (Presets* presets = GetEditablePresets(); presets != nullptr)
            {
                const uint8_t count = presets->GetCount();
                if (count > 0U)
                {
                    _selectedPresetIndex = static_cast<uint8_t>(
                        (static_cast<uint16_t>(_selectedPresetIndex) + count - 1U) %
                        count);
                }
            }
            break;

        case EState::S061_SelectSetting:
        {
            const uint8_t count = GetSettingCount();
            if (count > 0U)
            {
                _selectedSettingIndex = static_cast<uint8_t>(
                    (static_cast<uint16_t>(_selectedSettingIndex) + count - 1U) %
                    count);
            }
            break;
        }

        case EState::S062_EditSetting:
            _upHeld = true;
            _downHeld = false;
            _verticalLongFired = false;
            _verticalDirection = 1;
            _verticalPressTime = _timeUtilities.GetCurrentTimeInUs();
            _nextRepeat = _verticalPressTime + LONG_PRESS_TIME;
            StepEditValue(1, 1);
            break;

        default:
            break;
        }
    }

    void SettingsMenuStates::OnJoystickDown()
    {
        switch (_states.GetCurrentState())
        {
        case EState::S060_SelectPreset:
            if (_renaming)
            {
                StepRenameCharacter(-1);
                return;
            }
            ClearConfirmation();
            if (Presets* presets = GetEditablePresets(); presets != nullptr)
            {
                const uint8_t count = presets->GetCount();
                if (count > 0U)
                {
                    _selectedPresetIndex = static_cast<uint8_t>(
                        (static_cast<uint16_t>(_selectedPresetIndex) + 1U) %
                        count);
                }
            }
            break;

        case EState::S061_SelectSetting:
        {
            const uint8_t count = GetSettingCount();
            if (count > 0U)
            {
                _selectedSettingIndex = static_cast<uint8_t>(
                    (static_cast<uint16_t>(_selectedSettingIndex) + 1U) %
                    count);
            }
            break;
        }

        case EState::S062_EditSetting:
            _downHeld = true;
            _upHeld = false;
            _verticalLongFired = false;
            _verticalDirection = -1;
            _verticalPressTime = _timeUtilities.GetCurrentTimeInUs();
            _nextRepeat = _verticalPressTime + LONG_PRESS_TIME;
            StepEditValue(-1, 1);
            break;

        default:
            break;
        }
    }

    void SettingsMenuStates::OnRenameLeftOrRight(int32_t direction)
    {
        const uint8_t maximum = static_cast<uint8_t>(_renameName.size());
        _renameCursor = static_cast<uint8_t>(
            (static_cast<uint16_t>(_renameCursor) + maximum +
                static_cast<uint16_t>(direction)) % maximum);
    }

    void SettingsMenuStates::StepRenameCharacter(int32_t direction)
    {
        const size_t count = CHARACTERS.size();
        char& character = _renameName[_renameCursor];
        size_t index = CHARACTERS.find(character);
        if (index == std::string_view::npos)
        {
            index = 0;
        }
        if (direction > 0)
        {
            index = (index + 1U) % count;
        }
        else
        {
            index = (index + count - 1U) % count;
        }
        character = CHARACTERS[index];
        if (_renameCursor >= _renameLength)
        {
            _renameLength = static_cast<uint8_t>(_renameCursor + 1U);
        }
    }

    void SettingsMenuStates::OnJoystickLeft()
    {
        switch (_states.GetCurrentState())
        {
        case EState::S060_SelectPreset:
            if (_renaming)
            {
                OnRenameLeftOrRight(-1);
                return;
            }
            _leftHeld = true;
            _leftLongFired = false;
            _leftPressTime = _timeUtilities.GetCurrentTimeInUs();
            break;

        case EState::S061_SelectSetting:
            _states.SetState(EState::S060_SelectPreset);
            break;

        case EState::S062_EditSetting:
            if ((_editValue.GetType() == ESettingType::String) ||
                (_editValue.GetType() == ESettingType::Int) ||
                (_editValue.GetType() == ESettingType::Float))
            {
                if (_editCursor > 0U)
                {
                    --_editCursor;
                }
            }
            break;

        default:
            break;
        }
    }

    void SettingsMenuStates::OnJoystickRight()
    {
        switch (_states.GetCurrentState())
        {
        case EState::S060_SelectPreset:
            if (_renaming)
            {
                OnRenameLeftOrRight(1);
                return;
            }
            ClearConfirmation();
            _rightHeld = true;
            _rightLongFired = false;
            _rightPressTime = _timeUtilities.GetCurrentTimeInUs();
            break;

        case EState::S061_SelectSetting:
            StartEditSelectedSetting();
            break;

        case EState::S062_EditSetting:
            if ((_editValue.GetType() == ESettingType::String) ||
                (_editValue.GetType() == ESettingType::Int) ||
                (_editValue.GetType() == ESettingType::Float))
            {
                const uint8_t maximum = (_editValue.GetType() == ESettingType::String)
                    ? static_cast<uint8_t>(std::max<size_t>(
                        1U, _editValue.GetString().size() + 1U))
                    : 9U;
                if (_editCursor + 1U < maximum)
                {
                    ++_editCursor;
                }
            }
            break;

        default:
            break;
        }
    }

    void SettingsMenuStates::OnJoystickButtonPressed()
    {
        switch (_states.GetCurrentState())
        {
        case EState::S060_SelectPreset:
            if (_renaming)
            {
                ConfirmRename();
                return;
            }
            OpenSelectedPreset();
            break;

        case EState::S061_SelectSetting:
            StartEditSelectedSetting();
            break;

        case EState::S062_EditSetting:
            if (SettingValue* setting = GetSelectedSetting(); setting != nullptr)
            {
                *setting = _editValue;
            }
            _upHeld = false;
            _downHeld = false;
            if (_applicationCommandsResolver)
            {
                // Store the accepted value immediately.
                _applicationCommandsResolver().StorePresets(
                    GetActiveApplicationId());
            }
            _states.SetState(EState::S061_SelectSetting);
            break;

        default:
            break;
        }
    }

    void SettingsMenuStates::OnSystemButtonPressed()
    {
        switch (_states.GetCurrentState())
        {
        case EState::S060_SelectPreset:
            if (_renaming)
            {
                _renaming = false;
                _message = {};
                return;
            }
            StartRename();
            break;

        case EState::S061_SelectSetting:
            _states.SetState(EState::S060_SelectPreset);
            break;

        case EState::S062_EditSetting:
            _upHeld = false;
            _downHeld = false;
            _states.SetState(EState::S061_SelectSetting);
            break;

        default:
            break;
        }
    }

    void SettingsMenuStates::OnJoystickCentered()
    {
        switch (_states.GetCurrentState())
        {
        case EState::S060_SelectPreset:
            if (_renaming)
            {
                return;
            }
            if (_rightHeld)
            {
                _rightHeld = false;
                if (!_rightLongFired)
                {
                    OpenSelectedPreset();
                }
            }
            if (_leftHeld)
            {
                _leftHeld = false;
                if (!_leftLongFired)
                {
                    // A short press leaves the preset list.
                    ClearConfirmation();
                    _states.SetState(EState::S040_ApplicationMode);
                }
                // Release after a hold keeps the delete confirmation active.
                // Only a new Left hold or another action ends it.
            }
            break;

        case EState::S061_SelectSetting:
            ResetHolds();
            break;

        case EState::S062_EditSetting:
            _upHeld = false;
            _downHeld = false;
            _verticalDirection = 0;
            break;

        default:
            break;
        }
    }

    uint32_t SettingsMenuStates::GetPossibleValueCount(
        const SettingValue& value) const
    {
        const auto* definition = value.GetDefinition();
        if (definition == nullptr)
        {
            return 0;
        }

        switch (value.GetType())
        {
        case ESettingType::Int:
            if (definition->stepInt <= 0)
            {
                return 1;
            }
            return static_cast<uint32_t>(
                ((definition->maxInt - definition->minInt) / definition->stepInt) + 1);

        case ESettingType::Float:
            if (definition->stepFloat <= 0.0F)
            {
                return 1;
            }
            return static_cast<uint32_t>(
                std::floor((definition->maxFloat - definition->minFloat) /
                    definition->stepFloat) + 1.0F);

        case ESettingType::String:
            return static_cast<uint32_t>(CHARACTERS.size());

        case ESettingType::Bool:
            return 2;

        case ESettingType::Enum:
            return static_cast<uint32_t>(definition->enumOptions.size());

        default:
            return 0;
        }
    }

    void SettingsMenuStates::StepEditValue(int32_t direction, int32_t steps)
    {
        const auto* definition = _editValue.GetDefinition();
        if (definition == nullptr)
        {
            return;
        }
        const int32_t stepCount = steps * direction;

        switch (_editValue.GetType())
        {
        case ESettingType::Int:
            _editValue.SetInt(_editValue.GetInt() + (stepCount * definition->stepInt));
            break;

        case ESettingType::Float:
            _editValue.SetFloat(_editValue.GetFloat() +
                (static_cast<float>(stepCount) * definition->stepFloat));
            break;

        case ESettingType::Bool:
            if (stepCount != 0)
            {
                _editValue.ToggleBool();
            }
            break;

        case ESettingType::Enum:
        {
            const size_t count = definition->enumOptions.size();
            if (count == 0U)
            {
                return;
            }
            const int32_t countSigned = static_cast<int32_t>(count);
            int32_t index = static_cast<int32_t>(_editValue.GetEnumIndex());
            index = ((index + stepCount) % countSigned + countSigned) % countSigned;
            _editValue.SetEnumIndex(static_cast<uint8_t>(index));
            break;
        }

        case ESettingType::String:
        {
            const uint8_t maximum = std::max<uint8_t>(
                1U, static_cast<uint8_t>(definition->maxLength));
            if (_editCursor >= maximum)
            {
                _editCursor = 0;
            }
            std::string text(_editValue.GetString());
            while (text.size() < maximum)
            {
                text.push_back(' ');
            }
            const size_t count = CHARACTERS.size();
            size_t index = CHARACTERS.find(text[_editCursor]);
            if (index == std::string_view::npos)
            {
                index = 0;
            }
            const int32_t countSigned = static_cast<int32_t>(count);
            index = static_cast<size_t>(
                ((static_cast<int32_t>(index) + stepCount) % countSigned +
                    countSigned) % countSigned);
            text[_editCursor] = CHARACTERS[index];
            _editValue.SetString(text);
            break;
        }

        default:
            break;
        }
    }

    bool SettingsMenuStates::OnTimePassed()
    {
        const EState state = _states.GetCurrentState();

        if ((state != EState::S060_SelectPreset) &&
            (state != EState::S062_EditSetting))
        {
            return false;
        }

        if (state == EState::S062_EditSetting)
        {
            if (!_upHeld && !_downHeld)
            {
                return false;
            }
            const std::chrono::microseconds now =
                _timeUtilities.GetCurrentTimeInUs();
            const uint32_t possible = GetPossibleValueCount(_editValue);
            bool changed = false;
            while (now >= _nextRepeat)
            {
                const std::chrono::microseconds elapsed =
                    now - _verticalPressTime;
                int32_t steps = 1;
                if (possible >= 10U)
                {
                    if (elapsed >= std::chrono::microseconds(2'500'000))
                    {
                        steps = 10;
                    }
                    else if (elapsed >= std::chrono::microseconds(1'500'000))
                    {
                        steps = 2;
                    }
                }
                StepEditValue(_verticalDirection, steps);
                _nextRepeat += REPEAT_INTERVAL;
                changed = true;
            }
            return changed;
        }

        bool changed = false;
        const std::chrono::microseconds now = _timeUtilities.GetCurrentTimeInUs();

        if (_rightHeld && !_rightLongFired &&
            ((now - _rightPressTime) >= LONG_PRESS_TIME) && !_renaming)
        {
            _rightLongFired = true;
            AddPreset();
            changed = true;
        }

        if (_leftHeld && !_leftLongFired &&
            ((now - _leftPressTime) >= LONG_PRESS_TIME) && !_renaming)
        {
            _leftLongFired = true;
            if (_confirmDelete)
            {
                ConfirmDelete();
            }
            else
            {
                RequestDelete();
            }
            changed = true;
        }

        return changed;
    }
} // namespace M27::States

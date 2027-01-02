// @file SettingsMenuStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../M20_Applications/Applications/ApplicationIds.hpp"
#include "../../M20_Applications/Games/Highscores.hpp"
#include "../../M20_Applications/Settings/Presets.hpp"
#include "../../M20_Applications/Settings/SettingsModel.hpp"
#include <array>
#include <chrono>
#include <cstdint>
#include <string>
#include <string_view>

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M27::States
{
    class States;

    /// @brief States S060 (select preset), S061 (select setting) and
    /// S062 (edit setting).
    class SettingsMenuStates
    {
    public:
        static constexpr uint16_t LONG_PRESS_MS = 500;
        static constexpr uint16_t REPEAT_INTERVAL_MS = 200;

        SettingsMenuStates(
            States& states,
            M20::ApplicationCommandsResolver applicationCommandsResolver,
            M90::Time::ITimeUtilities& timeUtilities);

        SettingsMenuStates(const SettingsMenuStates&) = delete;

        SettingsMenuStates& operator=(const SettingsMenuStates&) = delete;

        SettingsMenuStates(SettingsMenuStates&&) = delete;

        SettingsMenuStates& operator=(SettingsMenuStates&&) = delete;

        ~SettingsMenuStates() = default;

        /// @brief Prepares the preset list for an application.
        void Enter(M20::Applications::EApplicationId applicationId);

        void OnJoystickUp();

        void OnJoystickDown();

        void OnJoystickLeft();

        void OnJoystickRight();

        void OnJoystickButtonPressed();

        void OnSystemButtonPressed();

        /// @brief The joystick returned to the center position.
        void OnJoystickCentered();

        /// @brief Applies held-key repeats. Returns true when the screen must
        /// be rendered again.
        bool OnTimePassed();

        [[nodiscard]] M20::Applications::EApplicationId GetApplicationId() const;

        [[nodiscard]] const M20::Settings::Presets* GetPresets() const;

        [[nodiscard]] M20::Games::EHighscoresStatus GetStatus() const;

        [[nodiscard]] uint8_t GetSelectedPresetIndex() const;

        [[nodiscard]] uint8_t GetSelectedSettingIndex() const;

        [[nodiscard]] bool IsRenaming() const;

        [[nodiscard]] std::string_view GetRenameName() const;

        [[nodiscard]] uint8_t GetRenameCursor() const;

        [[nodiscard]] bool IsConfirmDelete() const;

        [[nodiscard]] std::string_view GetMessage() const;

        [[nodiscard]] const M20::Settings::SettingValue* GetEditValue() const;

        [[nodiscard]] uint8_t GetEditCursor() const;

        [[nodiscard]] std::string FormatEditValue() const;

        [[nodiscard]] std::string FormatEditLimit() const;

        /// @brief Formats a setting value for display.
        [[nodiscard]] static std::string FormatValue(
            const M20::Settings::SettingValue& value);

        /// @brief Formats the limits or enum position for display.
        [[nodiscard]] static std::string FormatLimit(
            const M20::Settings::SettingValue& value);

    private:
        static constexpr std::string_view CHARACTERS =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 -";

        [[nodiscard]] M20::Applications::EApplicationId GetActiveApplicationId() const;

        [[nodiscard]] const M20::Settings::Presets* GetActivePresets() const;

        [[nodiscard]] M20::Settings::Presets* GetEditablePresets();

        [[nodiscard]] M20::Settings::Preset* GetSelectedPreset();

        [[nodiscard]] const M20::Settings::Preset* GetSelectedPreset() const;

        [[nodiscard]] M20::Settings::SettingValue* GetSelectedSetting();

        [[nodiscard]] const M20::Settings::SettingValue* GetSelectedSetting() const;

        [[nodiscard]] uint8_t GetSettingCount() const;

        void OpenSelectedPreset();

        void AddPreset();

        void StartRename();

        void ConfirmRename();

        void RequestDelete();

        void ConfirmDelete();

        void StepEditValue(int32_t direction, int32_t steps);

        [[nodiscard]] uint32_t GetPossibleValueCount(
            const M20::Settings::SettingValue& value) const;

        void StartEditSelectedSetting();

        void ResetHolds();

        void ClearConfirmation();

        void StepRenameCharacter(int32_t direction);

        void OnRenameLeftOrRight(int32_t direction);

        States& _states;

        M20::ApplicationCommandsResolver _applicationCommandsResolver;

        M90::Time::ITimeUtilities& _timeUtilities;

        M20::Applications::EApplicationId _applicationId;

        uint8_t _selectedPresetIndex;

        uint8_t _selectedSettingIndex;

        bool _renaming;

        std::array<char, M20::Settings::Presets::MAX_NAME_LENGTH> _renameName;

        uint8_t _renameLength;

        uint8_t _renameCursor;

        bool _confirmDelete;

        std::string_view _message;

        M20::Settings::SettingValue _editValue;

        uint8_t _editCursor;

        bool _rightHeld;

        bool _rightLongFired;

        std::chrono::microseconds _rightPressTime;

        bool _leftHeld;

        bool _leftLongFired;

        std::chrono::microseconds _leftPressTime;

        bool _upHeld;

        bool _downHeld;

        bool _verticalLongFired;

        std::chrono::microseconds _verticalPressTime;

        std::chrono::microseconds _nextRepeat;

        int32_t _verticalDirection;
    };
} // namespace M27::States

// @file SystemSettingsStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/ApplicationCommandsResolver.hpp"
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

    /// @brief States S070 (select system setting) and S071 (edit system
    /// setting). These settings belong to the device, not to an application.
    class SystemSettingsStates
    {
    public:
        static constexpr uint8_t NUMBER_OF_SETTINGS = 6;
        static constexpr uint16_t LONG_PRESS_MS = 500;
        static constexpr uint16_t REPEAT_INTERVAL_MS = 200;
        static constexpr uint16_t BUZZER_PREVIEW_MS = 100;
        static constexpr uint32_t BUZZER_PREVIEW_FREQUENCY_HZ = 1000;

        enum class ESetting : uint8_t
        {
            SevenSegmentBrightness = 0,
            LedStripsBrightness = 1,
            BuzzerVolume = 2,
            SoundEnabled = 3,
            LcdBacklight = 4,
            ResetSystemSettings = 5
        };

        SystemSettingsStates(
            States& states,
            M20::ApplicationCommandsResolver applicationCommandsResolver,
            M90::Time::ITimeUtilities& timeUtilities);

        SystemSettingsStates(const SystemSettingsStates&) = delete;

        SystemSettingsStates& operator=(
            const SystemSettingsStates&) = delete;

        SystemSettingsStates(SystemSettingsStates&&) = delete;

        SystemSettingsStates& operator=(SystemSettingsStates&&) = delete;

        ~SystemSettingsStates() = default;

        /// @brief Prepares the list of system settings.
        void Enter();

        void OnJoystickUp();

        void OnJoystickDown();

        void OnJoystickLeft();

        void OnJoystickRight();

        void OnJoystickButtonPressed();

        void OnSystemButtonPressed();

        /// @brief The joystick returned to the center position.
        void OnJoystickCentered();

        /// @brief Applies held-key repeats and stops the buzzer preview.
        /// Returns true when the screen must be rendered again.
        bool OnTimePassed();

        [[nodiscard]] uint8_t GetSelectedSettingIndex() const;

        [[nodiscard]] static std::string_view GetSettingName(uint8_t index);

        [[nodiscard]] static bool IsActionSetting(uint8_t index);

        [[nodiscard]] bool IsConfirmResetSystemSettings() const;

        [[nodiscard]] uint8_t GetSettingValue(uint8_t index) const;

        [[nodiscard]] static std::string FormatValue(
            uint8_t settingIndex, uint8_t value);

        [[nodiscard]] uint8_t GetEditSettingIndex() const;

        [[nodiscard]] uint8_t GetEditValue() const;

        [[nodiscard]] std::string FormatEditValue() const;

        [[nodiscard]] std::string FormatEditLimit() const;

        [[nodiscard]] bool IsEditing() const;

    private:
        [[nodiscard]] uint8_t GetEditSetting() const;

        [[nodiscard]] uint8_t GetSelectedValue() const;

        [[nodiscard]] static uint8_t GetMinimum(uint8_t settingIndex);

        [[nodiscard]] static uint8_t GetMaximum(uint8_t settingIndex);

        [[nodiscard]] static uint8_t GetStep(uint8_t settingIndex);

        [[nodiscard]] static uint32_t GetPossibleValueCount(
            uint8_t settingIndex);

        void ApplyValue(uint8_t settingIndex, uint8_t value);

        void StartEdit();

        void AcceptEdit();

        void CancelEdit();

        void MoveSelection(int32_t direction);

        bool StepEditValue(int32_t direction, int32_t steps);

        void StartPreview();

        void StopPreview();

        void ResetHolds();

        void BeginVerticalHold(int32_t direction);

        States& _states;

        M20::ApplicationCommandsResolver _applicationCommandsResolver;

        M90::Time::ITimeUtilities& _timeUtilities;

        uint8_t _selectedSettingIndex;

        uint8_t _editSettingIndex;

        uint8_t _editValue;

        uint8_t _originalValue;

        bool _upHeld;

        bool _downHeld;

        bool _verticalHoldStarted;

        int32_t _verticalDirection;

        std::chrono::microseconds _verticalPressTime;

        std::chrono::microseconds _nextRepeat;

        bool _previewPlaying;

        std::chrono::microseconds _previewStopTime;

        bool _confirmResetSystemSettings;
    };
} // namespace M27::States

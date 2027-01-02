// @file SystemSettingsStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SystemSettingsStates.hpp"
#include "States.hpp"
#include "../../M20_Applications/IApplicationCommands.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M90_Utilities/Time/ITimeUtilities.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <string>

namespace M27::States
{
    SystemSettingsStates::SystemSettingsStates(
        States& states,
        M20::ApplicationCommandsResolver applicationCommandsResolver,
        M90::Time::ITimeUtilities& timeUtilities)
    :
        _states(states),
        _applicationCommandsResolver(applicationCommandsResolver),
        _timeUtilities(timeUtilities),
        _selectedSettingIndex(0),
        _editSettingIndex(0),
        _editValue(0),
        _originalValue(0),
        _upHeld(false),
        _downHeld(false),
        _verticalHoldStarted(false),
        _verticalDirection(0),
        _verticalPressTime(0),
        _nextRepeat(0),
        _previewPlaying(false),
        _previewStopTime(0),
        _confirmResetSystemSettings(false)
    {
        // No functionality required.
    }

    void SystemSettingsStates::Enter()
    {
        _selectedSettingIndex = 0;
        _editSettingIndex = 0;
        _editValue = 0;
        _originalValue = 0;
        _previewPlaying = false;
        _confirmResetSystemSettings = false;
        ResetHolds();
    }

    uint8_t SystemSettingsStates::GetSelectedSettingIndex() const
    {
        return _selectedSettingIndex;
    }

    /* static */ std::string_view SystemSettingsStates::GetSettingName(
        uint8_t index)
    {
        switch (static_cast<ESetting>(index))
        {
        case ESetting::SevenSegmentBrightness:
            return "7Seg Bright";

        case ESetting::LedStripsBrightness:
            return "Led Bright";

        case ESetting::BuzzerVolume:
            return "Buzzer Volume";

        case ESetting::SoundEnabled:
            return "Sound Enabled";

        case ESetting::LcdBacklight:
            return "Lcd Backlight";

        case ESetting::ResetSystemSettings:
            return "Reset Defaults";

        default:
            return "?";
        }
    }

    /* static */ bool SystemSettingsStates::IsActionSetting(uint8_t index)
    {
        return static_cast<ESetting>(index) ==
            ESetting::ResetSystemSettings;
    }

    bool SystemSettingsStates::IsConfirmResetSystemSettings() const
    {
        return _confirmResetSystemSettings;
    }

    uint8_t SystemSettingsStates::GetSettingValue(
        uint8_t index) const
    {
        if (!_applicationCommandsResolver)
        {
            return GetMinimum(index);
        }

        switch (static_cast<ESetting>(index))
        {
        case ESetting::SevenSegmentBrightness:
            return _applicationCommandsResolver().Get7SegmentsBrightness();

        case ESetting::LedStripsBrightness:
            return _applicationCommandsResolver().GetLedStripsBrightness();

        case ESetting::BuzzerVolume:
            return _applicationCommandsResolver().GetBuzzerVolume();

        case ESetting::SoundEnabled:
            return _applicationCommandsResolver().GetSoundEnabled() ? 1U : 0U;

        case ESetting::LcdBacklight:
            return _applicationCommandsResolver().GetLcdBacklightEnabled()
                ? 1U : 0U;

        case ESetting::ResetSystemSettings:
            return 0;

        default:
            return GetMinimum(index);
        }
    }

    uint8_t SystemSettingsStates::GetSelectedValue() const
    {
        return GetSettingValue(_selectedSettingIndex);
    }

    uint8_t SystemSettingsStates::GetEditSetting() const
    {
        return _editSettingIndex;
    }

    uint8_t SystemSettingsStates::GetEditSettingIndex() const
    {
        return _editSettingIndex;
    }

    uint8_t SystemSettingsStates::GetEditValue() const
    {
        return _editValue;
    }

    bool SystemSettingsStates::IsEditing() const
    {
        return _states.GetCurrentState() ==
            States::EState::S071_EditGeneralSetting;
    }

    /* static */ uint8_t SystemSettingsStates::GetMinimum(
        uint8_t /*settingIndex*/)
    {
        return 0;
    }

    /* static */ uint8_t SystemSettingsStates::GetMaximum(
        uint8_t settingIndex)
    {
        switch (static_cast<ESetting>(settingIndex))
        {
        case ESetting::SevenSegmentBrightness:
            return 7;

        case ESetting::LedStripsBrightness:
            return 100;

        case ESetting::BuzzerVolume:
            return M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE;

        case ESetting::SoundEnabled:
            return 1;

        case ESetting::LcdBacklight:
            return 1;

        case ESetting::ResetSystemSettings:
            return 0;

        default:
            return 0;
        }
    }

    /* static */ uint8_t SystemSettingsStates::GetStep(
        uint8_t settingIndex)
    {
        switch (static_cast<ESetting>(settingIndex))
        {
        case ESetting::SevenSegmentBrightness:
            return 1;

        case ESetting::LedStripsBrightness:
            return 5;

        case ESetting::BuzzerVolume:
            return 5;

        case ESetting::SoundEnabled:
            return 1;

        case ESetting::LcdBacklight:
            return 1;

        case ESetting::ResetSystemSettings:
            return 0;

        default:
            return 1;
        }
    }

    /* static */ uint32_t SystemSettingsStates::GetPossibleValueCount(
        uint8_t settingIndex)
    {
        const uint8_t step = GetStep(settingIndex);
        if (step == 0U)
        {
            return 1U;
        }
        return ((static_cast<uint32_t>(GetMaximum(settingIndex)) -
            static_cast<uint32_t>(GetMinimum(settingIndex))) / step) + 1U;
    }

    /* static */ std::string SystemSettingsStates::FormatValue(
        uint8_t settingIndex, uint8_t value)
    {
        switch (static_cast<ESetting>(settingIndex))
        {
        case ESetting::SevenSegmentBrightness:
            return std::to_string(value);

        case ESetting::LedStripsBrightness:
            return std::to_string(value) + "%";

        case ESetting::BuzzerVolume:
            return (value == 0U)
                ? std::string("Off")
                : std::to_string(value) + "%";

        case ESetting::SoundEnabled:
        case ESetting::LcdBacklight:
            return (value == 0U) ? std::string("Off") : std::string("On");

        case ESetting::ResetSystemSettings:
            return "";

        default:
            return std::to_string(value);
        }
    }

    std::string SystemSettingsStates::FormatEditValue() const
    {
        return FormatValue(_editSettingIndex, _editValue);
    }

    std::string SystemSettingsStates::FormatEditLimit() const
    {
        switch (static_cast<ESetting>(_editSettingIndex))
        {
        case ESetting::SevenSegmentBrightness:
            return "(0..7)";

        case ESetting::LedStripsBrightness:
            return "(0..100%)";

        case ESetting::BuzzerVolume:
            return "(0..50%)";

        case ESetting::SoundEnabled:
        case ESetting::LcdBacklight:
            return "(Off/On)";

        case ESetting::ResetSystemSettings:
            return "";

        default:
            return "";
        }
    }

    void SystemSettingsStates::ApplyValue(
        uint8_t settingIndex, uint8_t value)
    {
        if (!_applicationCommandsResolver)
        {
            return;
        }

        switch (static_cast<ESetting>(settingIndex))
        {
        case ESetting::SevenSegmentBrightness:
            _applicationCommandsResolver().Set7SegmentsBrightness(value);
            break;

        case ESetting::LedStripsBrightness:
            _applicationCommandsResolver().SetLedStripsBrightness(value);
            break;

        case ESetting::BuzzerVolume:
            _applicationCommandsResolver().SetBuzzerVolume(value);
            break;

        case ESetting::SoundEnabled:
            _applicationCommandsResolver().SetSoundEnabled(value != 0U);
            break;

        case ESetting::LcdBacklight:
            _applicationCommandsResolver().SetLcdBacklightEnabled(
                value != 0U);
            break;

        case ESetting::ResetSystemSettings:
            break;

        default:
            break;
        }
    }

    void SystemSettingsStates::StartEdit()
    {
        ResetHolds();
        if (_selectedSettingIndex ==
            static_cast<uint8_t>(ESetting::ResetSystemSettings))
        {
            if (_confirmResetSystemSettings)
            {
                _confirmResetSystemSettings = false;
                if (_applicationCommandsResolver)
                {
                    _applicationCommandsResolver().ResetSystemSettings();
                }
            }
            else
            {
                _confirmResetSystemSettings = true;
            }
            return;
        }

        _confirmResetSystemSettings = false;
        _editSettingIndex = _selectedSettingIndex;
        _originalValue = GetSelectedValue();
        _editValue = _originalValue;
        _states.SetState(States::EState::S071_EditGeneralSetting);
    }

    void SystemSettingsStates::AcceptEdit()
    {
        StopPreview();
        ApplyValue(_editSettingIndex, _editValue);
        ResetHolds();
        _states.SetState(States::EState::S070_SystemSettings);
    }

    void SystemSettingsStates::CancelEdit()
    {
        StopPreview();
        ApplyValue(_editSettingIndex, _originalValue);
        ResetHolds();
        _states.SetState(States::EState::S070_SystemSettings);
    }

    void SystemSettingsStates::MoveSelection(int32_t direction)
    {
        _confirmResetSystemSettings = false;
        const int32_t count = static_cast<int32_t>(NUMBER_OF_SETTINGS);
        int32_t index = static_cast<int32_t>(_selectedSettingIndex);
        index = ((index + direction) % count + count) % count;
        _selectedSettingIndex = static_cast<uint8_t>(index);
    }

    bool SystemSettingsStates::StepEditValue(
        int32_t direction, int32_t steps)
    {
        const uint8_t step = GetStep(_editSettingIndex);
        const int32_t change =
            direction * steps * static_cast<int32_t>(step);
        int32_t newValue = static_cast<int32_t>(_editValue) + change;
        newValue = std::clamp(
            newValue,
            static_cast<int32_t>(GetMinimum(_editSettingIndex)),
            static_cast<int32_t>(GetMaximum(_editSettingIndex)));
        if (newValue == static_cast<int32_t>(_editValue))
        {
            return false;
        }

        _editValue = static_cast<uint8_t>(newValue);
        ApplyValue(_editSettingIndex, _editValue);
        if (static_cast<ESetting>(_editSettingIndex) ==
            ESetting::BuzzerVolume)
        {
            StartPreview();
        }
        return true;
    }

    void SystemSettingsStates::StartPreview()
    {
        if (!_applicationCommandsResolver)
        {
            return;
        }
        _applicationCommandsResolver().PlayBuzzerPreview(_editValue);
        _previewPlaying = true;
        _previewStopTime = _timeUtilities.GetCurrentTimeInUs() +
            std::chrono::milliseconds(BUZZER_PREVIEW_MS);
    }

    void SystemSettingsStates::StopPreview()
    {
        if (!_previewPlaying)
        {
            return;
        }
        _previewPlaying = false;
        if (_applicationCommandsResolver)
        {
            _applicationCommandsResolver().StopBuzzerPreview();
        }
    }

    void SystemSettingsStates::ResetHolds()
    {
        _upHeld = false;
        _downHeld = false;
        _verticalHoldStarted = false;
        _verticalDirection = 0;
    }

    void SystemSettingsStates::BeginVerticalHold(int32_t direction)
    {
        ResetHolds();
        if (direction > 0)
        {
            _upHeld = true;
        }
        else
        {
            _downHeld = true;
        }
        _verticalHoldStarted = true;
        _verticalDirection = direction;
        _verticalPressTime = _timeUtilities.GetCurrentTimeInUs();
        _nextRepeat = _verticalPressTime +
            std::chrono::milliseconds(LONG_PRESS_MS);
    }

    void SystemSettingsStates::OnJoystickUp()
    {
        switch (_states.GetCurrentState())
        {
        case States::EState::S070_SystemSettings:
            BeginVerticalHold(1);
            MoveSelection(-1);
            break;

        case States::EState::S071_EditGeneralSetting:
            BeginVerticalHold(1);
            StepEditValue(1, 1);
            break;

        default:
            break;
        }
    }

    void SystemSettingsStates::OnJoystickDown()
    {
        switch (_states.GetCurrentState())
        {
        case States::EState::S070_SystemSettings:
            BeginVerticalHold(-1);
            MoveSelection(1);
            break;

        case States::EState::S071_EditGeneralSetting:
            BeginVerticalHold(-1);
            StepEditValue(-1, 1);
            break;

        default:
            break;
        }
    }

    void SystemSettingsStates::OnJoystickLeft()
    {
        switch (_states.GetCurrentState())
        {
        case States::EState::S070_SystemSettings:
            ResetHolds();
            if (_confirmResetSystemSettings)
            {
                _confirmResetSystemSettings = false;
                break;
            }
            if (_applicationCommandsResolver)
            {
                _applicationCommandsResolver().SyncNvsSettings();
            }
            _states.SetState(States::EState::S010_SelectApplicationType);
            break;

        case States::EState::S071_EditGeneralSetting:
            // The value changes by steps, so there is no digit cursor.
            break;

        default:
            break;
        }
    }

    void SystemSettingsStates::OnJoystickRight()
    {
        switch (_states.GetCurrentState())
        {
        case States::EState::S070_SystemSettings:
            StartEdit();
            break;

        case States::EState::S071_EditGeneralSetting:
            // The value changes by steps, so there is no digit cursor.
            break;

        default:
            break;
        }
    }

    void SystemSettingsStates::OnJoystickButtonPressed()
    {
        switch (_states.GetCurrentState())
        {
        case States::EState::S070_SystemSettings:
            StartEdit();
            break;

        case States::EState::S071_EditGeneralSetting:
            AcceptEdit();
            break;

        default:
            break;
        }
    }

    void SystemSettingsStates::OnSystemButtonPressed()
    {
        switch (_states.GetCurrentState())
        {
        case States::EState::S070_SystemSettings:
            ResetHolds();
            if (_confirmResetSystemSettings)
            {
                _confirmResetSystemSettings = false;
                break;
            }
            if (_applicationCommandsResolver)
            {
                _applicationCommandsResolver().SyncNvsSettings();
            }
            _states.SetState(States::EState::S010_SelectApplicationType);
            break;

        case States::EState::S071_EditGeneralSetting:
            CancelEdit();
            break;

        default:
            break;
        }
    }

    void SystemSettingsStates::OnJoystickCentered()
    {
        const States::EState state = _states.GetCurrentState();
        if ((state == States::EState::S070_SystemSettings) ||
            (state == States::EState::S071_EditGeneralSetting))
        {
            ResetHolds();
        }
    }

    bool SystemSettingsStates::OnTimePassed()
    {
        const States::EState state = _states.GetCurrentState();
        if ((state != States::EState::S070_SystemSettings) &&
            (state != States::EState::S071_EditGeneralSetting))
        {
            return false;
        }

        const std::chrono::microseconds now =
            _timeUtilities.GetCurrentTimeInUs();

        if (_previewPlaying && (now >= _previewStopTime))
        {
            StopPreview();
        }

        if (!_verticalHoldStarted || (!_upHeld && !_downHeld))
        {
            return false;
        }

        bool changed = false;
        while (now >= _nextRepeat)
        {
            if (state == States::EState::S070_SystemSettings)
            {
                MoveSelection(-_verticalDirection);
                changed = true;
            }
            else
            {
                int32_t steps = 1;
                const uint32_t possible =
                    GetPossibleValueCount(_editSettingIndex);
                if (possible >= 10U)
                {
                    const std::chrono::microseconds elapsed =
                        now - _verticalPressTime;
                    if (elapsed >= std::chrono::microseconds(2'500'000))
                    {
                        steps = 10;
                    }
                    else if (elapsed >= std::chrono::microseconds(1'500'000))
                    {
                        steps = 2;
                    }
                }
                if (StepEditValue(_verticalDirection, steps))
                {
                    changed = true;
                }
            }
            _nextRepeat += std::chrono::milliseconds(REPEAT_INTERVAL_MS);
        }
        return changed;
    }
} // namespace M27::States

// @file States.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "States.hpp"
#include "../MenuApplication.hpp"
#include "../../M20_Applications/Games/Highscores.hpp"
#include "../../M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../M20_Applications/IApplicationCommands.hpp"
#include "../../M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../M20_Applications/Nvs/NvsSettings.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M80_Services/RandomService/IRandomService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "../../M90_Utilities/Math/MathUtilities.hpp"
#include "../../M90_Utilities/Time/TimeUtilities.hpp"
#include <algorithm>
#include <optional>

namespace M27::States
{
    States::States(
        M20::ApplicationCommandsResolver applicationCommandsResolver,
        M20::Nvs::INvsMenu& nvsMenu,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::Math::IMathUtilities& mathUtilities,
        M90::Time::ITimeUtilities& timeUtilities)
    :
        _applicationCommandsResolver(applicationCommandsResolver),
        _applicationModesStates(*this, applicationCommandsResolver),
        _applicationSelectionStates(*this, nvsMenu, randomService, assert),
        _highscoresStates(*this, applicationCommandsResolver),
        _playerIdStates(*this, applicationCommandsResolver),
        _settingsStates(applicationCommandsResolver, timeUtilities),
        _settingsMenuStates(*this, applicationCommandsResolver, timeUtilities),
        _generalSettingsStates(*this, applicationCommandsResolver, timeUtilities),
        _generalSettingsSelected(false),
        _currentState(EState::S000_Welcome),
        _previousState(EState::S900_SettingInteger),
        _timeInCurrentState(timeUtilities.GetCurrentTimeInUs()),
        _swapFavoriteStatus(false),
        _mathUtilities(mathUtilities),
        _timeUtilities(timeUtilities)
    {
        // No actions required.
    }

    ApplicationModesStates& States::GetApplicationModesStates()
    {
        return _applicationModesStates;
    }

    ApplicationSelectionStates& States::GetApplicationSelectionStates()
    {
        return _applicationSelectionStates;
    }

    void States::SetStateIf(bool condition, EState newState)
    {
        if (condition)
        {
            _currentState = newState;
            _timeInCurrentState = _timeUtilities.GetCurrentTimeInUs();
            ExecuteCurrentState();
        }
    }

    void States::SetState(EState newState)
    {
        _currentState = newState;
        _timeInCurrentState = _timeUtilities.GetCurrentTimeInUs();
        ExecuteCurrentState();
    }

    void States::ExecuteCurrentState()
    {
        using enum EState;
        switch (_currentState)
        {
        case S021_SelectTag:
            _applicationSelectionStates.FilterSelectableTags();
            break;

        case S010_SelectApplicationType:
            _generalSettingsSelected = false;
            break;

        case S030_SelectApplication:
            _applicationSelectionStates.FilterSelectableApplications();
            break;

        case S040_ApplicationMode:
            _applicationModesStates.ExecuteS040State();
            break;

        default:
            // Ignore others
            break;
        }
    }

    HighscoresStates& States::GetHighscoresStates()
    {
        return _highscoresStates;
    }

    PlayerIdStates& States::GetPlayerIdStates()
    {
        return _playerIdStates;
    }

    SettingsMenuStates& States::GetSettingsMenuStates()
    {
        return _settingsMenuStates;
    }

    const SettingsMenuStates& States::GetSettingsMenuStates() const
    {
        return _settingsMenuStates;
    }

    GeneralSettingsStates& States::GetGeneralSettingsStates()
    {
        return _generalSettingsStates;
    }

    const GeneralSettingsStates& States::GetGeneralSettingsStates() const
    {
        return _generalSettingsStates;
    }

    bool States::IsGeneralSettingsSelected() const
    {
        return _generalSettingsSelected;
    }

    void States::ShowSettings()
    {
        const M20::Applications::EApplicationId applicationId =
            GetSelectedApplicationId();
        SetState(EState::S060_SelectPreset);
        _settingsMenuStates.Enter(applicationId);
    }

    void States::OnJoystickCentered()
    {
        _settingsMenuStates.OnJoystickCentered();
        _generalSettingsStates.OnJoystickCentered();
    }

    uint8_t States::GetSelectedHighscoreIndex() const
    {
        return _highscoresStates.GetSelectedIndex();
    }

    M20::Applications::EApplicationId States::GetSelectedApplicationId() const
    {
        const std::vector<uint16_t> selectableApplicationIndices =
            _applicationSelectionStates.GetSelectableApplicationIndices();
        const uint16_t selectedApplicationIndex =
            _applicationSelectionStates.GetSelectedApplicationIndex();
        if (static_cast<size_t>(selectedApplicationIndex) >=
            selectableApplicationIndices.size())
        {
            return M20::Applications::EApplicationId::Menu;
        }

        const uint16_t applicationIndex =
            selectableApplicationIndices[selectedApplicationIndex];
        if (applicationIndex >=
            M20::Applications::ApplicationsInfo::GetNumberOfApplications())
        {
            return M20::Applications::EApplicationId::Menu;
        }

        return M20::Applications::ApplicationsInfo::GetIdByIndex(
            applicationIndex);
    }

    void States::ShowHighscores()
    {
        const M20::Applications::EApplicationId applicationId =
            GetSelectedApplicationId();
        SetState(EState::S050_Highscores);
        _highscoresStates.Enter(applicationId);
    }

    void States::ResetHighscores()
    {
        if (!_applicationCommandsResolver)
        {
            return;
        }

        const M20::Applications::EApplicationId applicationId =
            GetSelectedApplicationId();
        _applicationCommandsResolver().ResetHighscores(applicationId);
    }

    void States::ResetSettings()
    {
        if (!_applicationCommandsResolver)
        {
            return;
        }

        const M20::Applications::EApplicationId applicationId =
            GetSelectedApplicationId();
        _applicationCommandsResolver().ResetSettings(applicationId);
    }

    void States::ReturnFromPlayerId()
    {
        SetState(EState::S040_ApplicationMode);
    }

    bool States::GetSwapFavoriteStatus() const
    {
        return _swapFavoriteStatus;
    }

    States::EState States::GetCurrentState() const
    {
        return _currentState;
    }

    bool States::OnTimePassed()
    {
        bool changed = false;
    
        if (std::chrono::microseconds elapsedMsInCurrentState = 
            _timeUtilities.GetUsSince(_timeInCurrentState);
            (_currentState == EState::S000_Welcome) && 
            (elapsedMsInCurrentState >= WELCOME_STATE_TIME))
        {
            SetState(EState::S010_SelectApplicationType);
            changed = true;
        }

        if ((_currentState == EState::S050_Highscores) &&
            _highscoresStates.HasStateChanged())
        {
            changed = true;
        }

        if (((_currentState == EState::S060_SelectPreset) ||
             (_currentState == EState::S061_SelectSetting) ||
             (_currentState == EState::S062_EditSetting)) &&
            _settingsMenuStates.OnTimePassed())
        {
            changed = true;
        }

        if (((_currentState == EState::S070_GeneralSettings) ||
             (_currentState == EState::S071_EditGeneralSetting)) &&
            _generalSettingsStates.OnTimePassed())
        {
            changed = true;
        }

        _settingsStates.CheckSyncNvsSettings();

        return changed;
    }

    void States::OnSystemButtonPressed()
    {
        switch (_currentState) // NOSONAR: S1301 keep switch instead of if
        {
        case EState::S903_EnterPlayerId:
            _playerIdStates.Cancel();
            break;

        case EState::S060_SelectPreset:
        case EState::S061_SelectSetting:
        case EState::S062_EditSetting:
            _settingsMenuStates.OnSystemButtonPressed();
            break;

        case EState::S070_GeneralSettings:
        case EState::S071_EditGeneralSetting:
            _generalSettingsStates.OnSystemButtonPressed();
            break;

        case EState::S040_ApplicationMode:
            if (_applicationModesStates.GetSelectedApplicationMode() == 
                ApplicationModesStates::EApplicationMode::Running)
            {
                _applicationCommandsResolver().PauseApplication();
                _applicationModesStates.SetSelectedApplicationMode(
                    ApplicationModesStates::EApplicationMode::Resume);
                _applicationModesStates.FilterSelectableApplicationModes();
                break;
            }
            if ((_applicationCommandsResolver().GetActiveApplication() != nullptr) &&
                _applicationCommandsResolver().IsPaused())
            {
                // Keep the paused mode menu until the user resumes or quits.
                break;
            }
            [[fallthrough]];

        default:
            SetState(EState::S010_SelectApplicationType); // Return home
            break;
        }
    }

    void States::OnJoystickDirectionChanged(
        M30::Types::EJoystickDirection direction)
    {
        using enum M30::Types::EJoystickDirection;
        switch (direction)
        {
        case Up: 
            OnJoystickUp(); 
            break;

        case Right: 
            OnJoystickRight(); 
            break;

        case Down: 
            OnJoystickDown(); 
            break;

        case Left: 
            OnJoystickLeft();
            break;

        default: 
            // Ignore others
            break;
        }
    }

    void States::OnJoystickLeft()
    {
        using enum EState;
        switch (_currentState)
        {
        case S020_SelectViewMode: 
            SetState(S010_SelectApplicationType);
            break;

        case S021_SelectTag: 
            SetState(S020_SelectViewMode);
            break;

        case S030_SelectApplication: 
            SetState(S020_SelectViewMode);
            break;

        case S050_Highscores:
            SetState(S040_ApplicationMode);
            break;

        case S060_SelectPreset:
        case S061_SelectSetting:
        case S062_EditSetting:
            _settingsMenuStates.OnJoystickLeft();
            break;

        case S070_GeneralSettings:
        case S071_EditGeneralSetting:
            _generalSettingsStates.OnJoystickLeft();
            break;

        case S903_EnterPlayerId:
            _playerIdStates.OnJoystickLeft();
            break;

        case S040_ApplicationMode:
            if (ApplicationModesStates::EApplicationMode selectedApplicationMode =
                _applicationModesStates.GetSelectedApplicationMode(); 
                (selectedApplicationMode != ApplicationModesStates::EApplicationMode::Resume) &&
                (selectedApplicationMode != ApplicationModesStates::EApplicationMode::Quit))
            {
                SetState(S030_SelectApplication); 
                break;
            }
            break;
    
        default: 
            // Ignore others.
            break;
        }
    }

    void States::OnJoystickUp()
    {
        using enum EState;
        switch (_currentState)
        {
        case S000_Welcome: 
            SetState(S010_SelectApplicationType); 
            break;
        
        case S010_SelectApplicationType: 
            if (_generalSettingsSelected)
            {
                _generalSettingsSelected = false;
                _applicationSelectionStates.SetSelectedApplicationType(
                    Application::EType::Utility);
            }
            else if (_applicationSelectionStates.GetSelectedApplicationType() ==
                Application::EType::Game)
            {
                _generalSettingsSelected = true;
            }
            else
            {
                _applicationSelectionStates.ModifySelectedApplicationType(false); // decrease
            }
            break;

        case S020_SelectViewMode:
            _applicationSelectionStates.ModifySelectedViewMode(false); // decrease
            break;

        case S021_SelectTag: 
            if (!_applicationSelectionStates.GetSelectableTags().empty())
            {
                const auto count = _applicationSelectionStates.GetSelectableTags().size();
                const auto applicationTypeIndex = static_cast<uint8_t>(
                    (_applicationSelectionStates.GetSelectedTagIndex() - 1 + count) % count);
                _applicationSelectionStates.SetSelectedTagIndex(applicationTypeIndex);

            }
            break;

        case S030_SelectApplication:
            if (!_applicationSelectionStates
                    .GetSelectableApplicationIndices().empty())
            {
                _applicationSelectionStates.SetSelectedApplicationIndex(
                    static_cast<uint16_t>(_mathUtilities.Clamp(
                        _applicationSelectionStates.GetSelectedApplicationIndex() - 1,
                        0,
                        static_cast<int>(
                            _applicationSelectionStates
                                .GetSelectableApplicationIndices().size()) -
                            1)));
            }
            break;

        case S040_ApplicationMode: 
            _applicationModesStates.OnJoystickUp();
            break;

        case S050_Highscores:
            _highscoresStates.OnJoystickUp();
            break;

        case S060_SelectPreset:
        case S061_SelectSetting:
        case S062_EditSetting:
            _settingsMenuStates.OnJoystickUp();
            break;

        case S070_GeneralSettings:
        case S071_EditGeneralSetting:
            _generalSettingsStates.OnJoystickUp();
            break;

        case S903_EnterPlayerId:
            _playerIdStates.OnJoystickUp();
            break;

        default:
            // Ignore all others
            break;
        }
    }

    void States::OnJoystickDown()
    {
        using enum EState;
        switch (_currentState)
        {
        case S000_Welcome: 
            SetState(S010_SelectApplicationType); 
            break;

        case S010_SelectApplicationType: 
            if (_generalSettingsSelected)
            {
                _generalSettingsSelected = false;
                _applicationSelectionStates.SetSelectedApplicationType(
                    Application::EType::Game);
            }
            else if (_applicationSelectionStates.GetSelectedApplicationType() ==
                Application::EType::Utility)
            {
                _generalSettingsSelected = true;
            }
            else
            {
                _applicationSelectionStates.ModifySelectedApplicationType(true); // increase
            }
            break;

        case S020_SelectViewMode:
            _applicationSelectionStates.ModifySelectedViewMode(true); // increase
            break;

        case EState::S021_SelectTag: 
            if (!_applicationSelectionStates.GetSelectableTags().empty())
            {
                const auto count = _applicationSelectionStates.GetSelectableTags().size();
                const auto applicationTypeIndex = static_cast<uint8_t>(
                    (_applicationSelectionStates.GetSelectedTagIndex() + 1 + count) % count);
                _applicationSelectionStates.SetSelectedTagIndex(applicationTypeIndex);
            }
            break;

        case S030_SelectApplication:
            if (!_applicationSelectionStates
                    .GetSelectableApplicationIndices().empty())
            {
                _applicationSelectionStates.SetSelectedApplicationIndex(
                    static_cast<uint16_t>(_mathUtilities.Clamp(
                        _applicationSelectionStates.GetSelectedApplicationIndex() + 1,
                        0,
                        static_cast<int>(
                            _applicationSelectionStates
                                .GetSelectableApplicationIndices().size()) -
                            1)));
            }
            break;

        case S040_ApplicationMode:
            _applicationModesStates.OnJoystickDown();
            break;

        case S050_Highscores:
            _highscoresStates.OnJoystickDown();
            break;

        case S060_SelectPreset:
        case S061_SelectSetting:
        case S062_EditSetting:
            _settingsMenuStates.OnJoystickDown();
            break;

        case S070_GeneralSettings:
        case S071_EditGeneralSetting:
            _generalSettingsStates.OnJoystickDown();
            break;

        case S903_EnterPlayerId:
            _playerIdStates.OnJoystickDown();
            break;

        default: 
            // Ignore others
            break;
        }
    }

    void States::OnJoystickRight()
    {
        if (_currentState == EState::S903_EnterPlayerId)
        {
            _playerIdStates.OnJoystickRight();
            return;
        }
        if ((_currentState == EState::S060_SelectPreset) ||
            (_currentState == EState::S061_SelectSetting) ||
            (_currentState == EState::S062_EditSetting))
        {
            _settingsMenuStates.OnJoystickRight();
            return;
        }
        if ((_currentState == EState::S070_GeneralSettings) ||
            (_currentState == EState::S071_EditGeneralSetting))
        {
            _generalSettingsStates.OnJoystickRight();
            return;
        }
        OnJoystickButtonPressed();
    }

    void States::OnJoystickButtonPressed()
    {
        using enum EState;
        switch (_currentState)
        {
        case S000_Welcome:
            SetState(S010_SelectApplicationType);
            break;

        case S010_SelectApplicationType:
            if (_generalSettingsSelected)
            {
                _generalSettingsStates.Enter();
                SetState(S070_GeneralSettings);
            }
            else
            {
                SetState(S020_SelectViewMode); 
            }
            break;

        case S020_SelectViewMode: 
            SetState(_applicationSelectionStates.GetSelectedViewMode() == 
                ApplicationSelectionStates::EViewMode::Tag
                ? EState::S021_SelectTag 
                : EState::S030_SelectApplication);
            break;

        case S021_SelectTag:
            if (!_applicationSelectionStates.GetSelectableTags().empty())
            {
                SetState(S030_SelectApplication);
            }
            break;

        case S030_SelectApplication: 
            if (!_applicationSelectionStates.GetSelectableApplicationIndices().empty())
            {
                SetState(S040_ApplicationMode);
            }
            break;

        case S040_ApplicationMode: 
            _applicationModesStates.ProcessApplicationMode();
            break;

        case S060_SelectPreset:
        case S061_SelectSetting:
        case S062_EditSetting:
            _settingsMenuStates.OnJoystickButtonPressed();
            break;

        case S070_GeneralSettings:
        case S071_EditGeneralSetting:
            _generalSettingsStates.OnJoystickButtonPressed();
            break;

        case S903_EnterPlayerId:
            _playerIdStates.Confirm();
            break;

        default: 
            break; // Ignore
        }
    }

    bool States::StartApplication()
    {
        const std::vector<uint16_t> selectableApplicationIndices =
            _applicationSelectionStates.GetSelectableApplicationIndices();
        const uint16_t selectedApplicationIndex =
            _applicationSelectionStates.GetSelectedApplicationIndex();
        if (static_cast<size_t>(selectedApplicationIndex) >=
            selectableApplicationIndices.size())
        {
            return false;
        }

        const uint16_t applicationIndex =
            selectableApplicationIndices[selectedApplicationIndex];
        if (applicationIndex >=
            M20::Applications::ApplicationsInfo::GetNumberOfApplications())
        {
            return false;
        }

        M20::Applications::EApplicationId applicationIdToStart = 
            M20::Applications::ApplicationsInfo::GetIdByIndex(applicationIndex);
        _applicationCommandsResolver().StartApplication(applicationIdToStart);
        return true;
    }

    void States::ResumeApplication()
    {
        _applicationCommandsResolver().ResumeApplication();
    }

    void States::StopApplication()
    {
        const std::vector<uint16_t> selectableApplicationIndices =
            _applicationSelectionStates.GetSelectableApplicationIndices();
        const uint16_t selectedApplicationIndex =
            _applicationSelectionStates.GetSelectedApplicationIndex();
        if (static_cast<size_t>(selectedApplicationIndex) >=
            selectableApplicationIndices.size())
        {
            return;
        }

        const uint16_t applicationIndex =
            selectableApplicationIndices[selectedApplicationIndex];
        if (applicationIndex >=
            M20::Applications::ApplicationsInfo::GetNumberOfApplications())
        {
            return;
        }

        M20::Applications::EApplicationId applicationIdToQuit =
            M20::Applications::ApplicationsInfo::GetIdByIndex(applicationIndex);
        const std::optional<uint32_t> pendingHighscore =
            _applicationCommandsResolver
                ? _applicationCommandsResolver().GetPendingHighscore()
                : std::nullopt;
        _applicationCommandsResolver().StopApplication(applicationIdToQuit);
        if (pendingHighscore.has_value())
        {
            _playerIdStates.Enter(applicationIdToQuit, *pendingHighscore);
            SetState(EState::S903_EnterPlayerId);
        }
    }
}

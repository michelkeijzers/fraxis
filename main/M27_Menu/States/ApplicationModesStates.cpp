// @file ApplicationModesStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "States.hpp"
#include "ApplicationModesStates.hpp"
#include "../../M20_Applications/IApplicationCommands.hpp"
#include "../../M20_Applications/Applications/Application.hpp"
#include "../../M90_Utilities/Math/MathUtilities.hpp"
#include <cstdint>

namespace M27::States
{
    ApplicationModesStates::ApplicationModesStates(
        States& states,
        M20::ApplicationCommandsResolver applicationCommandsResolver)
    :
        _states(states),
        _applicationCommandsResolver(applicationCommandsResolver),
        _selectedApplicationMode(EApplicationMode::Start),
        _confirmResetHighscores(false)
    {
        // No functionality required.
    }

    ApplicationModesStates::EApplicationMode ApplicationModesStates::GetSelectedApplicationMode() 
        const
    {
        return _selectedApplicationMode;
    }

    bool ApplicationModesStates::IsConfirmResetHighscores() const
    {
        return _confirmResetHighscores;
    }

    void ApplicationModesStates::SetSelectedApplicationMode(
        EApplicationMode applicationMode)
    {
        _selectedApplicationMode = applicationMode;
        _confirmResetHighscores = false;
    }

    void ApplicationModesStates::ExecuteS040State()
    {
        _confirmResetHighscores = false;
        FilterSelectableApplicationModes();
        _selectedApplicationMode = _selectableApplicationModes.empty()
            ? EApplicationMode::Start
            : _selectableApplicationModes.front();
    }

    void ApplicationModesStates::FilterSelectableApplicationModes()
    {
        _selectableApplicationModes.clear();

        const M20::Applications::Application* activeApplication =
            _applicationCommandsResolver().GetActiveApplication();
        if ((activeApplication != nullptr) && _applicationCommandsResolver().IsPaused())
        {
            _selectableApplicationModes.push_back(EApplicationMode::Resume);
            _selectableApplicationModes.push_back(EApplicationMode::Quit);
            return;
        }

        for (
            uint8_t applicationModeIndex = 0;
            applicationModeIndex < static_cast<uint16_t>(EApplicationMode::Last);
            applicationModeIndex++)
        {
            auto applicationMode = 
                static_cast<EApplicationMode>(applicationModeIndex);
            bool add = true;

            using enum EApplicationMode;
            switch (applicationMode)
            {
            case Start:
                // Only add start when no application is active.
                add = (activeApplication == nullptr);
                break;

            case Running:
                // Never add running (why is this?) NOSONAR TODO
                add = false;
                break;

            case Resume: // fall through
            case Quit:
                // Only add running/resume when application is paused.
                add = ((activeApplication != nullptr) && _applicationCommandsResolver().IsPaused());
                break;

            case Highscores: // Fall through 
            case ResetHighscores:
                // Only add high scores or reset high scores when it is a game.
                add = (_states.GetApplicationSelectionStates().GetSelectedApplicationType() == 
                    Application::EType::Game);
                break;

            // Only add Settings and reset settings (NOSONAR TODO ?) when no application is active.
            case Settings: // Fall through 
            case ResetSettings:
                add = (activeApplication == nullptr);
                break;

            default:
                // Ignore.
                break;
            }

            if (add)
            {
                _selectableApplicationModes.push_back(
                    static_cast<EApplicationMode>(applicationModeIndex));
            }
        }
    }

    std::vector<ApplicationModesStates::EApplicationMode> 
        ApplicationModesStates::GetSelectableApplicationModes() const
    {
        return _selectableApplicationModes;
    }

    void ApplicationModesStates::OnJoystickUp()
    {
        using enum EApplicationMode;
        _confirmResetHighscores = false;
        switch (_selectedApplicationMode)
        {
        case Start:
            _selectedApplicationMode = 
                static_cast<EApplicationMode>(static_cast<uint16_t>(Last) - 1);
            break;

        case Running:
            // Do nothing
            break;

        case Resume:
            _selectedApplicationMode = Quit;
            break;

        case Quit:
            _selectedApplicationMode = Resume;
            break;

        case Settings:
            _selectedApplicationMode = Start;
            break;

        case MakeFavorite:
            if (_states.GetApplicationSelectionStates().GetSelectedApplicationType() == 
                Application::EType::Game)
            {
                _selectedApplicationMode = Highscores;
            }
            else
            {
                _selectedApplicationMode = Settings;
            }
            break;

        case ResetNumberOfTimesStarted:
            if (_states.GetApplicationSelectionStates().GetSelectedApplicationType() == 
                Application::EType::Game)
            {
                _selectedApplicationMode = ResetHighscores;
            }
            else
            {
                _selectedApplicationMode = ResetSettings;
            }
            break;

        default:
            const auto last = static_cast<uint8_t>(EApplicationMode::Last);
            _selectedApplicationMode = static_cast<EApplicationMode>(
                (static_cast<uint8_t>(_selectedApplicationMode) - 1 + last) % last);
            break;
        }

        FilterSelectableApplicationModes();
    }

    void ApplicationModesStates::OnJoystickDown()
    {
        using enum EApplicationMode;
        _confirmResetHighscores = false;
        switch (_selectedApplicationMode)
        {
        case Start:
            _selectedApplicationMode = Settings;
            break;

        case Running:
            // Do nothing
            break;

        case Resume:
            _selectedApplicationMode = Quit;
            break;

        case Quit:
            _selectedApplicationMode = Resume;
            break;

        case Settings:
            if (_states.GetApplicationSelectionStates().GetSelectedApplicationType() ==
                Application::EType::Game)
            {
                _selectedApplicationMode = Highscores;
            }
            else
            {
                _selectedApplicationMode = MakeFavorite;
            }
            break;

        case ResetSettings:
            if (_states.GetApplicationSelectionStates().GetSelectedApplicationType() == 
                Application::EType::Game)
            {
                _selectedApplicationMode = ResetHighscores;
            }
            else
            {
                _selectedApplicationMode = ResetNumberOfTimesStarted;
            }
            break;

        default:
            const auto last = static_cast<uint8_t>(EApplicationMode::Last);
            _selectedApplicationMode = static_cast<EApplicationMode>(
                (static_cast<uint8_t>(_selectedApplicationMode) + 1 + last) % last);
            break;
        }

        FilterSelectableApplicationModes();
    }

    void ApplicationModesStates::ProcessApplicationMode()
    {
        using enum EApplicationMode;
        if (GetSelectedApplicationMode() != ResetHighscores)
        {
            _confirmResetHighscores = false;
        }
        switch (GetSelectedApplicationMode())
        {
        case Start: 
        {
            if (_states.StartApplication())
            {
                _selectedApplicationMode = Running;
                FilterSelectableApplicationModes();

                // Sync NVS settings when starting an application as the timer of the menu is not called
                // anymore.
                _applicationCommandsResolver().SyncNvsSettings();
            }
        }
        break;

        case Resume:
        {
            _states.ResumeApplication();
            _selectedApplicationMode = Running;
            FilterSelectableApplicationModes();
        }
        break;

        case EApplicationMode::Quit:
        {
            _states.StopApplication();
            _selectedApplicationMode = EApplicationMode::Start;
            FilterSelectableApplicationModes();
        }
        break;

        case EApplicationMode::Highscores:
            _states.ShowHighscores();
            break;

        case EApplicationMode::Settings:
            _states.ShowSettings();
            break;

        case EApplicationMode::ResetSettings:
            _states.ResetSettings();
            break;

        case EApplicationMode::ResetHighscores:
            if (_confirmResetHighscores)
            {
                _confirmResetHighscores = false;
                _states.ResetHighscores();
            }
            else
            {
                _confirmResetHighscores = true;
            }
            break;

        default:
            // Ignore.
            break;
        }
    }
}

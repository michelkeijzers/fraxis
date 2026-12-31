// @file HighscoresStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "HighscoresStates.hpp"
#include "States.hpp"
#include "../../M20_Applications/Applications/Application.hpp"
#include "../../M20_Applications/IApplicationCommands.hpp"
#include <cstdint>

namespace M27::States
{
    HighscoresStates::HighscoresStates(
        States& states,
        M20::ApplicationCommandsResolver applicationCommandsResolver)
    :
        _states(states),
        _applicationCommandsResolver(applicationCommandsResolver),
        _applicationId(M20::Applications::EApplicationId::Count),
        _selectedIndex(0),
        _lastStatus(M20::Games::EHighscoresStatus::NotLoaded),
        _lastCount(0)
    {
        // No functionality required.
    }

    void HighscoresStates::Enter(
        M20::Applications::EApplicationId applicationId)
    {
        _applicationId = applicationId;
        _selectedIndex = 0;

        if (_applicationCommandsResolver)
        {
            _applicationCommandsResolver().RequestHighscores(applicationId);
        }

        _lastStatus = GetStatus();
        _lastCount = GetHighscores().GetCount();
    }

    void HighscoresStates::OnJoystickUp()
    {
        const uint8_t count = GetHighscores().GetCount();
        if (count == 0U)
        {
            _selectedIndex = 0;
            return;
        }
        _selectedIndex = static_cast<uint8_t>(
            (static_cast<uint16_t>(_selectedIndex) + count - 1U) % count);
    }

    void HighscoresStates::OnJoystickDown()
    {
        const uint8_t count = GetHighscores().GetCount();
        if (count == 0U)
        {
            _selectedIndex = 0;
            return;
        }
        _selectedIndex = static_cast<uint8_t>(
            (static_cast<uint16_t>(_selectedIndex) + 1U) % count);
    }

    M20::Applications::EApplicationId HighscoresStates::GetApplicationId() const
    {
        return _applicationId;
    }

    uint8_t HighscoresStates::GetSelectedIndex() const
    {
        return _selectedIndex;
    }

    M20::Games::EHighscoresStatus HighscoresStates::GetStatus() const
    {
        if (!_applicationCommandsResolver ||
            (static_cast<size_t>(_applicationId) >=
                static_cast<size_t>(M20::Applications::EApplicationId::Count)))
        {
            return M20::Games::EHighscoresStatus::NotLoaded;
        }
        return _applicationCommandsResolver().GetHighscoresStatus(_applicationId);
    }

    const M20::Games::Highscores& HighscoresStates::GetHighscores() const
    {
        static const M20::Games::Highscores emptyHighscores{};
        if (!_applicationCommandsResolver ||
            (static_cast<size_t>(_applicationId) >=
                static_cast<size_t>(M20::Applications::EApplicationId::Count)))
        {
            return emptyHighscores;
        }
        return _applicationCommandsResolver().GetHighscores(_applicationId);
    }

    bool HighscoresStates::HasStateChanged()
    {
        const M20::Games::EHighscoresStatus status = GetStatus();
        const uint8_t count = GetHighscores().GetCount();
        if ((status != _lastStatus) || (count != _lastCount))
        {
            _lastStatus = status;
            _lastCount = count;
            return true;
        }
        return false;
    }
}

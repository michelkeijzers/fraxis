// @file PlayerIdStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PlayerIdStates.hpp"
#include "States.hpp"
#include "../../M20_Applications/IApplicationCommands.hpp"
#include <algorithm>
#include <cstdint>

namespace M27::States
{
    PlayerIdStates::PlayerIdStates(
        States& states,
        M20::ApplicationCommandsResolver applicationCommandsResolver)
    :
        _states(states),
        _applicationCommandsResolver(applicationCommandsResolver),
        _applicationId(M20::Applications::EApplicationId::Count),
        _score(0),
        _name{ 'A', 'A', 'A' },
        _cursorPosition(0)
    {
        // No functionality required.
    }

    void PlayerIdStates::Enter(
        M20::Applications::EApplicationId applicationId,
        uint32_t score)
    {
        _applicationId = applicationId;
        _score = score;
        _name = { 'A', 'A', 'A' };
        _cursorPosition = 0;
    }

    void PlayerIdStates::StepCharacter(int8_t step)
    {
        const size_t count = CHARACTERS.size();
        const size_t found = CHARACTERS.find(_name[_cursorPosition]);
        const size_t index = (found == std::string_view::npos) ? 0U : found;
        const size_t nextIndex = (step > 0)
            ? ((index + 1U) % count)
            : ((index + count - 1U) % count);
        _name[_cursorPosition] = CHARACTERS[nextIndex];
    }

    void PlayerIdStates::OnJoystickUp()
    {
        StepCharacter(-1);
    }

    void PlayerIdStates::OnJoystickDown()
    {
        StepCharacter(1);
    }

    void PlayerIdStates::OnJoystickLeft()
    {
        _cursorPosition = static_cast<uint8_t>(
            (_cursorPosition + NAME_LENGTH - 1U) % NAME_LENGTH);
    }

    void PlayerIdStates::OnJoystickRight()
    {
        _cursorPosition = static_cast<uint8_t>(
            (_cursorPosition + 1U) % NAME_LENGTH);
    }

    void PlayerIdStates::Confirm()
    {
        if (_applicationCommandsResolver)
        {
            _applicationCommandsResolver().SubmitHighscore(
                _applicationId, GetName(), _score);
        }
        _states.ReturnFromPlayerId();
    }

    void PlayerIdStates::Cancel()
    {
        _states.ReturnFromPlayerId();
    }

    M20::Applications::EApplicationId PlayerIdStates::GetApplicationId() const
    {
        return _applicationId;
    }

    uint32_t PlayerIdStates::GetScore() const
    {
        return _score;
    }

    std::string_view PlayerIdStates::GetName() const
    {
        return std::string_view(_name.data(), _name.size());
    }

    uint8_t PlayerIdStates::GetCursorPosition() const
    {
        return _cursorPosition;
    }
}

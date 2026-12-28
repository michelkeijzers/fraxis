// @file JoystickState.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "JoystickState.hpp"
#include "../../M30_Messages/Types.hpp"

namespace M20::IoStates
{
    JoystickState::JoystickState()
    :
        _direction(M30::Types::EJoystickDirection::Centered),
        _buttonState(false)
    {
        // No functionality required.
    }

    M30::Types::EJoystickDirection JoystickState::GetDirection() const
    {
        return _direction;
    }

    void JoystickState::SetDirection(M30::Types::EJoystickDirection direction)
    {
        _direction = direction;
    }

    bool JoystickState::GetButtonState() const 
    {
        return _buttonState; 
    }

    void JoystickState::SetButtonState(bool state) 
    {
        _buttonState = state; 
    }
} // namespace M20::IoStates

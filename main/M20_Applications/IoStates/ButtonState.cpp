// @file ButtonState.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ButtonState.hpp"

namespace M20::IoStates
{
    ButtonState::ButtonState() 
    :
        _state(false) 
    {
        // No functionality required.
    }

    bool ButtonState::GetState() const 
    {
        return _state; 
    }

    void ButtonState::SetState(bool state) 
    {
        _state = state; 
    }
} // namespace M20::IoStates

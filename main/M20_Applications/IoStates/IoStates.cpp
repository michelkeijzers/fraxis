// @file IoStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "IoStates.hpp"
#include <cstdint>

#include "../../M30_Messages/Types.hpp"

namespace M20::IoStates
{
    JoystickState& IoStates::GetJoystickState(M30::Types::EJoystickId joystickId)
    {
        return _joystickStates[static_cast<uint8_t>(joystickId)];
    }

    ButtonState& IoStates::GetSystemButtonState() 
    {
        return _systemButtonState; 
    }
} // namespace M20::IoStates

// @file IoStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M00_System/DeviceSettings.hpp"
#include "../../M30_Messages/Types.hpp"
#include "ButtonState.hpp"
#include "JoystickState.hpp"
#include <array>

namespace M20::IoStates
{
    class IoStates
    {
    public:
        IoStates() = default;

        IoStates(
            const IoStates& ) = delete;

        IoStates& operator=(
            const IoStates& ) = delete;

        IoStates(
            IoStates &&) = delete;

        IoStates& operator=(
            IoStates &&) = delete;

        ~IoStates() = default;

        JoystickState& GetJoystickState(
            M30::Types::EJoystickId joystickId);

        ButtonState& GetSystemButtonState();

    private:
        ButtonState _systemButtonState;
        
        std::array<JoystickState, M00::DeviceSettings::MCP23017_NUMBER_OF_JOYSTICKS>
            _joystickStates;
    };
} // namespace M20::IoStates

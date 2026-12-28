// @file JoystickState.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"

namespace M20::IoStates
{
    class JoystickState
    {
    public:
        JoystickState();

        [[nodiscard]] M30::Types::EJoystickDirection GetDirection() const;

        void SetDirection(
            M30::Types::EJoystickDirection direction);

        [[nodiscard]] bool GetButtonState() const;

        void SetButtonState(
            bool state);

    private:
        M30::Types::EJoystickDirection _direction;

        bool _buttonState;
    };
} // namespace M20::IoStates

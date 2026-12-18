#pragma once

#include "../../M30_Messages/Types.hpp"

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

#include "ButtonState.hpp"

namespace M20::IoStates
{
    ButtonState::ButtonState() : _state(false) {}

    bool ButtonState::GetState() const { return _state; }

    void ButtonState::SetState(bool state) { _state = state; }
} // namespace M20::IoStates

// @file JoystickDirectionResolver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "JoystickDirectionResolver.hpp"

namespace M20::Inputs
{
    namespace
    {
        using EInputId = M30::Types::EInputId;
        using EJoystickDirection = M30::Types::EJoystickDirection;
    }

    JoystickDirectionResolver::JoystickDirectionResolver()
    {
        Reset();
    }

    bool JoystickDirectionResolver::TryMap(
        EInputId inputId,
        std::size_t& joystickIndex,
        std::size_t& bitIndex)
    {
        using enum EInputId;
        switch (inputId)
        {
        case Player1JoystickUp:
            joystickIndex = 0;
            bitIndex = static_cast<std::size_t>(EBit::Up);
            return true;
        case Player1JoystickRight:
            joystickIndex = 0;
            bitIndex = static_cast<std::size_t>(EBit::Right);
            return true;
        case Player1JoystickDown:
            joystickIndex = 0;
            bitIndex = static_cast<std::size_t>(EBit::Down);
            return true;
        case Player1JoystickLeft:
            joystickIndex = 0;
            bitIndex = static_cast<std::size_t>(EBit::Left);
            return true;
        case Player2JoystickUp:
            joystickIndex = 1;
            bitIndex = static_cast<std::size_t>(EBit::Up);
            return true;
        case Player2JoystickRight:
            joystickIndex = 1;
            bitIndex = static_cast<std::size_t>(EBit::Right);
            return true;
        case Player2JoystickDown:
            joystickIndex = 1;
            bitIndex = static_cast<std::size_t>(EBit::Down);
            return true;
        case Player2JoystickLeft:
            joystickIndex = 1;
            bitIndex = static_cast<std::size_t>(EBit::Left);
            return true;

        case Player1JoystickButton:
        case Player2JoystickButton:
        case SystemButton:
        case Last:
            return false;
        }

        return false;
    }

    bool JoystickDirectionResolver::IsDirectionInput(EInputId inputId) const
    {
        std::size_t joystickIndex = 0;
        std::size_t bitIndex = 0;
        return TryMap(inputId, joystickIndex, bitIndex);
    }

    std::optional<JoystickDirectionResolver::DirectionChange>
    JoystickDirectionResolver::OnInputEvent(
        EInputId inputId,
        EInputEvent event)
    {
        if ((event != EInputEvent::Pressed) &&
            (event != EInputEvent::Released))
        {
            return std::nullopt;
        }

        std::size_t joystickIndex = 0;
        std::size_t bitIndex = 0;
        if (!TryMap(inputId, joystickIndex, bitIndex))
        {
            return std::nullopt;
        }

        _pressed[joystickIndex][bitIndex] = (event == EInputEvent::Pressed);
        if (!UpdateDirection(joystickIndex))
        {
            return std::nullopt;
        }

        return DirectionChange{
            static_cast<M30::Types::EJoystickId>(joystickIndex),
            _directions[joystickIndex]
        };
    }

    void JoystickDirectionResolver::ClearInput(EInputId inputId)
    {
        std::size_t joystickIndex = 0;
        std::size_t bitIndex = 0;
        if (!TryMap(inputId, joystickIndex, bitIndex))
        {
            return;
        }

        _pressed[joystickIndex][bitIndex] = false;
        UpdateDirection(joystickIndex);
    }

    void JoystickDirectionResolver::Reset()
    {
        for (auto& joystick : _pressed)
        {
            joystick.fill(false);
        }
        _directions.fill(EJoystickDirection::Centered);
    }

    EJoystickDirection JoystickDirectionResolver::GetDirection(
        M30::Types::EJoystickId joystickId) const
    {
        const auto index = static_cast<std::size_t>(joystickId);
        if (index >= NUMBER_OF_JOYSTICKS)
        {
            return EJoystickDirection::Centered;
        }
        return _directions[index];
    }

    bool JoystickDirectionResolver::UpdateDirection(std::size_t joystickIndex)
    {
        if (joystickIndex >= NUMBER_OF_JOYSTICKS)
        {
            return false;
        }

        const auto& pressed = _pressed[joystickIndex];
        const bool up = pressed[static_cast<std::size_t>(EBit::Up)];
        const bool right = pressed[static_cast<std::size_t>(EBit::Right)];
        const bool down = pressed[static_cast<std::size_t>(EBit::Down)];
        const bool left = pressed[static_cast<std::size_t>(EBit::Left)];

        auto direction = EJoystickDirection::Centered;
        if (up)
        {
            if (left)
            {
                direction = EJoystickDirection::UpLeft;
            }
            else if (right)
            {
                direction = EJoystickDirection::UpRight;
            }
            else
            {
                direction = EJoystickDirection::Up;
            }
        }
        else if (down)
        {
            if (left)
            {
                direction = EJoystickDirection::DownLeft;
            }
            else if (right)
            {
                direction = EJoystickDirection::DownRight;
            }
            else
            {
                direction = EJoystickDirection::Down;
            }
        }
        else if (left)
        {
            direction = EJoystickDirection::Left;
        }
        else if (right)
        {
            direction = EJoystickDirection::Right;
        }

        if (direction == _directions[joystickIndex])
        {
            return false;
        }

        _directions[joystickIndex] = direction;
        return true;
    }
}

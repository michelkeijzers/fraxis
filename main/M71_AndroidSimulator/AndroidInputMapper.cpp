// @file AndroidInputMapper.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "AndroidInputMapper.hpp"
#include "../M72_SharedSimulator/SimulatorScreen.hpp"
#include "../M72_SharedSimulator/Components/SimAtariJoystick.hpp"
#include <android/keycodes.h>
#include <algorithm>

namespace
{
    bool IsSystemButtonKey(
        int androidKeyCode)
    {
        return androidKeyCode == AKEYCODE_BACK;
    }

    bool TryGetJoystickSwitch(
        int androidKeyCode,
        M30::Types::EJoystickId& joystickId,
        M70::Components::SimAtariJoystick::ESwitchBitNumber& switchBit)
    {
        using enum M30::Types::EJoystickId;
        using enum M70::Components::SimAtariJoystick::ESwitchBitNumber;

        switch (androidKeyCode)
        {
        case AKEYCODE_DPAD_UP:
            joystickId = Player1;
            switchBit = Up;
            return true;

        case AKEYCODE_DPAD_RIGHT:
            joystickId = Player1;
            switchBit = Right;
            return true;

        case AKEYCODE_DPAD_DOWN:
            joystickId = Player1;
            switchBit = Down;
            return true;

        case AKEYCODE_DPAD_LEFT:
            joystickId = Player1;
            switchBit = Left;
            return true;

        case AKEYCODE_DPAD_CENTER:
        case AKEYCODE_SPACE:
            joystickId = Player1;
            switchBit = Button;
            return true;

        case AKEYCODE_NUMPAD_8:
            joystickId = Player2;
            switchBit = Up;
            return true;

        case AKEYCODE_NUMPAD_6:
            joystickId = Player2;
            switchBit = Right;
            return true;

        case AKEYCODE_NUMPAD_2:
            joystickId = Player2;
            switchBit = Down;
            return true;

        case AKEYCODE_NUMPAD_4:
            joystickId = Player2;
            switchBit = Left;
            return true;

        case AKEYCODE_NUMPAD_5:
            joystickId = Player2;
            switchBit = Button;
            return true;

        default:
            return false;
        }
    }
}

namespace M70
{
    AndroidInputMapper::AndroidInputMapper()
    :
        _scale(1.0f),
        _offsetX(0.0f),
        _offsetY(0.0f)
    {
        // No functionality required.
    }

    void AndroidInputMapper::SetViewport(
        int width,
        int height)
    {
        if ((width <= 0) || (height <= 0))
        {
            return;
        }

        const float scaleX =
            static_cast<float>(width) / SIMULATOR_WIDTH;
        const float scaleY =
            static_cast<float>(height) / SIMULATOR_HEIGHT;
        _scale = std::min(scaleX, scaleY);
        if (_scale <= 0.0f)
        {
            _scale = 1.0f;
        }

        _offsetX =
            (static_cast<float>(width) - (SIMULATOR_WIDTH * _scale)) / 2.0f;
        _offsetY =
            (static_cast<float>(height) - (SIMULATOR_HEIGHT * _scale)) / 2.0f;
    }

    bool AndroidInputMapper::MapTouch(
        int viewX,
        int viewY,
        uint16_t& simulatorX,
        uint16_t& simulatorY) const
    {
        const float canvasX =
            (static_cast<float>(viewX) - _offsetX) / _scale;
        const float canvasY =
            (static_cast<float>(viewY) - _offsetY) / _scale;

        if ((canvasX < 0.0f) || (canvasY < 0.0f) ||
            (canvasX >= SIMULATOR_WIDTH) || (canvasY >= SIMULATOR_HEIGHT))
        {
            return false;
        }

        simulatorX = static_cast<uint16_t>(canvasX);
        simulatorY = static_cast<uint16_t>(canvasY);
        return true;
    }

    void AndroidInputMapper::HandleKeyDown(
        int androidKeyCode,
        SimulatorScreen& screen) const
    {
        HandleKey(androidKeyCode, true, screen);
    }

    void AndroidInputMapper::HandleKeyUp(
        int androidKeyCode,
        SimulatorScreen& screen) const
    {
        HandleKey(androidKeyCode, false, screen);
    }

    void AndroidInputMapper::HandleKey(
        int androidKeyCode,
        bool state,
        SimulatorScreen& screen) const
    {
        if (IsSystemButtonKey(androidKeyCode))
        {
            screen.TriggerSystemButton(state);
            return;
        }

        M30::Types::EJoystickId joystickId = M30::Types::EJoystickId::Player1;
        Components::SimAtariJoystick::ESwitchBitNumber switchBit =
            Components::SimAtariJoystick::ESwitchBitNumber::None;
        if (!TryGetJoystickSwitch(androidKeyCode, joystickId, switchBit))
        {
            return;
        }
        screen.TriggerJoystickSwitch(joystickId, switchBit, state);
    }
}

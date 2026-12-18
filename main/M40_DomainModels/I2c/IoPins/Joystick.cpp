// @file Joystick.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Joystick.hpp"
#include "../IoPins/IoPinsDomainModel.hpp"
#include "../../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../../M90_Utilities/Dirty/Dirty.hpp"

namespace M40::I2c
{
    Joystick::Joystick(
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        M30::Types::EJoystickId joystickId)
    :  
        _mcp23017DeviceModel(mcp23017DeviceModel),
        _id(joystickId),
        _buttonState(false),
        _direction(M30::Types::EJoystickDirection::Centered)
    {
        // No functionality required
    }

    M30::Types::EJoystickId Joystick::GetId() const
    {
        return _id;
    }

    /// @brief Updates button state and direction from device model. The method is called after an 
    /// MCP23017 interrupt
    /// by M60 DeviceDrivers layer, I2c Task delegate.
    /// All inputs are reversed, because a button has default active low.
    void Joystick::UpdateInputs()
    {
        UpdateButtonState();
        UpdateDirection();
    }

    void Joystick::UpdateButtonState()
    {
        bool isPlayer1 = (_id == M30::Types::EJoystickId::Player1);
        uint8_t buttonBit = isPlayer1   ? DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON 
                                        : DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON;

        const bool newButtonState   = !(_mcp23017DeviceModel.GetInputBit(buttonBit));
        if (newButtonState != _buttonState)
        {
            _buttonState = newButtonState;
            _buttonStateDirty.MarkDirty();
        }
    }

    void Joystick::UpdateDirection()
    {
        bool isPlayer1 = (_id == M30::Types::EJoystickId::Player1);
        uint8_t upBit    = isPlayer1    ? DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP
                                        : DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP;
        uint8_t rightBit = isPlayer1    ? DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT
                                        : DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT;
        uint8_t downBit  = isPlayer1    ? DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN
                                        : DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN;
        uint8_t leftBit  = isPlayer1    ? DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT
                                        : DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT;

        const bool up               = !(_mcp23017DeviceModel.GetInputBit(upBit));
        const bool right            = !(_mcp23017DeviceModel.GetInputBit(rightBit));
        const bool down             = !(_mcp23017DeviceModel.GetInputBit(downBit));
        const bool left             = !(_mcp23017DeviceModel.GetInputBit(leftBit));

        auto newDirection = M30::Types::EJoystickDirection::Centered;
        if (up)
        {
            if (left)       newDirection = M30::Types::EJoystickDirection::UpLeft;
            else if (right) newDirection = M30::Types::EJoystickDirection::UpRight;
            else            newDirection = M30::Types::EJoystickDirection::Up;
        }
        else if (down)
        {
            if (left)       newDirection = M30::Types::EJoystickDirection::DownLeft;
            else if (right) newDirection = M30::Types::EJoystickDirection::DownRight;
            else            newDirection = M30::Types::EJoystickDirection::Down;
        }
        else
        {
            if (left)       newDirection = M30::Types::EJoystickDirection::Left;
            else if (right) newDirection = M30::Types::EJoystickDirection::Right;  
        }

        if (newDirection != _direction)
        {
            _direction = newDirection;
            _directionDirty.MarkDirty();
        }
    }

    M30::Types::EJoystickDirection Joystick::GetDirection() const
    {
        return _direction;
    }

    bool Joystick::GetButtonState() const
    {
        return _buttonState;
    }

    M90::Dirty::IDirty& Joystick::GetButtonStateDirty()
    {
        return _buttonStateDirty;
    }

    M90::Dirty::IDirty& Joystick::GetDirectionDirty()
    {
        return _directionDirty;
    }
}

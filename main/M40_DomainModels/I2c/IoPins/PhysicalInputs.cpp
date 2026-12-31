// @file PhysicalInputs.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PhysicalInputs.hpp"
#include "../../../M00_System/DeviceSettings.hpp"
#include "../../../M50_DeviceModels/I2c/Mcp23017/IMcp23017DeviceModel.hpp"

namespace M40::I2c
{
    namespace
    {
        using EInputId = M30::Types::EInputId;

        constexpr std::array<uint8_t, PhysicalInputs::NUMBER_OF_INPUTS>
            INPUT_BITS =
        {
            M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON,
            M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON
        };

        std::size_t ToIndex(EInputId id)
        {
            return static_cast<std::size_t>(id);
        }
    }

    void PhysicalInputs::UpdateInputs(
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel)
    {
        for (std::size_t index = 0; index < NUMBER_OF_INPUTS; ++index)
        {
            const bool newState =
                !mcp23017DeviceModel.GetInputBit(INPUT_BITS[index]);

            if (newState != _states[index])
            {
                _states[index] = newState;
                _dirty[index].MarkDirty();
            }
        }
    }

    bool PhysicalInputs::GetState(EInputId id) const
    {
        return _states[ToIndex(id)];
    }

    M90::Dirty::Dirty& PhysicalInputs::GetStateDirty(EInputId id)
    {
        return _dirty[ToIndex(id)];
    }
}

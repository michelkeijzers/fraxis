// @file SystemButton.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SystemButton.hpp"
#include "../IoPins/IoPinsDomainModel.hpp"
#include "../../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"

namespace M40::I2c
{
    SystemButton::SystemButton(
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel)
    :   
        _mcp23017DeviceModel(mcp23017DeviceModel),
        _state(false)
    {
        // No functionality required
    }

    /// @brief Updates the state of the system button, called after an MCP23017 interrupt by the I2c
    /// task delegate.
    /// @details The state is reversed because a button has default active low.
    void SystemButton::UpdateInput()
    {
        bool newState = !_mcp23017DeviceModel.GetInputBit(
            DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON);

        if (newState != _state)
        {
            _state = newState;
            _dirty.MarkDirty();
        }
    }

    bool SystemButton::GetState() const 
    {
        return _state;
    }

    M90::Dirty::Dirty& SystemButton::GetStateDirty()
    {
        return _dirty;
    }
}

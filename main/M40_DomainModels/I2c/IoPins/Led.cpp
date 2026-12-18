// @file Led.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Led.hpp"
#include "IoPinsDomainModel.hpp"
#include "../../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../../M30_Messages/Types.hpp"
#include "../../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../../M90_Utilities/Assert/IAssert.hpp"

namespace M40::I2c
{
    Led::Led(
        M90::Assert::IAssert& assert,
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel, 
        M30::Types::ELedId ledId) 
    :   
        _assert(assert),
        _mcp23017DeviceModel(mcp23017DeviceModel),
        _ledId(ledId),
        _state(false)
    {
        // No functionality required
    }

    void Led::SetState(bool state)
    {
        using enum M30::Types::ELedId;   // enables Player1, Player2, PlayPause, ...

        _state = state;
        uint8_t bit = 0;

        switch (_ledId)
        {
        case Player1: 
            bit = DeviceSettings::MCP23017_BIT_PLAYER_1_LED;
            break;

        case Player2: 
            bit = DeviceSettings::MCP23017_BIT_PLAYER_2_LED; 
            break;

        case PlayPause:
            bit = DeviceSettings::MCP23017_BIT_PAUSE_LED;   
            break;

        case Select:
            bit = DeviceSettings::MCP23017_BIT_SELECT_LED;   
            break;

        case Setup: 
            bit = DeviceSettings::MCP23017_BIT_SETUP_LED;   
            break;
    
        default:  
            _assert.Fail(M30::Types::ETaskId::I2cTask, "Illegal case");
        }

        _mcp23017DeviceModel.SetOutputBit(bit, state);
    }

    bool Led::GetState() const
    {
        return _state;
    }
}

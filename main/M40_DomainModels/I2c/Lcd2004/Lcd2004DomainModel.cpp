// @file Lcd2004DomainModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Lcd2004DomainModel.hpp"
#include "Lcd2004DomainModelConstants.hpp"
#include "../../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include "../../../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../../M90_Utilities/Assert/IAssert.hpp"

namespace M40::I2c
{
    Lcd2004DomainModel::Lcd2004DomainModel(
        M50::IDeviceModel& deviceModel,
        M50::I2c::ILcd2004DeviceModel& lcd2004DeviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    : 
        DomainModel(deviceModel, assert, log),
        _assert(assert),
        _lcd2004DeviceModel(lcd2004DeviceModel)
    {
        // No functionality required
    }

    void Lcd2004DomainModel::SetPredefinedCharacter(
        uint8_t slotIndex,
        uint8_t predefinedCharacterIndex)
    {
        GetLcd2004DeviceModel().SetPredefinedCharacterIndex(slotIndex, predefinedCharacterIndex);
    }

    void Lcd2004DomainModel::SetCustomCharacter(
        uint8_t slotIndex,
        std::array<uint8_t, Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH> data)
    {
        GetLcd2004DeviceModel().SetCustomCharacterData(slotIndex, data);
    }

    void Lcd2004DomainModel::SetLine(
        uint8_t lineNumber, 
        std::string_view line)
    {
        _assert.Equals(
            M30::Types::ETaskId::I2cTask, 
            static_cast<uint8_t>(line.length()), 
            Lcd2004DomainModelConstants::LINE_WIDTH, 
            "Line length must be 20 characters");

        _lines[lineNumber] = std::string(line);
        GetLcd2004DeviceModel().SetLine(lineNumber, line);
    }

    M50::I2c::ILcd2004DeviceModel& Lcd2004DomainModel::GetLcd2004DeviceModel()
    {
        return _lcd2004DeviceModel;
    }
}

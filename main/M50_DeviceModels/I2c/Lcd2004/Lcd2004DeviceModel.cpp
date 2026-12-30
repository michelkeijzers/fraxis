// @file Lcd2004DeviceModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "../../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include "Lcd2004DeviceModel.hpp"
#include "../../../M90_Utilities/Assert/Assert.hpp"
#include "../../../M90_Utilities/Container/IContainerUtilities.hpp"
#include "../../../M90_Utilities/String/StringUtilities.hpp"
#include <cstdint>

namespace M50::I2c
{
    Lcd2004DeviceModel::Lcd2004DeviceModel(
        uint8_t i2cAddress,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::String::IStringUtilities& stringUtilities)
    :
        DeviceModel(assert, log, stringUtilities),
        _i2cAddress(i2cAddress),
        _cursorPositionX(0),
        _cursorPositionY(0),
        _cursorEnabled(false),
        _isPredefinedCharacter({}),
        _customCharacterData({}),
        _predefinedCharacterIndices({}),
        _isCharacterDirty({}),
        _isCursorDirty(false),
        _containerUtilities(containerUtilities)
    {
        for (uint8_t lineIndex = 0; lineIndex < 4; lineIndex++)
        {
            _previousLines[lineIndex] = 
                std::string(M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH, ' ');
            _lines[lineIndex] = 
                std::string(M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH, ' ');
        }
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Lcd2004DeviceModel::~Lcd2004DeviceModel() = default;

    uint8_t Lcd2004DeviceModel::GetI2cAddress() const
    {
        return _i2cAddress;
    }

    void Lcd2004DeviceModel::Initialize()
    {
        MarkInitialized();
    }

    bool Lcd2004DeviceModel::IsPredefinedCharacter(
        uint8_t slotIndex) const
    {
        return _isPredefinedCharacter[slotIndex];
    }

    uint8_t Lcd2004DeviceModel::GetPredefinedCharacterIndex(
        uint8_t slotIndex) const
    {
        return _predefinedCharacterIndices[slotIndex];
    }

    uint8_t Lcd2004DeviceModel::GetCustomCharacterData(
        uint8_t slotIndex,
        uint8_t rowIndex) const
    {
        return _customCharacterData[slotIndex][rowIndex];
    }

    void Lcd2004DeviceModel::SetPredefinedCharacterIndex(
        uint8_t slotIndex,
        uint8_t predefinedCharacterIndex)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isPredefinedCharacter[slotIndex] = true;
        _predefinedCharacterIndices[slotIndex] = predefinedCharacterIndex;
        _isCharacterDirty[slotIndex] = true;
        MarkDirty();
    }

    void Lcd2004DeviceModel::SetCustomCharacterData(
        uint8_t slotIndex,
        std::array<uint8_t, 
        M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH> data)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isPredefinedCharacter[slotIndex] = false; // Custom character
        for (uint8_t index = 0; 
            index < M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH; 
            index++)
        {
            _customCharacterData[slotIndex][index] = data[index];
        }
        _isCharacterDirty[slotIndex] = true;
        MarkDirty();
    }

    std::string_view Lcd2004DeviceModel::GetPreviousLine(
        uint8_t lineNumber) const
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        return _previousLines[lineNumber];
    }

    std::string_view Lcd2004DeviceModel::GetLine(
        uint8_t lineNumber) const
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        return _lines[lineNumber];
    }

    void Lcd2004DeviceModel::SetLine(
        uint8_t lineNumber, std::string_view lineContent)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        if (_lines[lineNumber] == lineContent)
        {
            return;
        }
        _lines[lineNumber] = lineContent;
        MarkDirty();
    }

    bool Lcd2004DeviceModel::IsCharacterDirty(
        uint8_t slotIndex) const
    {
        return _isCharacterDirty[slotIndex];
    }

    void Lcd2004DeviceModel::ClearCharacterDirty(
        uint8_t slotIndex)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isCharacterDirty[slotIndex] = false;
    }

    bool Lcd2004DeviceModel::IsCursorDirty() const
    {
        return _isCursorDirty;
    }

    void Lcd2004DeviceModel::ClearCursorDirty()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isCursorDirty = false;
    }

    int8_t Lcd2004DeviceModel::GetDirtyLineNumber() const
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        return static_cast<int8_t>(
            _containerUtilities.FindFirstNonEqual(_previousLines, _lines));
    }

    void Lcd2004DeviceModel::UpdateLine(
        uint8_t lineIndex)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _previousLines[lineIndex] = _lines[lineIndex];
        if (GetDirtyLineNumber() == -1)
        {
            ClearDirty();
        }
    }

    bool Lcd2004DeviceModel::PerCharacterStrategy(
        uint8_t lineIndex) const
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        auto differentCharacters =
            static_cast<uint8_t>(GetStringUtilities().CountDifferentCharacters(
                _previousLines[lineIndex], _lines[lineIndex]));
        return (differentCharacters < FULL_LINE_STRATEGY_CHARACTERS); // See @details in class
    }
}
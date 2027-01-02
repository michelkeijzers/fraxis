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
        _displayEnabled(true),
        _backlightEnabled(true),
        _isClearScreenDirty(false),
        _isReturnHomeDirty(false),
        _isDisplayEnabledDirty(false),
        _isBacklightEnabledDirty(false),
        _isCursorPositionDirty(false),
        _isCursorEnabledDirty(false),
        _isPredefinedCharacter({}),
        _customCharacterData({}),
        _predefinedCharacterIndices({}),
        _isCharacterDirty({}),
        _containerUtilities(containerUtilities)
    {
        for (uint8_t lineIndex = 0; lineIndex < 4; lineIndex++)
        {
            _previousLines[lineIndex].reserve(
                M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH);
            _lines[lineIndex].reserve(
                M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH);
            _previousLines[lineIndex].assign(
                M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH, ' ');
            _lines[lineIndex].assign(
                M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH, ' ');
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

    void Lcd2004DeviceModel::ClearScreen()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        for (uint8_t lineIndex = 0;
            lineIndex < M40::I2c::Lcd2004DomainModelConstants::NUMBER_OF_LINES;
            ++lineIndex)
        {
            _previousLines[lineIndex].assign(
                M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH, ' ');
            _lines[lineIndex].assign(
                M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH, ' ');
        }
        _cursorPositionX = 0;
        _cursorPositionY = 0;
        _isCursorPositionDirty = false;
        _isReturnHomeDirty = false;
        _isClearScreenDirty = true;
        MarkDirty();
    }

    bool Lcd2004DeviceModel::IsClearScreenDirty() const
    {
        return _isClearScreenDirty;
    }

    void Lcd2004DeviceModel::ClearClearScreenDirty()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isClearScreenDirty = false;
        ClearDirtyIfNoPendingUpdates();
    }

    void Lcd2004DeviceModel::ReturnHome()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _cursorPositionX = 0;
        _cursorPositionY = 0;
        _isCursorPositionDirty = false;
        _isReturnHomeDirty = true;
        MarkDirty();
    }

    bool Lcd2004DeviceModel::IsReturnHomeDirty() const
    {
        return _isReturnHomeDirty;
    }

    void Lcd2004DeviceModel::ClearReturnHomeDirty()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isReturnHomeDirty = false;
        ClearDirtyIfNoPendingUpdates();
    }

    bool Lcd2004DeviceModel::IsDisplayEnabled() const
    {
        return _displayEnabled;
    }

    void Lcd2004DeviceModel::SetDisplayEnabled(bool enabled)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        if (_displayEnabled != enabled)
        {
            _displayEnabled = enabled;
            _isDisplayEnabledDirty = true;
            MarkDirty();
        }
    }

    bool Lcd2004DeviceModel::IsDisplayEnabledDirty() const
    {
        return _isDisplayEnabledDirty;
    }

    void Lcd2004DeviceModel::ClearDisplayEnabledDirty()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isDisplayEnabledDirty = false;
        ClearDirtyIfNoPendingUpdates();
    }

    bool Lcd2004DeviceModel::IsBacklightEnabled() const
    {
        return _backlightEnabled;
    }

    void Lcd2004DeviceModel::SetBacklightEnabled(bool enabled)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        if (_backlightEnabled != enabled)
        {
            _backlightEnabled = enabled;
            _isBacklightEnabledDirty = true;
            MarkDirty();
        }
    }

    bool Lcd2004DeviceModel::IsBacklightEnabledDirty() const
    {
        return _isBacklightEnabledDirty;
    }

    void Lcd2004DeviceModel::ClearBacklightEnabledDirty()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isBacklightEnabledDirty = false;
        ClearDirtyIfNoPendingUpdates();
    }

    uint8_t Lcd2004DeviceModel::GetCursorRow() const
    {
        return _cursorPositionY;
    }

    uint8_t Lcd2004DeviceModel::GetCursorColumn() const
    {
        return _cursorPositionX;
    }

    void Lcd2004DeviceModel::SetCursorPosition(uint8_t row, uint8_t column)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        GetAssert().IsBetween(
            M30::Types::ETaskId::I2cTask,
            row,
            0,
            M40::I2c::Lcd2004DomainModelConstants::NUMBER_OF_LINES,
            "cursor row");
        GetAssert().IsBetween(
            M30::Types::ETaskId::I2cTask,
            column,
            0,
            M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH,
            "cursor column");
        _cursorPositionY = row;
        _cursorPositionX = column;
        _isCursorPositionDirty = true;
        MarkDirty();
    }

    bool Lcd2004DeviceModel::IsCursorPositionDirty() const
    {
        return _isCursorPositionDirty;
    }

    void Lcd2004DeviceModel::ClearCursorPositionDirty()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isCursorPositionDirty = false;
        ClearDirtyIfNoPendingUpdates();
    }

    bool Lcd2004DeviceModel::IsCursorEnabled() const
    {
        return _cursorEnabled;
    }

    void Lcd2004DeviceModel::SetCursorEnabled(bool enabled)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        if (_cursorEnabled != enabled)
        {
            _cursorEnabled = enabled;
            _isCursorEnabledDirty = true;
            MarkDirty();
        }
    }

    bool Lcd2004DeviceModel::IsCursorEnabledDirty() const
    {
        return _isCursorEnabledDirty;
    }

    void Lcd2004DeviceModel::ClearCursorEnabledDirty()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isCursorEnabledDirty = false;
        ClearDirtyIfNoPendingUpdates();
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
        const std::string_view boundedContent = lineContent.substr(
            0u, M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH);
        if (std::string_view(_lines[lineNumber]) == boundedContent)
        {
            return;
        }
        _lines[lineNumber].assign(boundedContent);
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
        ClearDirtyIfNoPendingUpdates();
    }

    bool Lcd2004DeviceModel::IsCursorDirty() const
    {
        return _isCursorPositionDirty || _isCursorEnabledDirty;
    }

    void Lcd2004DeviceModel::ClearCursorDirty()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _isCursorPositionDirty = false;
        _isCursorEnabledDirty = false;
        ClearDirtyIfNoPendingUpdates();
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
        ClearDirtyIfNoPendingUpdates();
    }

    void Lcd2004DeviceModel::ClearDirtyIfNoPendingUpdates()
    {
        if (_isClearScreenDirty || _isReturnHomeDirty ||
            _isDisplayEnabledDirty || _isBacklightEnabledDirty ||
            _isCursorPositionDirty || _isCursorEnabledDirty ||
            (GetDirtyLineNumber() != -1))
        {
            return;
        }
        for (uint8_t slotIndex = 0;
            slotIndex < M60::I2c::LCD2004_NUMBER_OF_CUSTOM_CHARACTERS;
            ++slotIndex)
        {
            if (_isCharacterDirty[slotIndex])
            {
                return;
            }
        }
        ClearDirty();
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
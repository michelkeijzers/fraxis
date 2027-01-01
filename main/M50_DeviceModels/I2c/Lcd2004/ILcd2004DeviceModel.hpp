// @file ILcd2004DeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include <cstdint>
#include <string>
#include <array>

namespace M50::I2c
{
    class ILcd2004DeviceModel;
}

namespace M90
{
    namespace Assert
    {
        class IAssert;
    }

    namespace Log
    {
        class ILog;
    }

    namespace Container
    {
        class IContainerUtilities;
    }

    namespace StringUtilities
    {
        class IStringUtilities;
    }
}

namespace M50::I2c
{
    class ILcd2004DeviceModel
    {
    public:
        static constexpr uint8_t NUMBER_OF_LINES = 4;

        virtual ~ILcd2004DeviceModel() = default;

        [[nodiscard]] virtual uint8_t GetI2cAddress() const = 0;

        [[nodiscard]] virtual bool IsPredefinedCharacter(
            uint8_t slotIndex) const = 0;

        [[nodiscard]] virtual uint8_t GetPredefinedCharacterIndex(
            uint8_t slotIndex) const = 0;

        [[nodiscard]] virtual uint8_t GetCustomCharacterData(
            uint8_t slotIndex,
            uint8_t rowIndex) const = 0;

        void virtual SetPredefinedCharacterIndex(
            uint8_t slotIndex,
            uint8_t predefinedCharacterIndex) = 0;

        void virtual SetCustomCharacterData(
            uint8_t slotIndex,
            std::array<uint8_t,
            M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH> data) = 0;

        [[nodiscard]] virtual std::string_view GetPreviousLine(
            uint8_t lineNumber) const = 0;

        [[nodiscard]] virtual std::string_view GetLine(
            uint8_t lineNumber) const = 0;

        void virtual SetLine(
            uint8_t lineNumber,
            std::string_view lineContent) = 0;

        [[nodiscard]] virtual bool IsCharacterDirty(uint8_t slotIndex) const = 0;
        
        virtual void ClearCharacterDirty(uint8_t slotIndex) = 0;

        [[nodiscard]] virtual bool IsCursorDirty() const = 0;
        
        virtual void ClearCursorDirty() = 0;

        virtual void ClearScreen() = 0;

        [[nodiscard]] virtual bool IsClearScreenDirty() const = 0;

        virtual void ClearClearScreenDirty() = 0;

        virtual void ReturnHome() = 0;

        [[nodiscard]] virtual bool IsReturnHomeDirty() const = 0;

        virtual void ClearReturnHomeDirty() = 0;

        [[nodiscard]] virtual bool IsDisplayEnabled() const = 0;

        virtual void SetDisplayEnabled(bool enabled) = 0;

        [[nodiscard]] virtual bool IsDisplayEnabledDirty() const = 0;

        virtual void ClearDisplayEnabledDirty() = 0;

        [[nodiscard]] virtual bool IsBacklightEnabled() const = 0;

        virtual void SetBacklightEnabled(bool enabled) = 0;

        [[nodiscard]] virtual bool IsBacklightEnabledDirty() const = 0;

        virtual void ClearBacklightEnabledDirty() = 0;

        [[nodiscard]] virtual uint8_t GetCursorRow() const = 0;

        [[nodiscard]] virtual uint8_t GetCursorColumn() const = 0;

        virtual void SetCursorPosition(uint8_t row, uint8_t column) = 0;

        [[nodiscard]] virtual bool IsCursorPositionDirty() const = 0;

        virtual void ClearCursorPositionDirty() = 0;

        [[nodiscard]] virtual bool IsCursorEnabled() const = 0;

        virtual void SetCursorEnabled(bool enabled) = 0;

        [[nodiscard]] virtual bool IsCursorEnabledDirty() const = 0;

        virtual void ClearCursorEnabledDirty() = 0;

        [[nodiscard]] virtual int8_t GetDirtyLineNumber() const = 0;

        virtual void UpdateLine(
            uint8_t lineIndex) = 0;

        [[nodiscard]] virtual bool PerCharacterStrategy(
            uint8_t lineIndex) const = 0;
    };
}

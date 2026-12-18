// @file ITm1637DeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>
#include <array>

namespace M50::SevenSegmentsDisplays
{
    class ITm1637DeviceModel
    {
    public:
            static const uint8_t MAX_NUMBER_OF_DIGITS = 8;
            static const uint16_t NUMBER_OF_SYMBOLS = 256;

            /// @brief Special symbols which are not within ASCII range.
            enum class ESymbol : uint8_t
            {
                Degrees = 0x80
            };

            virtual ~ITm1637DeviceModel() = default;

            [[nodiscard]] virtual bool IsEnabled() const = 0;

            virtual void Enable(
                bool enable) = 0;

            [[nodiscard]] virtual uint8_t GetBrightness() const = 0;

            virtual void SetBrightness(
                uint8_t brightness) = 0;

            [[nodiscard]] virtual uint8_t GetNumberOfDigits() = 0;

            virtual void SetNumberOfDigits(
                uint8_t numberOfDigits) = 0;

            [[nodiscard]] virtual uint8_t GetDigit(
                uint8_t index) = 0;

            virtual void SetDigit(
                uint8_t index, 
                uint8_t value) = 0;

            [[nodiscard]] virtual char GetCharacter(
                uint8_t index) = 0;

            virtual void SetCharacter(
                uint8_t index, 
                char character) = 0;

            [[nodiscard]] virtual bool GetAuxiliarySegment(
                uint8_t index) = 0;

            void virtual SetAuxiliarySegment(
                uint8_t index, 
                bool state) = 0;

            [[nodiscard]] virtual uint8_t GetSegmentsValue(
                uint8_t index) = 0;

            [[nodiscard]] virtual bool IsCharacterDirty(
                uint8_t index) = 0;

            /// @brief Clears all dirty flags.
            void virtual ClearDirty() = 0;
    };
} // namespace M50::SevenSegmentsDisplays
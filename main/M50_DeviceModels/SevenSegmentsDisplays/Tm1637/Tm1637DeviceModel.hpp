// @file Tm1637DeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ITm1637DeviceModel.hpp"
#include "../../DeviceModel.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M50::SevenSegmentsDisplays
{
    class Tm1637DeviceModel : public DeviceModel, public ITm1637DeviceModel
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        Tm1637DeviceModel(
            uint8_t numberOfDigits,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        Tm1637DeviceModel(
            const Tm1637DeviceModel&) = delete;

        Tm1637DeviceModel& operator=(
            const Tm1637DeviceModel&) = delete;

        Tm1637DeviceModel(
            Tm1637DeviceModel&&) = delete;

        Tm1637DeviceModel& operator=(
            Tm1637DeviceModel&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~Tm1637DeviceModel() override;

        [[nodiscard]] bool IsEnabled() const override;

        void Enable(
            bool enable) override;

        [[nodiscard]] uint8_t GetBrightness() const override;

        void SetBrightness(
            uint8_t brightness) override;

        [[nodiscard]] uint8_t GetNumberOfDigits() override;

        void SetNumberOfDigits(
            uint8_t numberOfDigits) override;

        void Initialize() override;

        [[nodiscard]] uint8_t GetDigit(
            uint8_t index) override;

        void SetDigit(
            uint8_t index,
            uint8_t value) override;

        [[nodiscard]] char GetCharacter(
            uint8_t index) override;

        void SetCharacter(
            uint8_t index, 
            char character) override;

        [[nodiscard]] bool GetAuxiliarySegment(
            uint8_t index) override;

        void SetAuxiliarySegment(
            uint8_t index, 
            bool state) override;

        [[nodiscard]] uint8_t GetSegmentsValue(
            uint8_t index) override;

        [[nodiscard]] bool IsCharacterDirty(
            uint8_t index) override;

        /// @brief Clears all dirty flags.
        void ClearDirty() override;

    private:
        bool _isEnabled;

        uint8_t _brightness;

        /// @todo: place in a different file, not store for each TM1637 instance.
        std::array<uint8_t, NUMBER_OF_SYMBOLS> _segmentsTable;

        /// @brief Number of digits used in _digits.
        uint8_t _numberOfDigits;

        /// @brief Only the most significant digits are used.
        std::array<char, MAX_NUMBER_OF_DIGITS> _characters;

        std::array<bool, MAX_NUMBER_OF_DIGITS> _digits;

        std::array<bool, MAX_NUMBER_OF_DIGITS> _auxiliarySegments;

        /// @brief Only the most significant segments are used.
        std::array<bool, MAX_NUMBER_OF_DIGITS> _dirtyCharacters;

        void FillSegmentsTable();
    };
}

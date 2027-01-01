// @file Lcd2004DomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Lcd2004DomainModelConstants.hpp"
#include "../../DomainModel.hpp"
#include <cstdint>
#include <string>
#include <array>

namespace M90::Assert
{
    class IAssert;
}

namespace M50::I2c
{
    class ILcd2004DeviceModel;
}

namespace M40::I2c
{
    class Lcd2004DomainModel : public DomainModel
    {
    public:
        explicit Lcd2004DomainModel(
            M50::IDeviceModel& deviceModel,
            M50::I2c::ILcd2004DeviceModel& lcd2004DeviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        Lcd2004DomainModel(
            const Lcd2004DomainModel&) = delete;
    
        Lcd2004DomainModel& operator=(
            const Lcd2004DomainModel&) = delete;
    
        Lcd2004DomainModel(
            Lcd2004DomainModel&&) = delete;
    
        Lcd2004DomainModel& operator=(
            Lcd2004DomainModel&&) = delete;

        ~Lcd2004DomainModel() override = default;

        void SetPredefinedCharacter(
            uint8_t slotIndex,
            uint8_t predefinedCharacterIndex);

        void SetCustomCharacter(
            uint8_t slotIndex,
            std::array<uint8_t, Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH> data);

        void SetLine(
            uint8_t lineNumber,
            std::string_view line);

        void ClearScreen();

        void ReturnHome();

        void SetDisplayEnabled(bool enabled);

        void SetBacklightEnabled(bool enabled);

        void SetCursorPosition(uint8_t row, uint8_t column);

        void SetCursorEnabled(bool enabled);

        M50::I2c::ILcd2004DeviceModel& GetLcd2004DeviceModel();

    private:
        M90::Assert::IAssert& _assert;

        std::array<std::string, M40::I2c::Lcd2004DomainModelConstants::NUMBER_OF_LINES> _lines;

        M50::I2c::ILcd2004DeviceModel& _lcd2004DeviceModel;
    };
}

// @file Lcd2004DomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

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
        static constexpr uint8_t NUMBER_OF_LINES = 4;

        static constexpr uint8_t LINE_WIDTH = 20;

        static constexpr uint8_t NUMBER_OF_CUSTOM_CHARACTERS = 8;

        static constexpr uint8_t CUSTOM_CHARACTER_DATA_LENGTH = 8; // bytes for data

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
            std::array<uint8_t, CUSTOM_CHARACTER_DATA_LENGTH> data);

        void SetLine(
            uint8_t lineNumber,
            std::string_view line);

        M50::I2c::ILcd2004DeviceModel& GetLcd2004DeviceModel();

    private:
        M90::Assert::IAssert& _assert;

        std::array<std::string, NUMBER_OF_LINES> _lines;
        /// TO DO FUTURE: Add cursor/screen enabled
        /// bool _screenEnabled;
        /// uint8_t _cursorX;
        /// uint8_t _cursorY;
        /// bool _cursorEnabled;

        M50::I2c::ILcd2004DeviceModel& _lcd2004DeviceModel;
    };
}

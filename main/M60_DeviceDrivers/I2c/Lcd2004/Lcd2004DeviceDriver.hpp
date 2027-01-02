// @file Lcd2004DeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ILcd2004DeviceDriver.hpp"
#include "../../DeviceDriver.hpp"
#include <cstdint>
#include <array>
#include <string>

namespace M81::RtosTask
{
    class IRtosTask;
}

namespace M90::Log
{
class ILog;
}

namespace M60::I2c
{
    class ILcd2004DeviceDriver;
    class II2cDeviceDriver;

    class Lcd2004DeviceDriver : public DeviceDriver, public ILcd2004DeviceDriver
    {
    public:
        enum class EPredefinedCharacters : uint8_t
        {
            TriangleUp,
            TriangleDown
        };

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        Lcd2004DeviceDriver(M50::IDeviceModel &deviceModel,
                            M50::I2c::ILcd2004DeviceModel &_lcd2004DeviceModel,
                            II2cDeviceDriver &i2cDeviceDriver,
                            M90::Assert::IAssert &assert,
                            M90::String::IStringUtilities &stringUtilities,
                            M90::Log::ILog *log = nullptr);

        Lcd2004DeviceDriver(
            const Lcd2004DeviceDriver&) = delete;
        
        Lcd2004DeviceDriver& operator=(
            const Lcd2004DeviceDriver&) = delete;
        
        Lcd2004DeviceDriver(
            Lcd2004DeviceDriver&&) = delete;
        
        Lcd2004DeviceDriver& operator=(
            Lcd2004DeviceDriver&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~Lcd2004DeviceDriver();

        M81::RtosTask::IRtosTask& GetRtosTask() override;
        
        void SetRtosTask(
            M81::RtosTask::IRtosTask& rtosTask) override;
        
        void Initialize() override;

        void Update() override;

    private:
        bool UpdateCustomCharacters();

        void UpdateCustomCharacter(
            uint8_t slotIndex);

        void SendDisplayControl();

        void SendBacklight();

        I2c::II2cDeviceDriver& GetI2cDeviceDriver();
        
        [[nodiscard]] uint8_t GetI2cAddress() const;

        void SendDifferentCharacters(
            uint8_t lineIndex);

        void SendFullLine(
            uint8_t lineIndex);

        void PrintChar(
            char character);

        void PrintLine(
            std::string_view line);

        void SetCursor(
            uint8_t row,
            uint8_t column);

        void Command(
            uint8_t cmd);

        void Data(
            uint8_t data);

        void WriteNibble(
            uint8_t nibble,
            uint8_t registerSelect);

        void WriteByte(
            uint8_t byte,
            uint8_t registerSelect);

        void MarkUnavailable();

        static constexpr uint8_t LCD_BACKLIGHT = 0x08;
        
        static constexpr uint8_t LCD_ENABLE = 0x04;
        
        static constexpr uint8_t LCD_RS = 0x01;

        M50::I2c::ILcd2004DeviceModel& _lcd2004DeviceModel;

        M81::RtosTask::IRtosTask* _rtosTask;

        I2c::II2cDeviceDriver& _i2cDeviceDriver;

        bool _displayEnabled;

        bool _cursorEnabled;

        bool _backlightEnabled;

        bool _available;

        bool _errorLogged;

        bool _writeFailed;

        uint8_t _retryCount;

        M90::Log::ILog *_log;

        static std::array<std::array<uint8_t, 
            LCD2004_CUSTOM_CHARACTER_DATA_LENGTH>,
            LCD2004_NUMBER_OF_CUSTOM_CHARACTERS> _characterData;
    };
}

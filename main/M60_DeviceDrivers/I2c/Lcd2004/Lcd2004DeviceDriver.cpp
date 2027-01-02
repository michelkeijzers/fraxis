// @file Lcd2004DeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Lcd2004DeviceDriver.hpp"
#include "../../../M00_System/BuildFlags.hpp"

#include "../../../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../../M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../../M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../../../M90_Utilities/Assert/IAssert.hpp"
#include "../../../M90_Utilities/Log/ILog.hpp"
#include <array>

namespace M60::I2c
{
    /* static */ std::array<std::array<uint8_t, LCD2004_CUSTOM_CHARACTER_DATA_LENGTH>,
        LCD2004_NUMBER_OF_CUSTOM_CHARACTERS> Lcd2004DeviceDriver::_characterData =
    {
        {
            {
                // ▲ Triangle up, alt 30 or U+25B2
                0x04, // 00100
                0x0E, // 01110
                0x1F, // 11111
                0x00, // 00000
                0x00, // 00000
                0x00, // 00000
                0x00, // 00000
                0x00, // 00000
            },
            {
                // ▼ Triangle down, alt 31 or U+25BC
                0x00, // 00000
                0x00, // 00000
                0x00, // 00000
                0x00, // 00000
                0x00, // 00000
                0x1F, // 11111
                0x0E, // 01110
                0x04 // 00100
            }
        }
    };

Lcd2004DeviceDriver::Lcd2004DeviceDriver(
    M50::IDeviceModel &deviceModel,
    M50::I2c::ILcd2004DeviceModel &lcd2004DeviceModel,
    I2c::II2cDeviceDriver &i2cDeviceDriver, M90::Assert::IAssert &assert,
    M90::String::IStringUtilities &stringUtilities, M90::Log::ILog *log)
    : DeviceDriver(deviceModel, assert, stringUtilities),
      _lcd2004DeviceModel(lcd2004DeviceModel), _rtosTask(nullptr),
      _i2cDeviceDriver(i2cDeviceDriver), _displayEnabled(true),
      _cursorEnabled(false), _backlightEnabled(true), _available(false),
      _errorLogged(false), _writeFailed(false), _retryCount(0), _log(log)
{
    // No actions required.
}

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Lcd2004DeviceDriver::~Lcd2004DeviceDriver() = default;

    M81::RtosTask::IRtosTask& Lcd2004DeviceDriver::GetRtosTask()
    {
        return *_rtosTask;
    }

    void Lcd2004DeviceDriver::SetRtosTask(
        M81::RtosTask::IRtosTask& rtosTask)
    {
        _rtosTask = &rtosTask;
    }

    I2c::II2cDeviceDriver& Lcd2004DeviceDriver::GetI2cDeviceDriver()
    {
        return _i2cDeviceDriver;
    }

    void Lcd2004DeviceDriver::Initialize()
    {
#if FRAXIS_DISABLE_LCD2004
        return;
#endif
        GetAssert().IsNot0(M30::Types::ETaskId::I2cTask, GetI2cAddress(), "I2C address not set");
        GetRtosTask().DelayTask(50);

        _displayEnabled = _lcd2004DeviceModel.IsDisplayEnabled();
        _cursorEnabled = _lcd2004DeviceModel.IsCursorEnabled();
        _backlightEnabled = _lcd2004DeviceModel.IsBacklightEnabled();
        _writeFailed = false;

        // 4-bit init sequence
        WriteNibble(0x30, 0);
        GetRtosTask().DelayTask(5);

        WriteNibble(0x30, 0);
        GetRtosTask().DelayTask(1);

        WriteNibble(0x20, 0);

        Command(0x28);        // 4-bit, 4 lines
        SendDisplayControl(); // display control from device model
        Command(0x06); // entry mode
        Command(0x01); // clear
        GetRtosTask().DelayTask(2);

        if (_writeFailed)
        {
            MarkUnavailable();
            return;
        }

        MarkInitialized();
        _available = true;
        _errorLogged = false;
        _retryCount = 0;
    }

    void Lcd2004DeviceDriver::MarkUnavailable()
    {
        _available = false;
        _retryCount = 0;
        if (!_errorLogged && (_log != nullptr))
        {
            _log->Text(M30::Types::ETaskId::I2cTask, "LCD2004 unavailable",
                       M30::Types::ELogLevel::Error);
            _errorLogged = true;
        }
    }

    uint8_t Lcd2004DeviceDriver::GetI2cAddress() const
    {
        return (static_cast<M50::I2c::Lcd2004DeviceModel&>(_lcd2004DeviceModel).GetI2cAddress());
    }

    void Lcd2004DeviceDriver::Update()
    {
#if FRAXIS_DISABLE_LCD2004
        return;
#endif
        if (!_available || !IsInitialized())
        {
#if FRAXIS_DISABLE_HARDWARE_RETRIES
            return;
#else
            constexpr uint8_t RETRY_UPDATE_INTERVAL = 10;
            if (++_retryCount >= RETRY_UPDATE_INTERVAL)
            {
                _retryCount = 0;
                Initialize();
            }
            return;
#endif
        }

        _writeFailed = false;

        if (_lcd2004DeviceModel.IsClearScreenDirty())
        {
            Command(0x01);
            GetRtosTask().DelayTask(2);
            if (_writeFailed)
            {
                MarkUnavailable();
                return;
            }
            _lcd2004DeviceModel.ClearClearScreenDirty();
        }

        if (_lcd2004DeviceModel.IsReturnHomeDirty())
        {
            Command(0x02);
            GetRtosTask().DelayTask(2);
            if (_writeFailed)
            {
                MarkUnavailable();
                return;
            }
            _lcd2004DeviceModel.ClearReturnHomeDirty();
        }

        bool displayControlDirty = false;
        if (_lcd2004DeviceModel.IsDisplayEnabledDirty())
        {
            _displayEnabled = _lcd2004DeviceModel.IsDisplayEnabled();
            displayControlDirty = true;
        }
        if (_lcd2004DeviceModel.IsCursorEnabledDirty())
        {
            _cursorEnabled = _lcd2004DeviceModel.IsCursorEnabled();
            displayControlDirty = true;
        }
        if (displayControlDirty)
        {
            SendDisplayControl();
            if (_writeFailed)
            {
                MarkUnavailable();
                return;
            }
            if (_lcd2004DeviceModel.IsDisplayEnabledDirty())
            {
                _lcd2004DeviceModel.ClearDisplayEnabledDirty();
            }
            if (_lcd2004DeviceModel.IsCursorEnabledDirty())
            {
                _lcd2004DeviceModel.ClearCursorEnabledDirty();
            }
        }

        if (_lcd2004DeviceModel.IsBacklightEnabledDirty())
        {
            _backlightEnabled = _lcd2004DeviceModel.IsBacklightEnabled();
            SendBacklight();
            if (_writeFailed)
            {
                MarkUnavailable();
                return;
            }
            _lcd2004DeviceModel.ClearBacklightEnabledDirty();
        }

        bool displayDataChanged = UpdateCustomCharacters();
        if (!_available)
        {
            return;
        }

        int8_t dirtyLineIndex = _lcd2004DeviceModel.GetDirtyLineNumber();
        if (dirtyLineIndex != -1)
        {
            auto unsignedDirtyLineIndex = static_cast<uint8_t>(dirtyLineIndex);
            if (_lcd2004DeviceModel.PerCharacterStrategy(unsignedDirtyLineIndex))
            {
                SendDifferentCharacters(unsignedDirtyLineIndex);
            }
            else
            {
                SendFullLine(unsignedDirtyLineIndex);
            }

            if (_writeFailed)
            {
                MarkUnavailable();
                return;
            }
            _lcd2004DeviceModel.UpdateLine(unsignedDirtyLineIndex);
            displayDataChanged = true;
        }

        if (_lcd2004DeviceModel.IsCursorPositionDirty() || displayDataChanged)
        {
            SetCursor(
                _lcd2004DeviceModel.GetCursorRow(),
                _lcd2004DeviceModel.GetCursorColumn());
            if (_writeFailed)
            {
                MarkUnavailable();
                return;
            }
            if (_lcd2004DeviceModel.IsCursorPositionDirty())
            {
                _lcd2004DeviceModel.ClearCursorPositionDirty();
            }
        }
    }

    void Lcd2004DeviceDriver::SendDisplayControl()
    {
        uint8_t command = 0x08;
        if (_displayEnabled)
        {
            command |= 0x04;
        }
        if (_cursorEnabled)
        {
            command |= 0x02;
        }
        Command(command);
    }

    void Lcd2004DeviceDriver::SendBacklight()
    {
        const uint8_t data = _backlightEnabled ? LCD_BACKLIGHT : 0U;
        if (!GetI2cDeviceDriver().Write(GetI2cAddress(), &data, sizeof(data)))
        {
            _writeFailed = true;
        }
    }

    bool Lcd2004DeviceDriver::UpdateCustomCharacters()
    {
        bool updated = false;
        for (uint8_t slotIndex = 0; slotIndex < LCD2004_NUMBER_OF_CUSTOM_CHARACTERS; slotIndex++)
        {
            if (_lcd2004DeviceModel.IsCharacterDirty(slotIndex))
            {
                UpdateCustomCharacter(slotIndex);
                if (_writeFailed)
                {
                    MarkUnavailable();
                    return updated;
                }
                _lcd2004DeviceModel.ClearCharacterDirty(slotIndex);
                updated = true;
            }
        }
        return updated;
    }

    void Lcd2004DeviceDriver::UpdateCustomCharacter(
        uint8_t slotIndex)
    {
        Command((0x40 | (slotIndex << 3))); // NOSONAR: ESP32 prefers uint8_t
        if (_lcd2004DeviceModel.IsPredefinedCharacter(slotIndex))
        {
            for (uint8_t rowIndex = 0; rowIndex < LCD2004_CUSTOM_CHARACTER_DATA_LENGTH; rowIndex++)
            {
                Data(_characterData[
                    static_cast<size_t>(_lcd2004DeviceModel.GetPredefinedCharacterIndex(slotIndex))]
                    [rowIndex]);
            }
        }
        else // Custom character
        {
            for (uint8_t rowIndex = 0; rowIndex < LCD2004_CUSTOM_CHARACTER_DATA_LENGTH; rowIndex++)
            {
                Data(_lcd2004DeviceModel.GetCustomCharacterData(slotIndex, rowIndex));
            }
        }
    }

    void Lcd2004DeviceDriver::SendDifferentCharacters(
        uint8_t lineIndex)
    {
        const std::string_view& previousLine = _lcd2004DeviceModel.GetPreviousLine(lineIndex);
        const std::string_view& line = _lcd2004DeviceModel.GetLine(lineIndex);

        int8_t cursorPosition = -1;

        GetAssert().Equals(
            M30::Types::ETaskId::I2cTask,
            static_cast<uint16_t>(previousLine.length()),
            static_cast<uint16_t>(line.length()),
            "Previous/Line");
        for (uint8_t index = 0; index < line.length(); index++)
        {
            if (previousLine[index] != line[index])
            {
                if (cursorPosition != index)
                {
                    SetCursor(lineIndex, index);
                    cursorPosition = static_cast<int8_t>(index);
                }
                PrintChar(line[index]);
                cursorPosition++;
            }
        }
    }

    void Lcd2004DeviceDriver::SendFullLine(
        uint8_t lineIndex)
    {
        SetCursor(lineIndex, 0);
        PrintLine(_lcd2004DeviceModel.GetLine(lineIndex));
    }


    void Lcd2004DeviceDriver::PrintChar(char characterToPrint)
    {
        Data(static_cast<uint8_t>(characterToPrint));
    }

    void Lcd2004DeviceDriver::PrintLine(
        std::string_view line)
    {
        for (char c : line)
        {
            PrintChar(c);
        }
    }

    void Lcd2004DeviceDriver::SetCursor(
        uint8_t row,
        uint8_t column)
    {
        static constexpr std::array<uint8_t, 4> ROW_OFFSETS = { 0x00, 0x40, 0x14, 0x54 }; // LCD2004

        uint8_t address = 0x80 | (ROW_OFFSETS[row] + column);
        Command(address);
    }

    void Lcd2004DeviceDriver::Command(
        uint8_t cmd)
    {
        WriteByte(cmd, 0);
    }

    void Lcd2004DeviceDriver::Data(
        uint8_t data)
    {
        WriteByte(data, 1);
    }

    void Lcd2004DeviceDriver::WriteNibble(
        uint8_t nibble,
        uint8_t registerSelect)
    {
        if (_writeFailed)
        {
            return;
        }

        const uint8_t backlight = _backlightEnabled ? LCD_BACKLIGHT : 0U;
        uint8_t data =
            nibble | backlight | (registerSelect ? LCD_RS : 0); // NOSONAR ESP32, keep uint8_t
        std::array<std::uint8_t, 3> buf =
        { data, static_cast<uint8_t>(data | LCD_ENABLE), data }; // NOSONAR S602, keep uint8_t
        if (!GetI2cDeviceDriver().Write(GetI2cAddress(), buf.data(),
                                        sizeof(buf)))
        {
            _writeFailed = true;
        }
    }

    void Lcd2004DeviceDriver::WriteByte(
        uint8_t byte,
        uint8_t registerSelect)
    {
        WriteNibble(byte&  0xF0, registerSelect); // NOSONAR ESP32 prefers uint8_t
        WriteNibble((byte << 4)&  0xF0, registerSelect); // NOSONAR ESP32 prefers uint8_t
    }
}

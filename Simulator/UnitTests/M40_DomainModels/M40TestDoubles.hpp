// @file M40TestDoubles.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only
//
// Shared test doubles for the M40 domain model unit tests.

#pragma once

#include "../M90_Utilities/TestDoubles.hpp"
#include "../../../main/M50_DeviceModels/DeviceModel.hpp"
#include "../../../main/M50_DeviceModels/I2c/Mcp23017/IMcp23017DeviceModel.hpp"
#include "../../../main/M50_DeviceModels/I2c/Lcd2004/ILcd2004DeviceModel.hpp"
#include "../../../main/M50_DeviceModels/SevenSegmentsDisplays/Tm1637/ITm1637DeviceModel.hpp"
#include "../../../main/M50_DeviceModels/Ws28xx/IWs28xxDeviceModel.hpp"
#include "../../../main/M50_DeviceModels/Spi/MicroSdCard/IMicroSdCardDeviceModel.hpp"
#include "../../../main/M50_DeviceModels/PassiveBuzzer/IPassiveBuzzerDeviceModel.hpp"
#include "../../../main/M50_DeviceModels/I2s/II2sDeviceModel.hpp"
#include "../../../main/M50_DeviceModels/I2s/Inmp1441/IInmp1441DeviceModel.hpp"
#include "../../../main/M50_DeviceModels/I2s/Max53987a/IMax53987aDeviceModel.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace M40::UnitTests
{
    class TestDeviceModel : public M50::DeviceModel
    {
    public:
        TestDeviceModel(
            M90::Assert::IAssert& assertion,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& strings)
        : M50::DeviceModel(assertion, log, strings)
        {
        }

        void Initialize() override
        {
            ++initializeCalls;
        }

        int initializeCalls = 0;
    };

    class TestMcp23017DeviceModel : public M50::I2c::IMcp23017DeviceModel
    {
    public:
        [[nodiscard]] uint8_t GetI2cAddress() const override { return i2cAddress; }

        [[nodiscard]] uint16_t GetInputPinsMask() const override { return inputPinsMask; }

        [[nodiscard]] uint16_t GetGpioStates() const override { return gpioStates; }

        void SetGpioStates(uint16_t value) override { gpioStates = value; }

        [[nodiscard]] bool GetInputBit(uint8_t bit) const override
        {
            return (inputStates & (1U << bit)) != 0;
        }

        void SetOutputBit(uint8_t bit, bool state) override
        {
            outputCalls.push_back({ bit, state });
            outputStates[bit] = state;
        }

        void PressBit(uint8_t bit)
        {
            inputStates &= static_cast<uint16_t>(~(1U << bit));
        }

        void ReleaseBit(uint8_t bit)
        {
            inputStates |= static_cast<uint16_t>(1U << bit);
        }

        uint8_t i2cAddress = 0x20;
        uint16_t inputPinsMask = 0xFFFF;
        uint16_t gpioStates = 0;
        /// @brief Active-low input lines, so 1 means released.
        uint16_t inputStates = 0xFFFF;
        std::vector<std::pair<uint8_t, bool>> outputCalls;
        std::array<bool, 16> outputStates {};
    };

    class TestLcd2004DeviceModel : public M50::I2c::ILcd2004DeviceModel
    {
    public:
        [[nodiscard]] uint8_t GetI2cAddress() const override { return 0x27; }

        [[nodiscard]] bool IsPredefinedCharacter(uint8_t) const override { return false; }

        [[nodiscard]] uint8_t GetPredefinedCharacterIndex(uint8_t) const override
        {
            return lastPredefinedCharacterIndex;
        }

        [[nodiscard]] uint8_t GetCustomCharacterData(
            uint8_t, uint8_t rowIndex) const override
        {
            return lastCustomCharacterData[rowIndex];
        }

        void SetPredefinedCharacterIndex(
            uint8_t slotIndex,
            uint8_t predefinedCharacterIndex) override
        {
            lastPredefinedSlot = slotIndex;
            lastPredefinedCharacterIndex = predefinedCharacterIndex;
        }

        void SetCustomCharacterData(
            uint8_t slotIndex,
            std::array<uint8_t,
                M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH> data) override
        {
            lastCustomSlot = slotIndex;
            lastCustomCharacterData = data;
        }

        [[nodiscard]] std::string_view GetPreviousLine(uint8_t) const override
        {
            return previousLine;
        }

        [[nodiscard]] std::string_view GetLine(uint8_t) const override
        {
            return lastLine;
        }

        void SetLine(
            uint8_t lineNumber,
            std::string_view lineContent) override
        {
            lastLineNumber = lineNumber;
            lastLine = std::string(lineContent);
        }

        [[nodiscard]] bool IsCharacterDirty(uint8_t) const override { return false; }

        void ClearCharacterDirty(uint8_t) override {}

        [[nodiscard]] bool IsCursorDirty() const override { return false; }

        void ClearCursorDirty() override {}

        void ClearScreen() override { ++clearScreenCalls; }

        [[nodiscard]] bool IsClearScreenDirty() const override { return false; }

        void ClearClearScreenDirty() override {}

        void ReturnHome() override { ++returnHomeCalls; }

        [[nodiscard]] bool IsReturnHomeDirty() const override { return false; }

        void ClearReturnHomeDirty() override {}

        [[nodiscard]] bool IsDisplayEnabled() const override
        {
            return displayEnabled;
        }

        void SetDisplayEnabled(bool enabled) override
        {
            displayEnabled = enabled;
            ++setDisplayEnabledCalls;
        }

        [[nodiscard]] bool IsDisplayEnabledDirty() const override
        {
            return false;
        }

        void ClearDisplayEnabledDirty() override {}

        [[nodiscard]] bool IsBacklightEnabled() const override
        {
            return backlightEnabled;
        }

        void SetBacklightEnabled(bool enabled) override
        {
            backlightEnabled = enabled;
            ++setBacklightEnabledCalls;
        }

        [[nodiscard]] bool IsBacklightEnabledDirty() const override
        {
            return false;
        }

        void ClearBacklightEnabledDirty() override {}

        [[nodiscard]] uint8_t GetCursorRow() const override
        {
            return cursorRow;
        }

        [[nodiscard]] uint8_t GetCursorColumn() const override
        {
            return cursorColumn;
        }

        void SetCursorPosition(uint8_t row, uint8_t column) override
        {
            cursorRow = row;
            cursorColumn = column;
            ++setCursorPositionCalls;
        }

        [[nodiscard]] bool IsCursorPositionDirty() const override
        {
            return false;
        }

        void ClearCursorPositionDirty() override {}

        [[nodiscard]] bool IsCursorEnabled() const override
        {
            return cursorEnabled;
        }

        void SetCursorEnabled(bool enabled) override
        {
            cursorEnabled = enabled;
            ++setCursorEnabledCalls;
        }

        [[nodiscard]] bool IsCursorEnabledDirty() const override
        {
            return false;
        }

        void ClearCursorEnabledDirty() override {}

        [[nodiscard]] int8_t GetDirtyLineNumber() const override { return -1; }

        void UpdateLine(uint8_t) override {}

        [[nodiscard]] bool PerCharacterStrategy(uint8_t) const override { return false; }

        uint8_t lastPredefinedSlot = 0;
        uint8_t lastPredefinedCharacterIndex = 0;
        uint8_t lastCustomSlot = 0;
        std::array<uint8_t,
            M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH>
                lastCustomCharacterData {};
        uint8_t lastLineNumber = 0;
        std::string lastLine;
        std::string previousLine;
        int clearScreenCalls = 0;
        int returnHomeCalls = 0;
        bool displayEnabled = true;
        int setDisplayEnabledCalls = 0;
        bool backlightEnabled = true;
        int setBacklightEnabledCalls = 0;
        uint8_t cursorRow = 0;
        uint8_t cursorColumn = 0;
        int setCursorPositionCalls = 0;
        bool cursorEnabled = false;
        int setCursorEnabledCalls = 0;
    };

    class TestTm1637DeviceModel : public M50::SevenSegmentsDisplays::ITm1637DeviceModel
    {
    public:
        TestTm1637DeviceModel()
        {
            characters.fill(' ');
        }

        [[nodiscard]] bool IsEnabled() const override { return enabled; }

        void Enable(bool value) override { enabled = value; }

        [[nodiscard]] uint8_t GetBrightness() const override { return brightness; }

        void SetBrightness(uint8_t value) override { brightness = value; }

        [[nodiscard]] uint8_t GetNumberOfDigits() override { return numberOfDigits; }

        void SetNumberOfDigits(uint8_t value) override { numberOfDigits = value; }

        [[nodiscard]] uint8_t GetDigit(uint8_t index) override { return digits[index]; }

        void SetDigit(uint8_t index, uint8_t value) override { digits[index] = value; }

        [[nodiscard]] char GetCharacter(uint8_t index) override { return characters[index]; }

        void SetCharacter(uint8_t index, char character) override
        {
            characters[index] = character;
        }

        [[nodiscard]] bool GetAuxiliarySegment(uint8_t index) override
        {
            return auxiliarySegments[index];
        }

        void SetAuxiliarySegment(uint8_t index, bool state) override
        {
            auxiliarySegments[index] = state;
        }

        [[nodiscard]] uint8_t GetSegmentsValue(uint8_t) override { return 0; }

        [[nodiscard]] bool IsCharacterDirty(uint8_t) override { return false; }

        void ClearDirty() override { ++clearDirtyCalls; }

        uint8_t numberOfDigits = 8;
        uint8_t brightness = 0;
        bool enabled = false;
        int clearDirtyCalls = 0;
        std::array<uint8_t, MAX_NUMBER_OF_DIGITS> digits {};
        std::array<char, MAX_NUMBER_OF_DIGITS> characters {};
        std::array<bool, MAX_NUMBER_OF_DIGITS> auxiliarySegments {};
    };

    class TestWs28xxDeviceModel : public M50::Ws28xx::IWs28xxDeviceModel
    {
    public:
        struct PixelCall
        {
            uint16_t index;
            uint8_t red;
            uint8_t green;
            uint8_t blue;
        };

        [[nodiscard]] uint16_t GetNumberOfLeds() const override { return numberOfLeds; }

        void SetBrightness(uint8_t value) override { brightness = value; }

        void SetPixel(
            uint16_t index,
            uint8_t red,
            uint8_t green,
            uint8_t blue) override
        {
            pixels.push_back({ index, red, green, blue });
        }

        bool FillGrbBufferToSend(std::vector<RgbStruct>&) override { return false; }

        void SetFrameReady() override { frameReady = true; }

        [[nodiscard]] RgbStruct* GetLeds() override { return nullptr; }

        uint16_t numberOfLeds = 360;
        uint8_t brightness = 0;
        bool frameReady = false;
        std::vector<PixelCall> pixels;
    };

    class TestMicroSdCardDeviceModel : public M50::SpiService::IMicroSdCardDeviceModel
    {
    public:
        [[nodiscard]] bool IsMounted() const override { return mounted; }

        [[nodiscard]] uint8_t GetSpiPort() const override { return spiPort; }

        void SetSpiPort(uint8_t value) override { spiPort = value; }

        [[nodiscard]] uint8_t GetCsPin() const override { return csPin; }

        void SetCsPin(uint8_t value) override { csPin = value; }

        [[nodiscard]] uint8_t GetMosiPin() const override { return mosiPin; }

        void SetMosiPin(uint8_t value) override { mosiPin = value; }

        [[nodiscard]] uint8_t GetMisoPin() const override { return misoPin; }

        void SetMisoPin(uint8_t value) override { misoPin = value; }

        [[nodiscard]] uint8_t GetSclkPin() const override { return sclkPin; }

        void SetSclkPin(uint8_t value) override { sclkPin = value; }

        [[nodiscard]] uint32_t GetFrequency() const override { return frequency; }

        void SetFrequency(uint32_t value) override { frequency = value; }

        bool OpenFile(std::string_view filePath) override
        {
            lastPath = std::string(filePath);
            return openFileResult;
        }

        bool CloseFile() override { return closeFileResult; }

        bool ReadFile(
            uint8_t*,
            size_t length,
            size_t* bytesRead) override
        {
            lastReadLength = length;
            if (bytesRead != nullptr)
            {
                *bytesRead = bytesReadValue;
            }
            return readFileResult;
        }

        bool WriteFile(
            const uint8_t* buffer,
            size_t length,
            size_t* bytesWritten) override
        {
            lastWritten.assign(buffer, buffer + length);
            if (bytesWritten != nullptr)
            {
                *bytesWritten = bytesWrittenValue;
            }
            return writeFileResult;
        }

        bool SeekFile(size_t offset, uint8_t origin) override
        {
            lastSeekOffset = offset;
            lastSeekOrigin = origin;
            return seekFileResult;
        }

        size_t GetFileSize() override { return fileSize; }

        [[nodiscard]] bool FileExists(std::string_view filePath) override
        {
            lastPath = std::string(filePath);
            return fileExistsResult;
        }

        bool DeleteFile(std::string_view filePath) override
        {
            lastPath = std::string(filePath);
            return deleteFileResult;
        }

        bool ListFiles(std::vector<std::string>& fileList) override
        {
            fileList.insert(fileList.end(), listedFiles.begin(), listedFiles.end());
            return listFilesResult;
        }

        bool mounted = true;
        uint8_t spiPort = 0;
        uint8_t csPin = 0;
        uint8_t mosiPin = 0;
        uint8_t misoPin = 0;
        uint8_t sclkPin = 0;
        uint32_t frequency = 0;
        bool openFileResult = false;
        bool closeFileResult = false;
        bool readFileResult = false;
        bool writeFileResult = false;
        bool seekFileResult = false;
        bool fileExistsResult = false;
        bool deleteFileResult = false;
        bool listFilesResult = false;
        size_t fileSize = 0;
        size_t bytesReadValue = 0;
        size_t bytesWrittenValue = 0;
        size_t lastReadLength = 0;
        size_t lastSeekOffset = 0;
        uint8_t lastSeekOrigin = 0;
        std::string lastPath;
        std::vector<uint8_t> lastWritten;
        std::vector<std::string> listedFiles;
    };

    class TestPassiveBuzzerDeviceModel : public M50::PassiveBuzzer::IPassiveBuzzerDeviceModel
    {
    public:
        [[nodiscard]] uint32_t GetFrequency() const override { return frequency; }

        void SetFrequency(uint32_t value) override { frequency = value; }

        [[nodiscard]] bool IsPlaying() const override { return playing; }

        void SetPlaying(bool value) override { playing = value; }

        [[nodiscard]] uint8_t GetDutyCyclePercentage() const override
        {
            return dutyCyclePercentage;
        }

        void SetDutyCyclePercentage(uint8_t value) override
        {
            dutyCyclePercentage = value;
        }

        uint32_t frequency = 0;
        bool playing = false;
        uint8_t dutyCyclePercentage = 50;
    };

    class TestI2sDeviceModel : public M50::I2s::II2sDeviceModel
    {
    public:
        [[nodiscard]] uint8_t GetBclkPin() const override { return bclkPin; }

        void SetBclkPin(uint8_t value) override { bclkPin = value; }

        [[nodiscard]] uint8_t GetWsPin() const override { return wsPin; }

        void SetWsPin(uint8_t value) override { wsPin = value; }

        [[nodiscard]] uint8_t GetDinPin() const override { return dinPin; }

        void SetDinPin(uint8_t value) override { dinPin = value; }

        [[nodiscard]] uint8_t GetDoutPin() const override { return doutPin; }

        void SetDoutPin(uint8_t value) override { doutPin = value; }

        [[nodiscard]] uint32_t GetSampleRate() const override { return sampleRate; }

        void SetSampleRate(uint32_t value) override { sampleRate = value; }

        [[nodiscard]] uint16_t GetBitsPerSample() const override { return bitsPerSample; }

        void SetBitsPerSample(uint16_t value) override { bitsPerSample = value; }

        [[nodiscard]] uint8_t GetChannels() const override { return channels; }

        void SetChannels(uint8_t value) override { channels = value; }

        [[nodiscard]] uint8_t GetPort() const override { return port; }

        void SetPort(uint8_t value) override { port = value; }

        uint8_t port = 0;
        uint8_t bclkPin = 0;
        uint8_t wsPin = 0;
        uint8_t dinPin = 0;
        uint8_t doutPin = 0;
        uint32_t sampleRate = 0;
        uint16_t bitsPerSample = 0;
        uint8_t channels = 0;
    };

    class TestMax53987aDeviceModel : public M50::I2s::IMax53987aDeviceModel
    {
    public:
        [[nodiscard]] uint8_t GetI2sPort() const override { return i2sPort; }

        void SetI2sPort(uint8_t value) override { i2sPort = value; }

        uint8_t i2sPort = 0;
    };

    class TestInmp1441DeviceModel : public M50::I2s::IInmp1441DeviceModel
    {
    public:
        [[nodiscard]] uint8_t GetI2sPort() const override { return i2sPort; }

        void SetI2sPort(uint8_t value) override { i2sPort = value; }

        [[nodiscard]] bool IsRecording() const override { return recording; }

        void SetRecording(bool value) override { recording = value; }

        uint8_t i2sPort = 0;
        bool recording = false;
    };
}

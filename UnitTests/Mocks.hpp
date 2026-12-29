// @file Mocks.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only
//
// Shared test doubles for the host unit tests.

#pragma once

#include "M90_Utilities/Log/ILog.hpp"
#include "M90_Utilities/Assert/IAssert.hpp"
#include "M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "M50_DeviceModels/IDeviceModel.hpp"
#include "M50_DeviceModels/Ws28xx/IWs28xxDeviceModel.hpp"
#include "M50_DeviceModels/SevenSegmentsDisplays/Tm1637/ITm1637DeviceModel.hpp"
#include "M90_Utilities/String/IStringUtilities.hpp"

#include <array>
#include <cstdint>
#include <source_location>
#include <span>
#include <string>
#include <vector>

namespace ut
{
    class MockLog final : public M90::Log::ILog
    {
    public:
        uint32_t GetLogLevels() override
        {
            return _logLevels;
        }

        void SetLogLevels(uint32_t logLevels) override
        {
            _logLevels = logLevels;
        }

        void SetDiagnostics(
            M30::Diagnostics::DiagnosticsQueue& /*diagnosticsQueue*/,
            M00::Queues::DiagnosticsQueueWriter& /*diagnosticsQueueWriter*/) override
        {
        }

        void Entry(M30::Types::ETaskId /*taskId*/, std::string_view /*name*/) override
        {
        }

        void Exit(M30::Types::ETaskId /*taskId*/, std::string_view /*name*/) override
        {
        }

        void Pointer(M30::Types::ETaskId /*taskId*/, std::string_view /*name*/,
            const void* /*pointer*/) override
        {
        }

        void UInt(M30::Types::ETaskId /*taskId*/, std::string_view /*name*/,
            unsigned int /*value*/) override
        {
        }

        void Int(M30::Types::ETaskId /*taskId*/, std::string_view /*name*/, int /*value*/) override
        {
        }

        void IntAsBits(M30::Types::ETaskId /*taskId*/, std::string_view /*name*/,
            int /*value*/) override
        {
        }

        void Char(M30::Types::ETaskId /*taskId*/, std::string_view /*name*/, char /*value*/) override
        {
        }

        void String(M30::Types::ETaskId /*taskId*/, std::string_view /*name*/,
            std::string_view /*value*/) override
        {
        }

        void Text(
            M30::Types::ETaskId taskId,
            std::string_view text,
            M30::Types::ELogLevel logLevel) override
        {
            ++textCalls;
            _lastTaskId = taskId;
            _lastText = std::string(text);
            _lastLogLevel = logLevel;
        }

        uint32_t _logLevels = 0;
        int textCalls = 0;
        std::string _lastText;
        M30::Types::ETaskId _lastTaskId = M30::Types::ETaskId::System;
        M30::Types::ELogLevel _lastLogLevel = M30::Types::ELogLevel::Debug;
    };

    class MockAssert final : public M90::Assert::IAssert
    {
    public:
        void Fail(
            M30::Types::ETaskId /*taskId*/,
            std::string_view /*message*/,
            std::source_location /*sourceLocation*/) override
        {
            ++failCalls;
        }

        void IsTrue(
            M30::Types::ETaskId /*taskId*/,
            bool condition,
            std::string_view /*message*/,
            std::source_location /*sourceLocation*/) override
        {
            ++isTrueCalls;
            _lastCondition = condition;
        }

        void IsFalse(
            M30::Types::ETaskId /*taskId*/,
            bool condition,
            std::string_view /*message*/,
            std::source_location /*sourceLocation*/) override
        {
            ++isFalseCalls;
            _lastCondition = condition;
        }

        void IsNotNullptr(
            M30::Types::ETaskId /*taskId*/,
            void* /*pointer*/,
            std::string_view /*variableName*/,
            std::source_location /*sourceLocation*/) override
        {
        }

        void IsNotNullptr(
            M30::Types::ETaskId /*taskId*/,
            const void* /*pointer*/,
            std::string_view /*variableName*/,
            std::source_location /*sourceLocation*/) override
        {
        }

        void IsEsp32Pin(
            M30::Types::ETaskId /*taskId*/,
            uint8_t /*pin*/,
            std::string_view /*message*/,
            std::source_location /*sourceLocation*/) override
        {
        }

        std::string ToString(uint32_t value) override
        {
            return std::to_string(value);
        }

        void Equals(
            M30::Types::ETaskId /*taskId*/,
            uint32_t real,
            uint32_t expected,
            std::string_view /*variableName*/,
            std::source_location /*sourceLocation*/) override
        {
            ++equalsCalls;
            _lastEqualsPassed = (real == expected);
        }

        void Equals(
            M30::Types::ETaskId /*taskId*/,
            int real,
            int expected,
            std::string_view /*variableName*/,
            std::source_location /*sourceLocation*/) override
        {
            ++equalsCalls;
            _lastEqualsPassed = (real == expected);
        }

        void NotEquals(
            M30::Types::ETaskId /*taskId*/,
            uint32_t real,
            uint32_t expected,
            std::string_view /*variableName*/,
            std::source_location /*sourceLocation*/) override
        {
            ++notEqualsCalls;
            _lastNotEqualsPassed = (real != expected);
        }

        void IsNot0(
            M30::Types::ETaskId /*taskId*/,
            uint32_t real,
            std::string_view /*variableName*/,
            std::source_location /*sourceLocation*/) override
        {
            ++notEqualsCalls;
            _lastNotEqualsPassed = (real != 0);
        }

        void IsBetween(
            M30::Types::ETaskId /*taskId*/,
            uint32_t /*value*/,
            uint32_t /*minValueIncluding*/,
            uint32_t /*maxValueExcluding*/,
            std::string_view /*message*/,
            std::source_location /*sourceLocation*/) override
        {
            ++isBetweenCalls;
        }

        void AreUnique(
            M30::Types::ETaskId /*taskId*/,
            std::span<uint8_t> /*span*/,
            std::string_view /*message*/,
            std::source_location /*sourceLocation*/) override
        {
            ++areUniqueCalls;
        }

        int failCalls = 0;
        int isTrueCalls = 0;
        int isFalseCalls = 0;
        int equalsCalls = 0;
        int notEqualsCalls = 0;
        int isBetweenCalls = 0;
        int areUniqueCalls = 0;
        bool _lastCondition = false;
        bool _lastEqualsPassed = false;
        bool _lastNotEqualsPassed = false;
    };

    class MockRtosQueue final : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void* /*itemToQueue*/, uint32_t /*msToWait*/) override
        {
            ++sendCalls;
            return true;
        }

        bool Receive(void* /*item*/, uint32_t /*msToWait*/) override
        {
            ++receiveCalls;
            return true;
        }

        bool Peek(void* /*item*/, uint32_t /*ticksToWait*/) override
        {
            return true;
        }

        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return 0;
        }

        [[nodiscard]] uint32_t SpacesAvailable() const override
        {
            return 0;
        }

        int sendCalls = 0;
        int receiveCalls = 0;
    };

    class MockDeviceModel final : public M50::IDeviceModel
    {
    public:
        void Initialize() override
        {
            ++initializeCalls;
        }

        int initializeCalls = 0;
    };

    class MockWs28xxDeviceModel final : public M50::Ws28xx::IWs28xxDeviceModel
    {
    public:
        struct PixelCall
        {
            uint16_t index;
            uint8_t red;
            uint8_t green;
            uint8_t blue;
        };

        [[nodiscard]] uint16_t GetNumberOfLeds() const override
        {
            return 360;
        }

        void SetBrightness(uint8_t brightness) override
        {
            _brightness = brightness;
        }

        void SetPixel(uint16_t index, uint8_t red, uint8_t green, uint8_t blue) override
        {
            _pixels.push_back({index, red, green, blue});
        }

        void FillGrbBufferToSend(std::vector<RgbStruct>& /*rgbBuffer*/) override
        {
        }

        RgbStruct* GetLeds() override
        {
            return nullptr;
        }

        void SetFrameReady() override
        {
            _frameReady = true;
        }

        std::vector<PixelCall> _pixels;
        uint8_t _brightness = 0;
        bool _frameReady = false;
    };

    class MockTm1637DeviceModel final : public M50::SevenSegmentsDisplays::ITm1637DeviceModel
    {
    public:
        MockTm1637DeviceModel()
        {
            _characters.fill(' ');
        }

        [[nodiscard]] bool IsEnabled() const override
        {
            return _enabled;
        }

        void Enable(bool enable) override
        {
            _enabled = enable;
        }

        [[nodiscard]] uint8_t GetBrightness() const override
        {
            return _brightness;
        }

        void SetBrightness(uint8_t brightness) override
        {
            _brightness = brightness;
        }

        [[nodiscard]] uint8_t GetNumberOfDigits() override
        {
            return _numberOfDigits;
        }

        void SetNumberOfDigits(uint8_t numberOfDigits) override
        {
            _numberOfDigits = numberOfDigits;
        }

        [[nodiscard]] uint8_t GetDigit(uint8_t index) override
        {
            return _digits[index];
        }

        void SetDigit(uint8_t index, uint8_t value) override
        {
            _digits[index] = value;
        }

        [[nodiscard]] char GetCharacter(uint8_t index) override
        {
            return _characters[index];
        }

        void SetCharacter(uint8_t index, char character) override
        {
            _characters[index] = character;
        }

        [[nodiscard]] bool GetAuxiliarySegment(uint8_t index) override
        {
            return _auxiliarySegments[index];
        }

        void SetAuxiliarySegment(uint8_t index, bool state) override
        {
            _auxiliarySegments[index] = state;
        }

        [[nodiscard]] uint8_t GetSegmentsValue(uint8_t /*index*/) override
        {
            return 0;
        }

        [[nodiscard]] bool IsCharacterDirty(uint8_t /*index*/) override
        {
            return false;
        }

        void ClearDirty() override
        {
        }

        uint8_t _numberOfDigits = 8;
        uint8_t _brightness = 0;
        bool _enabled = false;
        std::array<uint8_t, MAX_NUMBER_OF_DIGITS> _digits {};
        std::array<char, MAX_NUMBER_OF_DIGITS> _characters {};
        std::array<bool, MAX_NUMBER_OF_DIGITS> _auxiliarySegments {};
    };

    class MockStringUtilities final : public M90::String::IStringUtilities
    {
    public:
        std::string Center(std::string_view /*text*/, size_t /*width*/) override
        {
            return {};
        }

        std::string LeftAlign(std::string_view /*text*/, size_t /*width*/) override
        {
            return {};
        }

        void CopyToBuffer(std::string_view /*source*/, char* /*buffer*/,
            size_t /*bufferSize*/) override
        {
        }

        int CountDifferentCharacters(const std::string_view /*string1*/,
            const std::string_view /*string2*/) override
        {
            return 0;
        }

        M90::Assert::IAssert& GetAssert() override
        {
            return _assert;
        }

        MockAssert& GetMockAssert()
        {
            return _assert;
        }

    private:
        MockAssert _assert;
    };
}

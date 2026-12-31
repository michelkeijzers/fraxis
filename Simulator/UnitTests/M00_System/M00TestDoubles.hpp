// @file M00TestDoubles.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only
//
// Shared test doubles for the M00 system simulator unit tests.

#pragma once

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <deque>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "../../../main/M80_Services/UartService/IUartService.hpp"
#include "../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../main/M90_Utilities/Assert/IAssert.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../main/M90_Utilities/Time/ITimeUtilities.hpp"
#include "../M90_Utilities/TestDoubles.hpp"

namespace M00::UnitTests
{
    class RecordingAssert : public M90::UnitTests::TestAssert
    {
    public:
        struct BetweenCall
        {
            uint32_t value;
            uint32_t minValueIncluding;
            uint32_t maxValueExcluding;
        };

        [[noreturn]] void Fail(
            M30::Types::ETaskId,
            std::string_view message,
            std::source_location) override
        {
            ++failCalls;
            lastFailMessage = std::string(message);
            throw std::runtime_error(lastFailMessage);
        }

        void IsNotNullptr(
            M30::Types::ETaskId taskId,
            void* pointer,
            std::string_view variableName,
            std::source_location sourceLocation) override
        {
            M90::UnitTests::TestAssert::IsNotNullptr(
                taskId, pointer, variableName, sourceLocation);
            lastVariableName = std::string(variableName);
        }

        void IsNotNullptr(
            M30::Types::ETaskId taskId,
            const void* pointer,
            std::string_view variableName,
            std::source_location sourceLocation) override
        {
            M90::UnitTests::TestAssert::IsNotNullptr(
                taskId, pointer, variableName, sourceLocation);
            lastVariableName = std::string(variableName);
        }

        void IsEsp32Pin(
            M30::Types::ETaskId taskId,
            uint8_t pin,
            std::string_view message,
            std::source_location sourceLocation) override
        {
            M90::UnitTests::TestAssert::IsEsp32Pin(
                taskId, pin, message, sourceLocation);
            pins.push_back(pin);
        }

        void IsBetween(
            M30::Types::ETaskId taskId,
            uint32_t value,
            uint32_t minValueIncluding,
            uint32_t maxValueExcluding,
            std::string_view message,
            std::source_location sourceLocation) override
        {
            M90::UnitTests::TestAssert::IsBetween(
                taskId, value, minValueIncluding, maxValueExcluding,
                message, sourceLocation);
            betweenCalls.push_back({ value, minValueIncluding, maxValueExcluding });
        }

        void AreUnique(
            M30::Types::ETaskId taskId,
            std::span<uint8_t> span,
            std::string_view message,
            std::source_location sourceLocation) override
        {
            M90::UnitTests::TestAssert::AreUnique(
                taskId, span, message, sourceLocation);
            uniqueSpans.emplace_back(span.begin(), span.end());
        }

        std::vector<uint8_t> pins;
        std::vector<BetweenCall> betweenCalls;
        std::vector<std::vector<uint8_t>> uniqueSpans;
        std::string lastVariableName;
        std::string lastFailMessage;
    };

    class TestTimeUtilities : public M90::Time::ITimeUtilities
    {
    public:
        std::chrono::microseconds GetCurrentTimeInUs() const override
        {
            return now;
        }

        std::chrono::microseconds GetUsBetween(
            std::chrono::microseconds fromUs,
            std::chrono::microseconds toUs) const override
        {
            return toUs - fromUs;
        }

        std::chrono::microseconds GetUsSince(
            std::chrono::microseconds startUs) const override
        {
            return now - startUs;
        }

        std::chrono::microseconds FrequencyToIntervalUs(
            uint32_t frequencyInHz) const override
        {
            return std::chrono::microseconds(1'000'000 / frequencyInHz);
        }

        std::chrono::microseconds now{ 0 };
    };

    class RecordingStringUtilities : public M90::String::StringUtilities
    {
    public:
        explicit RecordingStringUtilities(M90::Assert::IAssert& assertion)
        : M90::String::StringUtilities(assertion)
        {
        }

        void CopyToBuffer(
            std::string_view source,
            char* buffer,
            size_t bufferSize) override
        {
            ++copyToBufferCalls;
            copiedTexts.emplace_back(source);
            copiedBufferSizes.push_back(bufferSize);
            M90::String::StringUtilities::CopyToBuffer(
                source, buffer, bufferSize);
        }

        int copyToBufferCalls = 0;
        std::vector<std::string> copiedTexts;
        std::vector<size_t> copiedBufferSizes;
    };

    class RecordingUartService final : public M80::UartService::IUartService
    {
    public:
        void Initialize(
            uint8_t port,
            uint8_t txPin,
            uint8_t rxPin,
            uint32_t baudRate,
            uint16_t rxBufferSize,
            uint16_t txBufferSize) override
        {
            ++initializeCalls;
            lastPort = port;
            lastTxPin = txPin;
            lastRxPin = rxPin;
            lastBaudRate = baudRate;
            lastRxBufferSize = rxBufferSize;
            lastTxBufferSize = txBufferSize;
        }

        void Send(uint8_t port, std::span<const std::byte> data) override
        {
            sentPorts.push_back(port);
            sentData.emplace_back(data.begin(), data.end());
        }

        std::size_t Receive(uint8_t port, std::span<std::byte> data) override
        {
            ++receiveCalls;
            lastReceivePort = port;
            const std::size_t remaining =
                receivedData.size() - receivedPosition;
            const std::size_t count = std::min(remaining, data.size());
            for (std::size_t index = 0u; index < count; ++index)
            {
                data[index] = receivedData[receivedPosition + index];
            }
            receivedPosition += count;
            return count;
        }

        void SetReceivedText(std::string_view text)
        {
            receivedData.clear();
            receivedPosition = 0u;
            for (const char character : text)
            {
                receivedData.push_back(static_cast<std::byte>(
                    static_cast<unsigned char>(character)));
            }
        }

        int initializeCalls = 0;
        int receiveCalls = 0;
        uint8_t lastReceivePort = 0;
        std::vector<std::byte> receivedData;
        std::size_t receivedPosition = 0u;
        uint8_t lastPort = 0;
        uint8_t lastTxPin = 0;
        uint8_t lastRxPin = 0;
        uint32_t lastBaudRate = 0;
        uint16_t lastRxBufferSize = 0;
        uint16_t lastTxBufferSize = 0;
        std::vector<uint8_t> sentPorts;
        std::vector<std::vector<std::byte>> sentData;
    };

    class CapturingDiagnosticsRtosQueue final
        : public M81::RtosQueue::IRtosQueue
    {
    public:
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        bool Send(const void* itemToQueue, uint32_t /*msToWait*/) override
        {
            if (itemToQueue == nullptr || !sendResult)
            {
                return false;
            }

            sent.push_back(*static_cast<const Message*>(itemToQueue));
            return true;
        }

        bool Receive(void* item, uint32_t) override
        {
            if (incoming.empty())
            {
                return false;
            }

            *static_cast<Message*>(item) = incoming.front();
            incoming.pop_front();
            return true;
        }

        bool Peek(void* item, uint32_t) override
        {
            if (incoming.empty())
            {
                return false;
            }

            if (item != nullptr)
            {
                *static_cast<Message*>(item) = incoming.front();
            }
            return true;
        }

        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return static_cast<uint32_t>(incoming.size());
        }

        [[nodiscard]] uint32_t SpacesAvailable() const override
        {
            return 0;
        }

        std::deque<Message> sent;
        std::deque<Message> incoming;
        bool sendResult = true;
    };
}

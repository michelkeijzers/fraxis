// @file DiagnosticsManager.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsManager.hpp"
#include "DeviceSettings.hpp"
#include "../M80_Services/UartService/IUartService.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "../M90_Utilities/String/StringUtilities.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <span>

namespace
{
    constexpr uint8_t CRC_POLYNOMIAL = 0x07u;

    constexpr size_t TEXT_CHUNK_SIZE = 64u;

    constexpr size_t MAX_TEXT_LENGTH =
        static_cast<size_t>(
            M30::Diagnostics::DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH) - 1u;

    constexpr size_t MAX_LINE_SIZE = 160u;

    constexpr char HEX_DIGITS[] = "0123456789ABCDEF";

    struct Line
    {
        std::array<char, MAX_LINE_SIZE> buffer{};
        size_t length = 0u;
    };

    void AppendChar(Line& line, char value)
    {
        line.buffer[line.length++] = value;
    }

    void AppendText(Line& line, const char* text)
    {
        if (text == nullptr)
        {
            return;
        }
        while (*text != '\0')
        {
            AppendChar(line, *text);
            ++text;
        }
    }

    void AppendSanitized(Line& line, const char* text, size_t maxLength)
    {
        if (text == nullptr)
        {
            return;
        }
        size_t index = 0u;
        while ((index < maxLength) && (text[index] != '\0'))
        {
            const char value = text[index];
            const bool printable = (value >= 0x20) && (value <= 0x7E);
            AppendChar(line, printable ? value : '.');
            ++index;
        }
    }

    size_t TextLength(const char* text, size_t maxLength)
    {
        if (text == nullptr)
        {
            return 0u;
        }
        size_t length = 0u;
        while ((length < maxLength) && (text[length] != '\0'))
        {
            ++length;
        }
        return length;
    }

    void AppendUnsigned(Line& line, uint64_t value)
    {
        char digits[20];
        size_t count = 0u;
        do
        {
            const uint64_t remainder = value % 10u;
            digits[count++] = static_cast<char>('0' + static_cast<int>(remainder));
            value /= 10u;
        } while (value != 0u);

        while (count > 0u)
        {
            --count;
            AppendChar(line, digits[count]);
        }
    }

    uint8_t ComputeCrc(const Line& line)
    {
        uint8_t crc = 0u;
        for (size_t index = 0u; index < line.length; ++index)
        {
            crc ^= static_cast<uint8_t>(line.buffer[index]);
            for (uint8_t bit = 0u; bit < 8u; ++bit)
            {
                const bool topBitSet = (crc & 0x80u) != 0u;
                crc = static_cast<uint8_t>(crc << 1);
                if (topBitSet)
                {
                    crc = static_cast<uint8_t>(crc ^ CRC_POLYNOMIAL);
                }
            }
        }
        return crc;
    }

    uint64_t ToMilliseconds(std::chrono::microseconds timeStamp)
    {
        const std::chrono::microseconds::rep count = timeStamp.count();
        if (count <= 0)
        {
            return 0u;
        }
        return static_cast<uint64_t>(count) / 1000u;
    }

    const char* GetTaskName(M30::Types::ETaskId taskId)
    {
        using enum M30::Types::ETaskId;
        switch (taskId)
        {
            case System:
                return "SYS";
            case Windows:
                return "WIN";
            case ApplicationsTask:
                return "APP";
            case DiagnosticsTask:
                return "DIAG";
            case I2cTask:
                return "I2C";
            case LedStripsTask:
                return "LED";
            case PassiveBuzzerTask:
                return "BUZ";
            case SevenSegmentsDisplaysTask:
                return "SEG";
            case SpiTask:
                return "SPI";
            case I2sTask:
                return "I2S";
            default:
                return "SYS";
        }
    }

    char GetLevelLetter(M30::Types::ELogLevel logLevel)
    {
        using enum M30::Types::ELogLevel;
        switch (logLevel)
        {
            case Debug:
                return 'D';
            case Info:
                return 'I';
            case Warning:
                return 'W';
            case Error:
                return 'E';
            case Critical:
                return 'C';
            default:
                return 'I';
        }
    }

    const char* GetStateName(M30::Types::EApplicationState state)
    {
        using enum M30::Types::EApplicationState;
        switch (state)
        {
            case Idle:
                return "Idle";
            case Running:
                return "Running";
            case Paused:
                return "Paused";
            default:
                return "Idle";
        }
    }

    void AppendPrefix(
        Line& line,
        char type,
        M30::Types::ETaskId taskId,
        std::chrono::microseconds timeStamp)
    {
        AppendChar(line, '#');
        AppendChar(line, type);
        AppendChar(line, '|');
        AppendText(line, GetTaskName(taskId));
        AppendChar(line, '|');
        AppendUnsigned(line, ToMilliseconds(timeStamp));
        AppendChar(line, '|');
    }

    void SendLine(M80::UartService::IUartService& uart, Line& line)
    {
        const uint8_t crc = ComputeCrc(line);
        AppendChar(line, '*');
        AppendChar(line, HEX_DIGITS[(crc >> 4) & 0x0Fu]);
        AppendChar(line, HEX_DIGITS[crc & 0x0Fu]);
        AppendChar(line, '\n');

        uart.Send(
            M00::DeviceSettings::UART_PC_PORT,
            std::as_bytes(std::span<char>{ line.buffer.data(), line.length }));
    }
}

namespace M00
{
    DiagnosticsManager::DiagnosticsManager(
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities,
        M80::UartService::IUartService& uart)
    :   
        _assert(assert),
        _stringUtilities(stringUtilities),
        _uart(uart)
    {
        // No functionality required.
    }

    void DiagnosticsManager::OnStackData(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp,
        uint32_t freeBytes)
    {
        Line line{};
        AppendPrefix(line, 'K', taskId, timeStamp);
        AppendUnsigned(line, freeBytes);
        SendLine(_uart, line);
    }

    void DiagnosticsManager::OnLogEntry(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp,
        M30::Types::ELogLevel logLevel,
        const char* text)
    {
        _assert.IsNotNullptr(taskId, text, "text");

        const size_t textLength = TextLength(text, MAX_TEXT_LENGTH);
        const size_t firstLength = std::min(TEXT_CHUNK_SIZE, textLength);

        Line line{};
        AppendPrefix(line, 'T', taskId, timeStamp);
        AppendChar(line, GetLevelLetter(logLevel));
        AppendChar(line, '|');
        AppendUnsigned(line, static_cast<uint64_t>(textLength));
        AppendChar(line, '|');
        AppendSanitized(line, text, firstLength);
        SendLine(_uart, line);

        size_t offset = firstLength;
        while (offset < textLength)
        {
            const size_t chunkLength =
                std::min(TEXT_CHUNK_SIZE, textLength - offset);
            line.length = 0U;
            AppendPrefix(line, 'U', taskId, timeStamp);
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            AppendSanitized(line, text + offset, chunkLength);
            SendLine(_uart, line);
            offset += chunkLength;
        }
    }

    void DiagnosticsManager::OnMemoryData(
        M30::Types::ETaskId taskId,
        std::chrono::microseconds timeStamp,
        uint32_t heapFree,
        uint32_t heapMinFree,
        uint32_t largestFreeBlock)
    {
        Line line{};
        AppendPrefix(line, 'M', taskId, timeStamp);
        AppendUnsigned(line, heapFree);
        AppendChar(line, '|');
        AppendUnsigned(line, heapMinFree);
        AppendChar(line, '|');
        AppendUnsigned(line, largestFreeBlock);
        SendLine(_uart, line);
    }

    void DiagnosticsManager::OnQueueData(
        M30::Types::ETaskId taskId,
        std::chrono::microseconds timeStamp,
        const char* queueName,
        uint16_t filled,
        uint16_t capacity,
        uint32_t dropped)
    {
        constexpr size_t MAX_QUEUE_NAME_LENGTH =
            static_cast<size_t>(
                M30::Diagnostics::DiagnosticsQueue::MAX_QUEUE_NAME_LENGTH) - 1u;

        Line line{};
        AppendPrefix(line, 'Q', taskId, timeStamp);
        AppendSanitized(line, queueName, MAX_QUEUE_NAME_LENGTH);
        AppendChar(line, '|');
        AppendUnsigned(line, filled);
        AppendChar(line, '|');
        AppendUnsigned(line, capacity);
        AppendChar(line, '|');
        AppendUnsigned(line, dropped);
        SendLine(_uart, line);
    }

    void DiagnosticsManager::OnApplicationData(
        M30::Types::ETaskId taskId,
        std::chrono::microseconds timeStamp,
        const char* appName,
        M30::Types::EApplicationState state,
        uint32_t timeInStateMs)
    {
        constexpr size_t MAX_APP_NAME_LENGTH =
            static_cast<size_t>(
                M30::Diagnostics::DiagnosticsQueue::MAX_APP_NAME_LENGTH) - 1u;

        Line line{};
        AppendPrefix(line, 'S', taskId, timeStamp);
        AppendSanitized(line, appName, MAX_APP_NAME_LENGTH);
        AppendChar(line, '|');
        AppendText(line, GetStateName(state));
        AppendChar(line, '|');
        AppendUnsigned(line, timeInStateMs);
        SendLine(_uart, line);
    }

    void DiagnosticsManager::OnInfo(
        M30::Types::ETaskId taskId,
        std::chrono::microseconds timeStamp,
        const char* key,
        const char* value)
    {
        constexpr size_t MAX_KEY_LENGTH =
            static_cast<size_t>(
                M30::Diagnostics::DiagnosticsQueue::MAX_INFO_KEY_LENGTH) - 1u;
        constexpr size_t MAX_VALUE_LENGTH =
            static_cast<size_t>(
                M30::Diagnostics::DiagnosticsQueue::MAX_INFO_VALUE_LENGTH) - 1u;

        Line line{};
        AppendPrefix(line, 'Y', taskId, timeStamp);
        AppendSanitized(line, key, MAX_KEY_LENGTH);
        AppendChar(line, '=');
        AppendSanitized(line, value, MAX_VALUE_LENGTH);
        SendLine(_uart, line);
    }
}

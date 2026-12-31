// @file DiagnosticsManagerTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M00_System/DeviceSettings.hpp"
#include "M00_System/DiagnosticsManager.hpp"

#include <chrono>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

namespace
{
    using M00::DiagnosticsManager;

    std::string LineToString(const std::vector<std::byte>& data)
    {
        std::string result(data.size(), '\0');
        if (!data.empty())
        {
            std::memcpy(result.data(), data.data(), data.size());
        }
        return result;
    }

    uint8_t ComputeCrc(std::string_view body)
    {
        uint8_t crc = 0;
        for (const char value : body)
        {
            crc ^= static_cast<uint8_t>(value);
            for (uint8_t bit = 0; bit < 8u; ++bit)
            {
                const bool topBitSet = (crc & 0x80u) != 0u;
                crc = static_cast<uint8_t>(crc << 1);
                if (topBitSet)
                {
                    crc = static_cast<uint8_t>(crc ^ 0x07u);
                }
            }
        }
        return crc;
    }

    std::string ExpectedLine(std::string_view body)
    {
        static constexpr char HEX_DIGITS[] = "0123456789ABCDEF";
        const uint8_t crc = ComputeCrc(body);
        std::string line(body);
        line += '*';
        line += HEX_DIGITS[(crc >> 4) & 0x0Fu];
        line += HEX_DIGITS[crc & 0x0Fu];
        line += '\n';
        return line;
    }

    std::string MakeText(size_t length)
    {
        std::string text;
        text.reserve(length);
        for (size_t index = 0; index < length; ++index)
        {
            const int letter = 'A' + static_cast<int>(index % 26u);
            text.push_back(static_cast<char>(letter));
        }
        return text;
    }

    TEST(M00DiagnosticsManager, OnLogEntrySendsTextLineForShortText)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);
        const char* text = "Diagnostics entry";

        manager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Error,
            text);

        CHECK_EQ(assertMock.failCalls, 0);
        CHECK_EQ(assertMock.isNotNullptrCalls, 1);
        CHECK(assertMock.lastPointer == text);
        CHECK(assertMock.lastVariableName == "text");
        CHECK_EQ(uart.sentData.size(), 1u);
        CHECK_EQ(uart.sentPorts.size(), 1u);
        CHECK_EQ(uart.sentPorts[0], M00::DeviceSettings::UART_PC_PORT);
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#T|DIAG|1234|E|17|Diagnostics entry"));
    }

    TEST(M00DiagnosticsManager, OnLogEntrySendsTextLineForTextOf64Characters)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);
        const std::string text = MakeText(64u);

        manager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Warning,
            text.c_str());

        CHECK_EQ(uart.sentData.size(), 1u);
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#T|DIAG|1234|W|64|" + text));
    }

    TEST(M00DiagnosticsManager, OnLogEntrySplitsLongTextIntoTextAndContinuedLines)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);
        const std::string text = MakeText(130u);

        manager.OnLogEntry(
            M30::Types::ETaskId::I2cTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Warning,
            text.c_str());

        CHECK_EQ(uart.sentData.size(), 3u);
        CHECK_EQ(uart.sentPorts.size(), 3u);
        for (const uint8_t port : uart.sentPorts)
        {
            CHECK_EQ(port, M00::DeviceSettings::UART_PC_PORT);
        }
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#T|I2C|1234|W|130|" + text.substr(0u, 64u)));
        CHECK(LineToString(uart.sentData[1]) ==
            ExpectedLine("#U|I2C|1234|" + text.substr(64u, 64u)));
        CHECK(LineToString(uart.sentData[2]) ==
            ExpectedLine("#U|I2C|1234|" + text.substr(128u, 2u)));
    }

    TEST(M00DiagnosticsManager, OnLogEntrySplitsTextOf128CharactersWithoutEmptyLine)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);
        const std::string text = MakeText(128u);

        manager.OnLogEntry(
            M30::Types::ETaskId::SpiTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Info,
            text.c_str());

        CHECK_EQ(uart.sentData.size(), 2u);
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#T|SPI|1234|I|128|" + text.substr(0u, 64u)));
        CHECK(LineToString(uart.sentData[1]) ==
            ExpectedLine("#U|SPI|1234|" + text.substr(64u, 64u)));
    }

    TEST(M00DiagnosticsManager, OnLogEntryReplacesNonPrintableCharactersWithDots)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);
        const std::string text = "A\nB\tC";

        manager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Info,
            text.c_str());

        CHECK_EQ(uart.sentData.size(), 1u);
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#T|DIAG|1234|I|5|A.B.C"));
    }

    TEST(M00DiagnosticsManager, OnStackDataSendsStackDataLine)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);

        manager.OnStackData(
            M30::Types::ETaskId::I2cTask,
            std::chrono::microseconds{ 1'234'000 },
            1536);

        CHECK_EQ(assertMock.failCalls, 0);
        CHECK_EQ(assertMock.isNotNullptrCalls, 0);
        CHECK_EQ(uart.sentData.size(), 1u);
        CHECK_EQ(uart.sentPorts[0], M00::DeviceSettings::UART_PC_PORT);
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#K|I2C|1234|1536"));
    }

    TEST(M00DiagnosticsManager, OnMemoryDataSendsMemoryDataLine)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);

        manager.OnMemoryData(
            M30::Types::ETaskId::System,
            std::chrono::microseconds{ 1'234'000 },
            123456,
            98765,
            65536);

        CHECK_EQ(uart.sentData.size(), 1u);
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#M|SYS|1234|123456|98765|65536"));
    }

    TEST(M00DiagnosticsManager, OnQueueDataSendsQueueDataLine)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);

        manager.OnQueueData(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 1'234'000 },
            "DIAG",
            3,
            64,
            0);

        CHECK_EQ(uart.sentData.size(), 1u);
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#Q|DIAG|1234|DIAG|3|64|0"));
    }

    TEST(M00DiagnosticsManager, OnApplicationDataSendsApplicationStatusLine)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);

        manager.OnApplicationData(
            M30::Types::ETaskId::ApplicationsTask,
            std::chrono::microseconds{ 1'234'000 },
            "Pong",
            M30::Types::EApplicationState::Running,
            5600);

        CHECK_EQ(uart.sentData.size(), 1u);
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#S|APP|1234|Pong|Running|5600"));
    }

    TEST(M00DiagnosticsManager, OnInfoSendsInfoLines)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager(assertMock, stringUtilities, uart);

        manager.OnInfo(
            M30::Types::ETaskId::System,
            std::chrono::microseconds{ 0 },
            "chip",
            "ESP32-S3");
        manager.OnInfo(
            M30::Types::ETaskId::I2cTask,
            std::chrono::microseconds{ 0 },
            "priority",
            "3");

        CHECK_EQ(uart.sentData.size(), 2u);
        CHECK(LineToString(uart.sentData[0]) ==
            ExpectedLine("#Y|SYS|0|chip=ESP32-S3"));
        CHECK(LineToString(uart.sentData[1]) ==
            ExpectedLine("#Y|I2C|0|priority=3"));
    }
}

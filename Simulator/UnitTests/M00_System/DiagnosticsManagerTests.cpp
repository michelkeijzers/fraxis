// @file DiagnosticsManagerTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>
#include "../../../main/M00_System/DeviceSettings.hpp"
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "M00TestDoubles.hpp"

namespace M00::DiagnosticsManagerTests
{
    namespace
    {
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
                for (uint8_t bit = 0; bit < 8U; ++bit)
                {
                    const bool topBitSet = (crc & 0x80U) != 0U;
                    crc = static_cast<uint8_t>(crc << 1);
                    if (topBitSet)
                    {
                        crc = static_cast<uint8_t>(crc ^ 0x07U);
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
            line += HEX_DIGITS[(crc >> 4) & 0x0FU];
            line += HEX_DIGITS[crc & 0x0FU];
            line += '\n';
            return line;
        }

        std::string MakeText(size_t length)
        {
            std::string text;
            text.reserve(length);
            for (size_t index = 0; index < length; ++index)
            {
                const int letter = 'A' + static_cast<int>(index % 26U);
                text.push_back(static_cast<char>(letter));
            }
            return text;
        }
    }

    TEST(DiagnosticsManagerTest, OnLogEntrySendsTextLineForShortText)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);
        const char* text = "Diagnostics entry";

        manager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Error,
            text);

        EXPECT_EQ(assertion.failCalls, 0);
        EXPECT_EQ(assertion.isNotNullptrCalls, 1);
        EXPECT_EQ(assertion.lastPointer, static_cast<const void*>(text));
        EXPECT_EQ(assertion.lastVariableName, "text");
        ASSERT_EQ(uart.sentData.size(), 1U);
        ASSERT_EQ(uart.sentPorts.size(), 1U);
        EXPECT_EQ(uart.sentPorts[0], DeviceSettings::UART_PC_PORT);
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#T|DIAG|1234|E|17|Diagnostics entry"));
    }

    TEST(DiagnosticsManagerTest, OnLogEntrySendsTextLineForTextOf64Characters)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);
        const std::string text = MakeText(64U);

        manager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Warning,
            text.c_str());

        ASSERT_EQ(uart.sentData.size(), 1U);
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#T|DIAG|1234|W|64|" + text));
    }

    TEST(DiagnosticsManagerTest, OnLogEntrySplitsLongTextIntoTextAndContinuedLines)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);
        const std::string text = MakeText(130U);

        manager.OnLogEntry(
            M30::Types::ETaskId::I2cTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Warning,
            text.c_str());

        ASSERT_EQ(uart.sentData.size(), 3U);
        ASSERT_EQ(uart.sentPorts.size(), 3U);
        for (const uint8_t port : uart.sentPorts)
        {
            EXPECT_EQ(port, DeviceSettings::UART_PC_PORT);
        }
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#T|I2C|1234|W|130|" + text.substr(0U, 64U)));
        EXPECT_EQ(
            LineToString(uart.sentData[1]),
            ExpectedLine("#U|I2C|1234|" + text.substr(64U, 64U)));
        EXPECT_EQ(
            LineToString(uart.sentData[2]),
            ExpectedLine("#U|I2C|1234|" + text.substr(128U, 2U)));
    }

    TEST(DiagnosticsManagerTest, OnLogEntrySplitsTextOf128CharactersWithoutEmptyLine)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);
        const std::string text = MakeText(128U);

        manager.OnLogEntry(
            M30::Types::ETaskId::SpiTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Info,
            text.c_str());

        ASSERT_EQ(uart.sentData.size(), 2U);
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#T|SPI|1234|I|128|" + text.substr(0U, 64U)));
        EXPECT_EQ(
            LineToString(uart.sentData[1]),
            ExpectedLine("#U|SPI|1234|" + text.substr(64U, 64U)));
    }

    TEST(DiagnosticsManagerTest, OnLogEntryReplacesNonPrintableCharactersWithDots)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);
        const std::string text = "A\nB\tC";

        manager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 1'234'000 },
            M30::Types::ELogLevel::Info,
            text.c_str());

        ASSERT_EQ(uart.sentData.size(), 1U);
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#T|DIAG|1234|I|5|A.B.C"));
    }

    TEST(DiagnosticsManagerTest, OnStackDataSendsStackDataLine)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);

        manager.OnStackData(
            M30::Types::ETaskId::I2cTask,
            std::chrono::microseconds{ 1'234'000 },
            1536);

        EXPECT_EQ(assertion.failCalls, 0);
        EXPECT_EQ(assertion.isNotNullptrCalls, 0);
        ASSERT_EQ(uart.sentData.size(), 1U);
        EXPECT_EQ(uart.sentPorts[0], DeviceSettings::UART_PC_PORT);
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#K|I2C|1234|1536"));
    }

    TEST(DiagnosticsManagerTest, OnMemoryDataSendsMemoryDataLine)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);

        manager.OnMemoryData(
            M30::Types::ETaskId::System,
            std::chrono::microseconds{ 1'234'000 },
            123456,
            98765,
            65536);

        ASSERT_EQ(uart.sentData.size(), 1U);
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#M|SYS|1234|123456|98765|65536"));
    }

    TEST(DiagnosticsManagerTest, OnQueueDataSendsQueueDataLine)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);

        manager.OnQueueData(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 1'234'000 },
            "DIAG",
            3,
            64,
            0);

        ASSERT_EQ(uart.sentData.size(), 1U);
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#Q|DIAG|1234|DIAG|3|64|0"));
    }

    TEST(DiagnosticsManagerTest, OnApplicationDataSendsApplicationStatusLine)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);

        manager.OnApplicationData(
            M30::Types::ETaskId::ApplicationsTask,
            std::chrono::microseconds{ 1'234'000 },
            "Pong",
            M30::Types::EApplicationState::Running,
            5600);

        ASSERT_EQ(uart.sentData.size(), 1U);
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#S|APP|1234|Pong|Running|5600"));
    }

    TEST(DiagnosticsManagerTest, OnInfoSendsInfoLines)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        UnitTests::RecordingUartService uart;
        DiagnosticsManager manager(assertion, strings, uart);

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

        ASSERT_EQ(uart.sentData.size(), 2U);
        EXPECT_EQ(
            LineToString(uart.sentData[0]),
            ExpectedLine("#Y|SYS|0|chip=ESP32-S3"));
        EXPECT_EQ(
            LineToString(uart.sentData[1]),
            ExpectedLine("#Y|I2C|0|priority=3"));
    }
}

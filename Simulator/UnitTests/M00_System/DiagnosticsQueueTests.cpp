// @file DiagnosticsQueueTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <algorithm>
#include <chrono>
#include <cstring>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "../../../main/M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "../../../main/M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../../main/M00_System/WatchDog.hpp"
#include "../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../M90_Utilities/TestDoubles.hpp"
#include "M00TestDoubles.hpp"

namespace M00::DiagnosticsQueueTests
{
    using std::chrono::microseconds;
    using Message = M30::Diagnostics::DiagnosticsQueue::Message;
    using ETaskId = M30::Types::ETaskId;
    using ELogLevel = M30::Types::ELogLevel;

    namespace
    {
        struct DiagnosticsQueueFixture
        {
            UnitTests::CapturingDiagnosticsRtosQueue rtosQueue;
            M30::Diagnostics::DiagnosticsQueue queue{ rtosQueue };
            UnitTests::RecordingAssert assertion;
            M90::UnitTests::TestLog log;
            UnitTests::RecordingStringUtilities strings{ assertion };
            Queues::DiagnosticsQueueWriter writer{
                queue, assertion, log, strings };
            UnitTests::TestTimeUtilities time;
            UnitTests::RecordingUartService uart;
            M00::DiagnosticsManager manager{ assertion, strings, uart };
            M00::WatchDog watchDog{ manager, writer, time, assertion };
            Queues::DiagnosticsQueueReader reader{
                queue, watchDog, manager, assertion, log, strings };
        };

        std::string LineToString(const std::vector<std::byte>& data)
        {
            std::string result(data.size(), '\0');
            if (!data.empty())
            {
                std::memcpy(result.data(), data.data(), data.size());
            }
            return result;
        }

        std::vector<std::string> SentLogTexts(
            const UnitTests::RecordingUartService& uart)
        {
            std::vector<std::string> texts;
            for (const std::vector<std::byte>& data : uart.sentData)
            {
                const std::string line = LineToString(data);
                if (line.rfind("#T|", 0) != 0)
                {
                    continue;
                }
                bool valid = true;
                size_t position = 0u;
                for (int field = 0; field < 5; ++field)
                {
                    const size_t separator = line.find('|', position);
                    if (separator == std::string::npos)
                    {
                        valid = false;
                        break;
                    }
                    position = separator + 1u;
                }
                if (!valid || (line.size() < position + 4u))
                {
                    continue;
                }
                texts.push_back(
                    line.substr(position, line.size() - position - 4u));
            }
            return texts;
        }

        Message MakeLogEntryMessage(
            ETaskId taskId,
            microseconds timeStamp,
            ELogLevel logLevel,
            const std::string& text)
        {
            Message message{};
            message.type = Message::EType::LogEntry;
            message.logEntry.header.taskId = taskId;
            message.logEntry.header.timeStamp = timeStamp;
            message.logEntry.logLevel = logLevel;
            std::copy(text.begin(), text.end(), message.logEntry.text.begin());
            message.logEntry.text[text.size()] = '\0';
            return message;
        }
    }

    TEST(DiagnosticsQueueWriterTest, SendHeartBeatSendsHeartBeatMessage)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendHeartBeat(ETaskId::I2cTask, microseconds{ 1'234 });

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::HeartBeat);
        EXPECT_EQ(message.heartBeat.header.taskId, ETaskId::I2cTask);
        EXPECT_EQ(message.heartBeat.header.timeStamp, microseconds{ 1'234 });
    }

    TEST(DiagnosticsQueueWriterTest, SendStackDataSendsStackDataMessage)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendStackData(ETaskId::SpiTask, microseconds{ 2'345 }, 4096);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::StackData);
        EXPECT_EQ(message.stackData.header.taskId, ETaskId::SpiTask);
        EXPECT_EQ(message.stackData.header.timeStamp, microseconds{ 2'345 });
        EXPECT_EQ(message.stackData.freeBytes, 4096U);
    }

    TEST(DiagnosticsQueueWriterTest, SendLogEntryCopiesShortText)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendLogEntry(
            ETaskId::DiagnosticsTask, microseconds{ 3'456 },
            ELogLevel::Warning, "hello");

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::LogEntry);
        EXPECT_EQ(message.logEntry.header.taskId, ETaskId::DiagnosticsTask);
        EXPECT_EQ(message.logEntry.header.timeStamp, microseconds{ 3'456 });
        EXPECT_EQ(message.logEntry.logLevel, ELogLevel::Warning);
        EXPECT_EQ(fixture.strings.copyToBufferCalls, 1);
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedTexts[0], "hello");
        ASSERT_EQ(fixture.strings.copiedBufferSizes.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedBufferSizes[0], 255U);
        EXPECT_EQ(fixture.assertion.isTrueCalls, 1);
        EXPECT_TRUE(fixture.assertion.lastIsTrueCondition);
        EXPECT_EQ(message.logEntry.text[0], 'h');
        EXPECT_EQ(message.logEntry.text[4], 'o');
        EXPECT_EQ(message.logEntry.text[5], '\0');
        EXPECT_EQ(message.logEntry.text[254], '\0');
    }

    TEST(DiagnosticsQueueWriterTest, SendLogEntryCopiesTextOfMaximumLength)
    {
        DiagnosticsQueueFixture fixture;
        const std::string maxText(254, 'a');

        fixture.writer.SendLogEntry(
            ETaskId::DiagnosticsTask, microseconds{ 4'000 },
            ELogLevel::Info, maxText);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::LogEntry);
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedTexts[0].size(), 254U);
        EXPECT_EQ(fixture.strings.copiedTexts[0], maxText);
        ASSERT_EQ(fixture.strings.copiedBufferSizes.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedBufferSizes[0], 255U);
        EXPECT_EQ(fixture.assertion.isTrueCalls, 1);
        EXPECT_TRUE(fixture.assertion.lastIsTrueCondition);
        EXPECT_EQ(message.logEntry.text[0], 'a');
        EXPECT_EQ(message.logEntry.text[253], 'a');
        EXPECT_EQ(message.logEntry.text[254], '\0');
        EXPECT_EQ(fixture.assertion.failCalls, 0);
    }

    TEST(DiagnosticsQueueWriterTest, SendLogEntryTruncatesLongText)
    {
        DiagnosticsQueueFixture fixture;
        const std::string longText(300, 'x');

        fixture.writer.SendLogEntry(
            ETaskId::SpiTask, microseconds{ 4'567 }, ELogLevel::Error, longText);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::LogEntry);
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedTexts[0].size(), 254U);
        EXPECT_EQ(fixture.strings.copiedTexts[0], std::string(254, 'x'));
        ASSERT_EQ(fixture.strings.copiedBufferSizes.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedBufferSizes[0], 255U);
        EXPECT_EQ(fixture.assertion.isTrueCalls, 1);
        EXPECT_TRUE(fixture.assertion.lastIsTrueCondition);
        EXPECT_EQ(message.logEntry.text[0], 'x');
        EXPECT_EQ(message.logEntry.text[253], 'x');
        EXPECT_EQ(message.logEntry.text[254], '\0');
        EXPECT_EQ(fixture.assertion.failCalls, 0);
    }

    TEST(DiagnosticsQueueWriterTest, SendMemoryDataSendsMemoryDataMessage)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendMemoryData(
            ETaskId::System, microseconds{ 2'345 }, 1000, 900, 500);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::MemoryData);
        EXPECT_EQ(message.memoryData.header.taskId, ETaskId::System);
        EXPECT_EQ(message.memoryData.header.timeStamp, microseconds{ 2'345 });
        EXPECT_EQ(message.memoryData.heapFree, 1000U);
        EXPECT_EQ(message.memoryData.heapMinFree, 900U);
        EXPECT_EQ(message.memoryData.largestFreeBlock, 500U);
    }

    TEST(DiagnosticsQueueWriterTest, SendQueueDataCopiesQueueNameAndTruncates)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendQueueData(
            ETaskId::DiagnosticsTask, microseconds{ 1'000 },
            "DIAGNOSTICS", 3, 64, 2);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::QueueData);
        EXPECT_EQ(message.queueData.header.taskId, ETaskId::DiagnosticsTask);
        EXPECT_EQ(message.queueData.header.timeStamp, microseconds{ 1'000 });
        EXPECT_EQ(static_cast<int>(message.queueData.filled), 3);
        EXPECT_EQ(static_cast<int>(message.queueData.capacity), 64);
        EXPECT_EQ(message.queueData.dropped, 2U);
        EXPECT_EQ(std::string_view(message.queueData.queueName.data()), "DIAG");
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedTexts[0], "DIAG");
        EXPECT_EQ(fixture.assertion.failCalls, 0);
    }

    TEST(DiagnosticsQueueWriterTest, SendApplicationDataCopiesAppName)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendApplicationData(
            ETaskId::ApplicationsTask, microseconds{ 1'000 },
            "Pong", M30::Types::EApplicationState::Running, 5600);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::ApplicationData);
        EXPECT_EQ(message.applicationData.header.taskId, ETaskId::ApplicationsTask);
        EXPECT_EQ(message.applicationData.header.timeStamp, microseconds{ 1'000 });
        EXPECT_EQ(std::string_view(message.applicationData.appName.data()), "Pong");
        EXPECT_EQ(message.applicationData.timeInStateMs, 5600U);
        EXPECT_EQ(message.applicationData.state,
            M30::Types::EApplicationState::Running);
        EXPECT_EQ(fixture.assertion.failCalls, 0);
    }

    TEST(DiagnosticsQueueWriterTest, SendInfoCopiesKeyAndValueAtMaximumLength)
    {
        DiagnosticsQueueFixture fixture;
        const std::string key15(15, 'k');
        const std::string value64(64, 'v');

        fixture.writer.SendInfo(
            ETaskId::System, microseconds{ 0 }, key15, value64);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::Info);
        EXPECT_EQ(message.info.header.taskId, ETaskId::System);
        EXPECT_EQ(message.info.header.timeStamp, microseconds{ 0 });
        EXPECT_EQ(std::string_view(message.info.key.data()), key15);
        EXPECT_EQ(std::string_view(message.info.value.data()), value64);
        EXPECT_EQ(fixture.assertion.failCalls, 0);
    }

    TEST(DiagnosticsQueueWriterTest, SendInfoReportsErrorForLongKeyOrValue)
    {
        {
            DiagnosticsQueueFixture fixture;
            EXPECT_THROW(
                fixture.writer.SendInfo(
                    ETaskId::System, microseconds{ 0 },
                    std::string(16, 'k'), "value"),
                std::runtime_error);
            EXPECT_EQ(fixture.assertion.failCalls, 1);
            EXPECT_EQ(fixture.assertion.lastFailMessage,
                "Info key too long (max 15)");
            EXPECT_TRUE(fixture.rtosQueue.sent.empty());
        }
        {
            DiagnosticsQueueFixture fixture;
            EXPECT_THROW(
                fixture.writer.SendInfo(
                    ETaskId::System, microseconds{ 0 },
                    "key", std::string(65, 'v')),
                std::runtime_error);
            EXPECT_EQ(fixture.assertion.failCalls, 1);
            EXPECT_EQ(fixture.assertion.lastFailMessage,
                "Info value too long (max 64)");
            EXPECT_TRUE(fixture.rtosQueue.sent.empty());
        }
    }

    TEST(DiagnosticsQueueWriterTest, CountsDroppedMessagesWhenQueueIsFull)
    {
        DiagnosticsQueueFixture fixture;
        fixture.rtosQueue.sendResult = false;

        fixture.writer.SendHeartBeat(ETaskId::I2cTask, microseconds{ 1'000 });
        fixture.writer.SendStackData(ETaskId::SpiTask, microseconds{ 2'000 }, 2048);
        fixture.writer.SendLogEntry(
            ETaskId::DiagnosticsTask, microseconds{ 3'000 },
            ELogLevel::Warning, "dropped");

        EXPECT_TRUE(fixture.rtosQueue.sent.empty());
        EXPECT_EQ(fixture.writer.GetDroppedMessageCount(), 3U);
    }

    TEST(DiagnosticsQueueReaderTest, HandleMessageReturnsFalseWhenQueueIsEmpty)
    {
        DiagnosticsQueueFixture fixture;

        EXPECT_FALSE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.rtosQueue.sent.size(), 0U);
        EXPECT_EQ(fixture.assertion.failCalls, 0);
    }

    TEST(DiagnosticsQueueReaderTest, HandleMessageForwardsLogEntryToDiagnosticsManager)
    {
        DiagnosticsQueueFixture fixture;
        fixture.rtosQueue.incoming.push_back(MakeLogEntryMessage(
            ETaskId::DiagnosticsTask, microseconds{ 5'678 },
            ELogLevel::Info, "Reader log"));

        EXPECT_TRUE(fixture.reader.HandleMessage());

        EXPECT_EQ(fixture.assertion.isNotNullptrCalls, 1);
        EXPECT_EQ(fixture.assertion.lastVariableName, "text");
        EXPECT_EQ(fixture.assertion.failCalls, 0);
        EXPECT_EQ(fixture.strings.copyToBufferCalls, 0);
        ASSERT_EQ(fixture.uart.sentData.size(), 1U);
        const std::vector<std::string> texts = SentLogTexts(fixture.uart);
        ASSERT_EQ(texts.size(), 1U);
        EXPECT_EQ(texts[0], "Reader log");
    }

    TEST(DiagnosticsQueueReaderTest, HandleMessageForwardsStackDataWithoutAssertions)
    {
        DiagnosticsQueueFixture fixture;
        Message message{};
        message.type = Message::EType::StackData;
        message.stackData.header.taskId = ETaskId::I2cTask;
        message.stackData.header.timeStamp = microseconds{ 6'789 };
        message.stackData.freeBytes = 2048;
        fixture.rtosQueue.incoming.push_back(message);

        EXPECT_TRUE(fixture.reader.HandleMessage());

        EXPECT_EQ(fixture.assertion.isNotNullptrCalls, 0);
        EXPECT_EQ(fixture.assertion.failCalls, 0);
        EXPECT_EQ(fixture.strings.copyToBufferCalls, 0);
        ASSERT_EQ(fixture.uart.sentData.size(), 1U);
        EXPECT_EQ(LineToString(fixture.uart.sentData[0]).rfind(
            "#K|I2C|6|2048*", 0), 0U);
    }

    TEST(DiagnosticsQueueReaderTest, HandleMessageForwardsMemoryQueueApplicationAndInfoMessages)
    {
        DiagnosticsQueueFixture fixture;

        {
            Message message{};
            message.type = Message::EType::MemoryData;
            message.memoryData.header.taskId = ETaskId::System;
            message.memoryData.header.timeStamp = microseconds{ 5'000'000 };
            message.memoryData.heapFree = 100;
            message.memoryData.heapMinFree = 90;
            message.memoryData.largestFreeBlock = 50;
            fixture.rtosQueue.incoming.push_back(message);
        }
        {
            Message message{};
            message.type = Message::EType::QueueData;
            message.queueData.header.taskId = ETaskId::DiagnosticsTask;
            message.queueData.header.timeStamp = microseconds{ 5'000'000 };
            std::copy_n("DIAG", 5, message.queueData.queueName.begin());
            message.queueData.filled = 2;
            message.queueData.capacity = 64;
            message.queueData.dropped = 1;
            fixture.rtosQueue.incoming.push_back(message);
        }
        {
            Message message{};
            message.type = Message::EType::ApplicationData;
            message.applicationData.header.taskId = ETaskId::ApplicationsTask;
            message.applicationData.header.timeStamp = microseconds{ 5'000'000 };
            std::copy_n("Pong", 5, message.applicationData.appName.begin());
            message.applicationData.timeInStateMs = 250;
            message.applicationData.state =
                M30::Types::EApplicationState::Running;
            fixture.rtosQueue.incoming.push_back(message);
        }
        {
            Message message{};
            message.type = Message::EType::Info;
            message.info.header.taskId = ETaskId::System;
            message.info.header.timeStamp = microseconds{ 0 };
            std::copy_n("chip", 5, message.info.key.begin());
            std::copy_n("ESP32-S3", 9, message.info.value.begin());
            fixture.rtosQueue.incoming.push_back(message);
        }

        for (int index = 0; index < 4; ++index)
        {
            EXPECT_TRUE(fixture.reader.HandleMessage());
        }

        EXPECT_EQ(fixture.assertion.failCalls, 0);
        ASSERT_EQ(fixture.uart.sentData.size(), 4U);
        EXPECT_EQ(LineToString(fixture.uart.sentData[0]).rfind(
            "#M|SYS|5000|100|90|50*", 0), 0U);
        EXPECT_EQ(LineToString(fixture.uart.sentData[1]).rfind(
            "#Q|DIAG|5000|DIAG|2|64|1*", 0), 0U);
        EXPECT_EQ(LineToString(fixture.uart.sentData[2]).rfind(
            "#S|APP|5000|Pong|Running|250*", 0), 0U);
        EXPECT_EQ(LineToString(fixture.uart.sentData[3]).rfind(
            "#Y|SYS|0|chip=ESP32-S3*", 0), 0U);
    }

    TEST(DiagnosticsQueueReaderTest, HandleHeartBeatUpdatesWatchDog)
    {
        DiagnosticsQueueFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };
        Message message{};
        message.type = Message::EType::HeartBeat;
        message.heartBeat.header.taskId = ETaskId::ApplicationsTask;
        message.heartBeat.header.timeStamp = microseconds{ 1'000'000 };
        fixture.rtosQueue.incoming.push_back(message);

        EXPECT_TRUE(fixture.reader.HandleMessage());

        fixture.time.now = microseconds{ 2'000'000 };
        fixture.watchDog.CheckTimeouts();
        std::vector<std::string> texts = SentLogTexts(fixture.uart);
        ASSERT_EQ(texts.size(), 6U);
        for (const std::string& text : texts)
        {
            EXPECT_NE(text, "ApplicationsTask heartbeat timeout");
        }

        fixture.time.now = microseconds{ 2'000'001 };
        fixture.watchDog.CheckTimeouts();
        texts = SentLogTexts(fixture.uart);
        ASSERT_EQ(texts.size(), 7U);
        EXPECT_EQ(texts.back(), "ApplicationsTask heartbeat timeout");
    }

    TEST(DiagnosticsQueueReaderTest, HandleUnknownMessageTypeFails)
    {
        DiagnosticsQueueFixture fixture;
        Message message{};
        message.type = static_cast<Message::EType>(99);
        fixture.rtosQueue.incoming.push_back(message);

        EXPECT_THROW(fixture.reader.HandleMessage(), std::runtime_error);
        EXPECT_EQ(fixture.assertion.failCalls, 1);
        EXPECT_EQ(fixture.assertion.lastFailMessage, "Unknown message type");
    }
}

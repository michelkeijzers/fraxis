// @file DiagnosticsQueueTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M00TestDoubles.hpp"
#include "M00_System/DiagnosticsManager.hpp"
#include "M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "M00_System/WatchDog.hpp"
#include "M30_Messages/Diagnostics/DiagnosticsQueue.hpp"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace
{
    using std::chrono::microseconds;
    using Message = M30::Diagnostics::DiagnosticsQueue::Message;
    using ETaskId = M30::Types::ETaskId;
    using ELogLevel = M30::Types::ELogLevel;

    struct DiagnosticsQueueFixture
    {
        ut::CapturingDiagnosticsRtosQueue rtosQueue;
        M30::Diagnostics::DiagnosticsQueue queue{ rtosQueue };
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;
        M00::Queues::DiagnosticsQueueWriter writer{
            queue, assertMock, logMock, stringUtilities };
        ut::MockTimeUtilities time;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager{ assertMock, stringUtilities, uart };
        M00::WatchDog watchDog{ manager, writer, time, assertMock };
        M00::Queues::DiagnosticsQueueReader reader{
            queue, watchDog, manager, assertMock, logMock, stringUtilities };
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

    std::vector<std::string> SentLogTexts(const ut::MockUartService& uart)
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
            texts.push_back(line.substr(position, line.size() - position - 4u));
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

    TEST(M00DiagnosticsQueueWriter, SendHeartBeatSendsHeartBeatMessage)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendHeartBeat(ETaskId::I2cTask, microseconds{ 1'234 });

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::HeartBeat);
        CHECK(message.heartBeat.header.taskId == ETaskId::I2cTask);
        CHECK(message.heartBeat.header.timeStamp == microseconds{ 1'234 });
    }

    TEST(M00DiagnosticsQueueWriter, SendStackDataSendsStackDataMessage)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendStackData(ETaskId::SpiTask, microseconds{ 2'345 }, 4096);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::StackData);
        CHECK(message.stackData.header.taskId == ETaskId::SpiTask);
        CHECK(message.stackData.header.timeStamp == microseconds{ 2'345 });
        CHECK_EQ(message.stackData.freeBytes, 4096u);
    }

    TEST(M00DiagnosticsQueueWriter, SendLogEntryCopiesShortText)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendLogEntry(
            ETaskId::DiagnosticsTask, microseconds{ 3'456 },
            ELogLevel::Warning, "hello");

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::LogEntry);
        CHECK(message.logEntry.header.taskId == ETaskId::DiagnosticsTask);
        CHECK(message.logEntry.header.timeStamp == microseconds{ 3'456 });
        CHECK(message.logEntry.logLevel == ELogLevel::Warning);
        CHECK_EQ(fixture.stringUtilities.copyToBufferCalls, 1);
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 1u);
        CHECK(fixture.stringUtilities.copiedTexts[0] == "hello");
        CHECK_EQ(fixture.stringUtilities.copiedBufferSizes[0], 255u);
        CHECK(fixture.stringUtilities.GetMockAssert()._lastCondition);
        CHECK(message.logEntry.text[0] == 'h');
        CHECK(message.logEntry.text[4] == 'o');
        CHECK(message.logEntry.text[5] == '\0');
        CHECK(message.logEntry.text[254] == '\0');
    }

    TEST(M00DiagnosticsQueueWriter, SendLogEntryCopiesTextOfMaximumLength)
    {
        DiagnosticsQueueFixture fixture;
        const std::string maxText(254, 'a');

        fixture.writer.SendLogEntry(
            ETaskId::DiagnosticsTask, microseconds{ 4'000 },
            ELogLevel::Info, maxText);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::LogEntry);
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 1u);
        CHECK_EQ(fixture.stringUtilities.copiedTexts[0].size(), 254u);
        CHECK(fixture.stringUtilities.copiedTexts[0] == maxText);
        CHECK_EQ(fixture.stringUtilities.copiedBufferSizes[0], 255u);
        CHECK(fixture.stringUtilities.GetMockAssert()._lastCondition);
        CHECK(message.logEntry.text[0] == 'a');
        CHECK(message.logEntry.text[253] == 'a');
        CHECK(message.logEntry.text[254] == '\0');
        CHECK_EQ(fixture.assertMock.failCalls, 0);
    }

    TEST(M00DiagnosticsQueueWriter, SendLogEntryTruncatesLongText)
    {
        DiagnosticsQueueFixture fixture;
        const std::string longText(300, 'x');

        fixture.writer.SendLogEntry(
            ETaskId::SpiTask, microseconds{ 4'567 }, ELogLevel::Error, longText);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::LogEntry);
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 1u);
        CHECK_EQ(fixture.stringUtilities.copiedTexts[0].size(), 254u);
        CHECK(fixture.stringUtilities.copiedTexts[0] == std::string(254, 'x'));
        CHECK_EQ(fixture.stringUtilities.copiedBufferSizes[0], 255u);
        CHECK(fixture.stringUtilities.GetMockAssert()._lastCondition);
        CHECK(message.logEntry.text[0] == 'x');
        CHECK(message.logEntry.text[253] == 'x');
        CHECK(message.logEntry.text[254] == '\0');
        CHECK_EQ(fixture.assertMock.failCalls, 0);
    }

    TEST(M00DiagnosticsQueueWriter, SendMemoryDataSendsMemoryDataMessage)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendMemoryData(
            ETaskId::System, microseconds{ 2'345 }, 1000, 900, 500);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::MemoryData);
        CHECK(message.memoryData.header.taskId == ETaskId::System);
        CHECK(message.memoryData.header.timeStamp == microseconds{ 2'345 });
        CHECK_EQ(message.memoryData.heapFree, 1000u);
        CHECK_EQ(message.memoryData.heapMinFree, 900u);
        CHECK_EQ(message.memoryData.largestFreeBlock, 500u);
    }

    TEST(M00DiagnosticsQueueWriter, SendQueueDataCopiesQueueNameAndTruncates)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendQueueData(
            ETaskId::DiagnosticsTask, microseconds{ 1'000 },
            "DIAGNOSTICS", 3, 64, 2);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::QueueData);
        CHECK(message.queueData.header.taskId == ETaskId::DiagnosticsTask);
        CHECK(message.queueData.header.timeStamp == microseconds{ 1'000 });
        CHECK_EQ(static_cast<int>(message.queueData.filled), 3);
        CHECK_EQ(static_cast<int>(message.queueData.capacity), 64);
        CHECK_EQ(message.queueData.dropped, 2u);
        CHECK(std::string_view(message.queueData.queueName.data()) == "DIAG");
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 1u);
        CHECK(fixture.stringUtilities.copiedTexts[0] == "DIAG");
        CHECK_EQ(fixture.assertMock.failCalls, 0);
    }

    TEST(M00DiagnosticsQueueWriter, SendApplicationDataCopiesAppName)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendApplicationData(
            ETaskId::ApplicationsTask, microseconds{ 1'000 },
            "Pong", M30::Types::EApplicationState::Running, 5600);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::ApplicationData);
        CHECK(message.applicationData.header.taskId == ETaskId::ApplicationsTask);
        CHECK(message.applicationData.header.timeStamp == microseconds{ 1'000 });
        CHECK(std::string_view(message.applicationData.appName.data()) == "Pong");
        CHECK_EQ(message.applicationData.timeInStateMs, 5600u);
        CHECK(message.applicationData.state ==
            M30::Types::EApplicationState::Running);
        CHECK_EQ(fixture.assertMock.failCalls, 0);
    }

    TEST(M00DiagnosticsQueueWriter, SendInfoCopiesKeyAndValueAtMaximumLength)
    {
        DiagnosticsQueueFixture fixture;
        const std::string key15(15, 'k');
        const std::string value64(64, 'v');

        fixture.writer.SendInfo(
            ETaskId::System, microseconds{ 0 }, key15, value64);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::Info);
        CHECK(message.info.header.taskId == ETaskId::System);
        CHECK(message.info.header.timeStamp == microseconds{ 0 });
        CHECK(std::string_view(message.info.key.data()) == key15);
        CHECK(std::string_view(message.info.value.data()) == value64);
        CHECK_EQ(fixture.assertMock.failCalls, 0);
    }

    TEST(M00DiagnosticsQueueWriter, SendInfoReportsErrorForLongKeyOrValue)
    {
        {
            DiagnosticsQueueFixture fixture;
            bool failed = false;
            try
            {
                fixture.writer.SendInfo(
                    ETaskId::System, microseconds{ 0 },
                    std::string(16, 'k'), "value");
            }
            catch (const std::runtime_error& error)
            {
                failed = true;
                CHECK(std::string(error.what()) ==
                    "Info key too long (max 15)");
            }
            CHECK(failed);
            CHECK_EQ(fixture.assertMock.failCalls, 1);
            CHECK(fixture.assertMock.lastFailMessage ==
                "Info key too long (max 15)");
            CHECK(fixture.rtosQueue.sent.empty());
        }
        {
            DiagnosticsQueueFixture fixture;
            bool failed = false;
            try
            {
                fixture.writer.SendInfo(
                    ETaskId::System, microseconds{ 0 },
                    "key", std::string(65, 'v'));
            }
            catch (const std::runtime_error& error)
            {
                failed = true;
                CHECK(std::string(error.what()) ==
                    "Info value too long (max 64)");
            }
            CHECK(failed);
            CHECK_EQ(fixture.assertMock.failCalls, 1);
            CHECK(fixture.assertMock.lastFailMessage ==
                "Info value too long (max 64)");
            CHECK(fixture.rtosQueue.sent.empty());
        }
    }

    TEST(M00DiagnosticsQueueWriter, CountsDroppedMessagesWhenQueueIsFull)
    {
        DiagnosticsQueueFixture fixture;
        fixture.rtosQueue.sendResult = false;

        fixture.writer.SendHeartBeat(ETaskId::I2cTask, microseconds{ 1'000 });
        fixture.writer.SendStackData(ETaskId::SpiTask, microseconds{ 2'000 }, 2048);
        fixture.writer.SendLogEntry(
            ETaskId::DiagnosticsTask, microseconds{ 3'000 },
            ELogLevel::Warning, "dropped");

        CHECK(fixture.rtosQueue.sent.empty());
        CHECK_EQ(fixture.writer.GetDroppedMessageCount(), 3u);
    }

    TEST(M00DiagnosticsQueueReader, HandleMessageReturnsFalseWhenQueueIsEmpty)
    {
        DiagnosticsQueueFixture fixture;

        CHECK(!fixture.reader.HandleMessage());
        CHECK_EQ(fixture.rtosQueue.sent.size(), 0u);
        CHECK_EQ(fixture.assertMock.failCalls, 0);
    }

    TEST(M00DiagnosticsQueueReader, HandleMessageForwardsLogEntryToDiagnosticsManager)
    {
        DiagnosticsQueueFixture fixture;
        fixture.rtosQueue.incoming.push_back(MakeLogEntryMessage(
            ETaskId::DiagnosticsTask, microseconds{ 5'678 },
            ELogLevel::Info, "Reader log"));

        CHECK(fixture.reader.HandleMessage());

        CHECK_EQ(fixture.assertMock.isNotNullptrCalls, 1);
        CHECK(fixture.assertMock.lastVariableName == "text");
        CHECK_EQ(fixture.assertMock.failCalls, 0);
        CHECK_EQ(fixture.stringUtilities.copyToBufferCalls, 0);
        CHECK_EQ(fixture.uart.sentData.size(), 1u);
        const std::vector<std::string> texts = SentLogTexts(fixture.uart);
        CHECK_EQ(texts.size(), 1u);
        CHECK(texts[0] == "Reader log");
    }

    TEST(M00DiagnosticsQueueReader, HandleMessageForwardsStackDataWithoutAssertions)
    {
        DiagnosticsQueueFixture fixture;
        Message message{};
        message.type = Message::EType::StackData;
        message.stackData.header.taskId = ETaskId::I2cTask;
        message.stackData.header.timeStamp = microseconds{ 6'789 };
        message.stackData.freeBytes = 2048;
        fixture.rtosQueue.incoming.push_back(message);

        CHECK(fixture.reader.HandleMessage());

        CHECK_EQ(fixture.assertMock.isNotNullptrCalls, 0);
        CHECK_EQ(fixture.assertMock.failCalls, 0);
        CHECK_EQ(fixture.stringUtilities.copyToBufferCalls, 0);
        CHECK_EQ(fixture.uart.sentData.size(), 1u);
        CHECK(LineToString(fixture.uart.sentData[0]).rfind(
            "#K|I2C|6|2048*", 0) == 0);
    }

    TEST(M00DiagnosticsQueueReader, HandleMessageForwardsMemoryQueueApplicationAndInfoMessages)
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
            CHECK(fixture.reader.HandleMessage());
        }

        CHECK_EQ(fixture.assertMock.failCalls, 0);
        CHECK_EQ(fixture.uart.sentData.size(), 4u);
        CHECK(LineToString(fixture.uart.sentData[0]).rfind(
            "#M|SYS|5000|100|90|50*", 0) == 0);
        CHECK(LineToString(fixture.uart.sentData[1]).rfind(
            "#Q|DIAG|5000|DIAG|2|64|1*", 0) == 0);
        CHECK(LineToString(fixture.uart.sentData[2]).rfind(
            "#S|APP|5000|Pong|Running|250*", 0) == 0);
        CHECK(LineToString(fixture.uart.sentData[3]).rfind(
            "#Y|SYS|0|chip=ESP32-S3*", 0) == 0);
    }

    TEST(M00DiagnosticsQueueReader, HandleHeartBeatUpdatesWatchDog)
    {
        DiagnosticsQueueFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };
        Message message{};
        message.type = Message::EType::HeartBeat;
        message.heartBeat.header.taskId = ETaskId::ApplicationsTask;
        message.heartBeat.header.timeStamp = microseconds{ 1'000'000 };
        fixture.rtosQueue.incoming.push_back(message);

        CHECK(fixture.reader.HandleMessage());

        fixture.time.now = microseconds{ 2'000'000 };
        fixture.watchDog.CheckTimeouts();
        std::vector<std::string> texts = SentLogTexts(fixture.uart);
        CHECK_EQ(texts.size(), 6u);
        for (const std::string& text : texts)
        {
            CHECK(text != "ApplicationsTask heartbeat timeout");
        }

        fixture.time.now = microseconds{ 2'000'001 };
        fixture.watchDog.CheckTimeouts();
        texts = SentLogTexts(fixture.uart);
        CHECK_EQ(texts.size(), 7u);
        CHECK(texts.back() == "ApplicationsTask heartbeat timeout");
    }

    TEST(M00DiagnosticsQueueReader, HandleUnknownMessageTypeFails)
    {
        DiagnosticsQueueFixture fixture;
        Message message{};
        message.type = static_cast<Message::EType>(99);
        fixture.rtosQueue.incoming.push_back(message);

        bool threw = false;
        try
        {
            (void)fixture.reader.HandleMessage();
        }
        catch (const std::runtime_error& exception)
        {
            threw = true;
            CHECK(std::string(exception.what()) == "Unknown message type");
        }

        CHECK(threw);
        CHECK_EQ(fixture.assertMock.failCalls, 1);
        CHECK(fixture.assertMock.lastFailMessage == "Unknown message type");
    }
}

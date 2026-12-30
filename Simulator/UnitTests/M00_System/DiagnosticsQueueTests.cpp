// @file DiagnosticsQueueTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <algorithm>
#include <chrono>
#include <stdexcept>
#include <string>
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
            M00::DiagnosticsManager manager{ assertion, strings };
            M00::WatchDog watchDog{ manager, writer, time };
            Queues::DiagnosticsQueueReader reader{
                queue, watchDog, manager, assertion, log, strings };
        };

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

    TEST(DiagnosticsQueueWriterTest, SendTaskDataSendsTaskDataMessage)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendTaskData(ETaskId::SpiTask, microseconds{ 2'345 }, 4096);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const Message& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type, Message::EType::TaskData);
        EXPECT_EQ(message.taskData.header.taskId, ETaskId::SpiTask);
        EXPECT_EQ(message.taskData.header.timeStamp, microseconds{ 2'345 });
        EXPECT_EQ(message.taskData.stackSize, 4096U);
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

    TEST(DiagnosticsQueueWriterTest, CountsDroppedMessagesWhenQueueIsFull)
    {
        DiagnosticsQueueFixture fixture;
        fixture.rtosQueue.sendResult = false;

        fixture.writer.SendHeartBeat(ETaskId::I2cTask, microseconds{ 1'000 });
        fixture.writer.SendTaskData(ETaskId::SpiTask, microseconds{ 2'000 }, 2048);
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
        EXPECT_EQ(fixture.strings.copyToBufferCalls, 1);
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedTexts[0], "Reader log");
        ASSERT_EQ(fixture.strings.copiedBufferSizes.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedBufferSizes[0], 255U);
        EXPECT_EQ(fixture.assertion.failCalls, 0);
    }

    TEST(DiagnosticsQueueReaderTest, HandleMessageForwardsTaskDataWithoutAssertions)
    {
        DiagnosticsQueueFixture fixture;
        Message message{};
        message.type = Message::EType::TaskData;
        message.taskData.header.taskId = ETaskId::I2cTask;
        message.taskData.header.timeStamp = microseconds{ 6'789 };
        message.taskData.stackSize = 2048;
        fixture.rtosQueue.incoming.push_back(message);

        EXPECT_TRUE(fixture.reader.HandleMessage());

        EXPECT_EQ(fixture.assertion.isNotNullptrCalls, 0);
        EXPECT_EQ(fixture.assertion.failCalls, 0);
        EXPECT_EQ(fixture.strings.copyToBufferCalls, 0);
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
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 6U);
        for (const std::string& text : fixture.strings.copiedTexts)
        {
            EXPECT_NE(text, "ApplicationsTask heartbeat timeout");
        }

        fixture.time.now = microseconds{ 2'000'001 };
        fixture.watchDog.CheckTimeouts();
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 7U);
        EXPECT_EQ(fixture.strings.copiedTexts.back(),
            "ApplicationsTask heartbeat timeout");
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

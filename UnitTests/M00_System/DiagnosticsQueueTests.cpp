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
#include <stdexcept>
#include <string>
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
        M00::DiagnosticsManager manager{ assertMock, stringUtilities };
        M00::WatchDog watchDog{ manager, writer, time };
        M00::Queues::DiagnosticsQueueReader reader{
            queue, watchDog, manager, assertMock, logMock, stringUtilities };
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

    TEST(M00DiagnosticsQueueWriter, SendTaskDataSendsTaskDataMessage)
    {
        DiagnosticsQueueFixture fixture;

        fixture.writer.SendTaskData(ETaskId::SpiTask, microseconds{ 2'345 }, 4096);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const Message& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == Message::EType::TaskData);
        CHECK(message.taskData.header.taskId == ETaskId::SpiTask);
        CHECK(message.taskData.header.timeStamp == microseconds{ 2'345 });
        CHECK_EQ(message.taskData.stackSize, 4096u);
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

    TEST(M00DiagnosticsQueueWriter, CountsDroppedMessagesWhenQueueIsFull)
    {
        DiagnosticsQueueFixture fixture;
        fixture.rtosQueue.sendResult = false;

        fixture.writer.SendHeartBeat(ETaskId::I2cTask, microseconds{ 1'000 });
        fixture.writer.SendTaskData(ETaskId::SpiTask, microseconds{ 2'000 }, 2048);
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
        CHECK_EQ(fixture.stringUtilities.copyToBufferCalls, 1);
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 1u);
        CHECK(fixture.stringUtilities.copiedTexts[0] == "Reader log");
        CHECK_EQ(fixture.stringUtilities.copiedBufferSizes[0], 255u);
        CHECK_EQ(fixture.assertMock.failCalls, 0);
    }

    TEST(M00DiagnosticsQueueReader, HandleMessageForwardsTaskDataWithoutAssertions)
    {
        DiagnosticsQueueFixture fixture;
        Message message{};
        message.type = Message::EType::TaskData;
        message.taskData.header.taskId = ETaskId::I2cTask;
        message.taskData.header.timeStamp = microseconds{ 6'789 };
        message.taskData.stackSize = 2048;
        fixture.rtosQueue.incoming.push_back(message);

        CHECK(fixture.reader.HandleMessage());

        CHECK_EQ(fixture.assertMock.isNotNullptrCalls, 0);
        CHECK_EQ(fixture.assertMock.failCalls, 0);
        CHECK_EQ(fixture.stringUtilities.copyToBufferCalls, 0);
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
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 6u);
        for (const std::string& text : fixture.stringUtilities.copiedTexts)
        {
            CHECK(text != "ApplicationsTask heartbeat timeout");
        }

        fixture.time.now = microseconds{ 2'000'001 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 7u);
        CHECK(fixture.stringUtilities.copiedTexts.back() ==
            "ApplicationsTask heartbeat timeout");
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

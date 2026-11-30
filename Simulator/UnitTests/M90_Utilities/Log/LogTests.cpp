// @file LogTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M90_Utilities/Log/Log.hpp"
#include "../../../../main/M90_Utilities/Log/ILog.hpp"
#include "../../../../main/M90_Utilities/Time/TimeUtilities.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../../../main/M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../TestDoubles.hpp"
#include <string>
#include <vector>

namespace M90::LogTests
{
    struct CapturedMessage
    {
        DiagnosticsQueue::Message::EType type = DiagnosticsQueue::Message::EType::LogEntry;
        struct
        {
            struct
            {
                Types::ETaskId taskId = Types::ETaskId::System;
            } header;
            Types::ELogLevel logLevel = Types::ELogLevel::Debug;
            std::string text;
        } logEntry;
    };

    class TestRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void* itemToQueue, uint32_t) override
        {
            const auto& message = *static_cast<const DiagnosticsQueue::Message*>(itemToQueue);
            CapturedMessage captured;
            captured.type = message.type;
            captured.logEntry.header.taskId = message.logEntry.header.taskId;
            captured.logEntry.logLevel = message.logEntry.logLevel;
            captured.logEntry.text = message.logEntry.text.data();
            messages.push_back(captured);
            return true;
        }

        bool Receive(void*, uint32_t) override { return false; }
        bool Peek(void*, uint32_t) override { return false; }

        uint32_t MessagesWaiting() const override
        {
            return static_cast<uint32_t>(messages.size());
        }

        uint32_t SpacesAvailable() const override
        {
            return DiagnosticsQueue::MESSAGE_QUEUE_LENGTH - MessagesWaiting();
        }

        std::vector<CapturedMessage> messages;
    };

    class LogTest : public ::testing::Test
    {
    protected:
        M90::Time::TimeUtilities timeUtilities;
        M90::Log::Log implementation{ timeUtilities };
        M90::Log::ILog& log = implementation;
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities stringUtilities{ assertion };
        DiagnosticsQueue diagnosticsQueue;
        DiagnosticsQueueWriter writer{ diagnosticsQueue, assertion, log, stringUtilities };
        TestRtosQueue rtosQueue;

        void SetUp() override
        {
            diagnosticsQueue.SetRtosQueue(rtosQueue);
            log.SetDiagnostics(diagnosticsQueue, writer);
        }
    };

    TEST_F(LogTest, GetsAndSetsLogLevelsThroughInterface)
    {
        EXPECT_EQ(log.GetLogLevels(), 0xFFFFFFFF);
        log.SetLogLevels(0x12345678);
        EXPECT_EQ(log.GetLogLevels(), 0x12345678);
        log.SetLogLevels(0);
        EXPECT_EQ(log.GetLogLevels(), 0);
    }

    TEST_F(LogTest, EmitsFormattedEntriesThroughInterface)
    {
        log.Int(Types::ETaskId::System, "Answer", 42);
        log.String(Types::ETaskId::Windows, "Text", "hello");
        log.Text(Types::ETaskId::System, "notice", Types::ELogLevel::Info);

        ASSERT_EQ(rtosQueue.messages.size(), 3U);
        EXPECT_EQ(rtosQueue.messages[0].type, DiagnosticsQueue::Message::EType::LogEntry);
        EXPECT_EQ(rtosQueue.messages[0].logEntry.header.taskId, Types::ETaskId::System);
        EXPECT_EQ(rtosQueue.messages[0].logEntry.logLevel, Types::ELogLevel::Debug);
        EXPECT_STREQ(rtosQueue.messages[0].logEntry.text.data(), "Answer: 42\n");
        EXPECT_STREQ(rtosQueue.messages[1].logEntry.text.data(), "Text: hello\n");
        EXPECT_EQ(rtosQueue.messages[2].logEntry.logLevel, Types::ELogLevel::Info);
        EXPECT_STREQ(rtosQueue.messages[2].logEntry.text.data(), "notice\n");
    }

    TEST_F(LogTest, FormatsOtherValuesAndEntryExitIndentation)
    {
        int value = 10;
        log.Entry(Types::ETaskId::System, "Work");
        log.UInt(Types::ETaskId::System, "Unsigned", 12);
        log.Char(Types::ETaskId::System, "Letter", 'A');
        log.Pointer(Types::ETaskId::System, "Pointer", &value);
        log.Pointer(Types::ETaskId::System, "Null", nullptr);
        log.IntAsBits(Types::ETaskId::System, "Bits", 0x0F0F);
        log.Exit(Types::ETaskId::System, "Work");

        ASSERT_EQ(rtosQueue.messages.size(), 7U);
        EXPECT_STREQ(rtosQueue.messages[0].logEntry.text.data(), ">Work\n");
        EXPECT_STREQ(rtosQueue.messages[1].logEntry.text.data(), "Unsigned: 12d\n");
        EXPECT_STREQ(rtosQueue.messages[2].logEntry.text.data(), "Letter: A\n");
        EXPECT_STREQ(rtosQueue.messages[6].logEntry.text.data(), "<Work\n");
    }
}

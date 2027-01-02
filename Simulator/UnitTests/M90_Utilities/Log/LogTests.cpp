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
        M30::Diagnostics::DiagnosticsQueue::Message::EType type =
            M30::Diagnostics::DiagnosticsQueue::Message::EType::LogEntry;
        struct
        {
            struct
            {
                M30::Types::ETaskId taskId = M30::Types::ETaskId::System;
            } header;
            M30::Types::ELogLevel logLevel = M30::Types::ELogLevel::Debug;
            std::string text;
        } logEntry;
    };

    class TestRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void* itemToQueue, uint32_t) override
        {
            const auto& message = *static_cast<
                const M30::Diagnostics::DiagnosticsQueue::Message*>(itemToQueue);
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
            return M30::Diagnostics::DiagnosticsQueue::MESSAGE_QUEUE_LENGTH -
                MessagesWaiting();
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
        TestRtosQueue rtosQueue;
        M30::Diagnostics::DiagnosticsQueue diagnosticsQueue{ rtosQueue };
        M00::Queues::DiagnosticsQueueWriter writer{
            diagnosticsQueue, assertion, log, stringUtilities };

        void SetUp() override
        {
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
        log.Int(M30::Types::ETaskId::System, "Answer", 42);
        log.String(M30::Types::ETaskId::Windows, "Text", "hello");
        log.Text(M30::Types::ETaskId::System, "notice", M30::Types::ELogLevel::Info);
        log.Text(M30::Types::ETaskId::Windows, "default");

        ASSERT_EQ(rtosQueue.messages.size(), 4U);
        EXPECT_EQ(rtosQueue.messages[0].type,
            M30::Diagnostics::DiagnosticsQueue::Message::EType::LogEntry);
        EXPECT_EQ(rtosQueue.messages[0].logEntry.header.taskId,
            M30::Types::ETaskId::System);
        EXPECT_EQ(rtosQueue.messages[0].logEntry.logLevel,
            M30::Types::ELogLevel::Debug);
        EXPECT_STREQ(rtosQueue.messages[0].logEntry.text.data(), "Answer: 42\n");
        EXPECT_STREQ(rtosQueue.messages[1].logEntry.text.data(), "Text: hello\n");
        EXPECT_EQ(rtosQueue.messages[2].logEntry.logLevel, M30::Types::ELogLevel::Info);
        EXPECT_STREQ(rtosQueue.messages[2].logEntry.text.data(), "notice\n");
        EXPECT_EQ(rtosQueue.messages[3].logEntry.header.taskId,
            M30::Types::ETaskId::Windows);
        EXPECT_EQ(rtosQueue.messages[3].logEntry.logLevel,
            M30::Types::ELogLevel::Debug);
        EXPECT_STREQ(rtosQueue.messages[3].logEntry.text.data(), "default\n");
    }

    TEST_F(LogTest, FormatsOtherValuesAndEntryExitIndentation)
    {
        int value = 10;
        log.Entry(M30::Types::ETaskId::System, "Work");
        log.UInt(M30::Types::ETaskId::System, "Unsigned", 12);
        log.Char(M30::Types::ETaskId::System, "Letter", 'A');
        log.Pointer(M30::Types::ETaskId::System, "Pointer", &value);
        log.Pointer(M30::Types::ETaskId::System, "Null", nullptr);
        log.IntAsBits(M30::Types::ETaskId::System, "Bits", 0x0F0F);
        log.Exit(M30::Types::ETaskId::System, "Work");

        ASSERT_EQ(rtosQueue.messages.size(), 7U);
        EXPECT_STREQ(rtosQueue.messages[0].logEntry.text.data(), ">Work\n");
        EXPECT_STREQ(rtosQueue.messages[1].logEntry.text.data(), "Unsigned: 12d\n");
        EXPECT_STREQ(rtosQueue.messages[2].logEntry.text.data(), "Letter: A\n");
        EXPECT_EQ(std::string(rtosQueue.messages[3].logEntry.text.data())
            .rfind("Pointer: ", 0), 0U);
        EXPECT_EQ(std::string(rtosQueue.messages[4].logEntry.text.data())
            .rfind("Null: ", 0), 0U);
        EXPECT_STREQ(rtosQueue.messages[5].logEntry.text.data(),
            "Bits: 0000 0000 0000 0000 0000 1111 0000 1111\n");
        EXPECT_STREQ(rtosQueue.messages[6].logEntry.text.data(), "<Work\n");
    }

    TEST_F(LogTest, IndentsNestedEntryAndExitCalls)
    {
        log.Entry(M30::Types::ETaskId::System, "Outer");
        log.Entry(M30::Types::ETaskId::System, "Inner");
        log.Exit(M30::Types::ETaskId::System, "Inner");
        log.Exit(M30::Types::ETaskId::System, "Outer");

        ASSERT_EQ(rtosQueue.messages.size(), 4U);
        EXPECT_STREQ(rtosQueue.messages[0].logEntry.text.data(), ">Outer\n");
        EXPECT_STREQ(rtosQueue.messages[1].logEntry.text.data(), "  >Inner\n");
        EXPECT_STREQ(rtosQueue.messages[2].logEntry.text.data(), "  <Inner\n");
        EXPECT_STREQ(rtosQueue.messages[3].logEntry.text.data(), "<Outer\n");
    }

    TEST(LogSafetyTest, DoesNotUseMissingDiagnosticsWriter)
    {
        M90::Time::TimeUtilities timeUtilities;
        M90::Log::Log log{timeUtilities};
        log.Entry(M30::Types::ETaskId::System, "Work");
        log.Int(M30::Types::ETaskId::System, "Value", 42);
        log.Exit(M30::Types::ETaskId::System, "Work");
        log.Text(M30::Types::ETaskId::System, "before diagnostics",
                 M30::Types::ELogLevel::Critical);
    }
}

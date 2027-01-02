// @file WatchDogTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <chrono>
#include <cstring>
#include <string>
#include <vector>
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "../../../main/M00_System/WatchDog.hpp"
#include "../../../main/M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../../main/M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../M90_Utilities/TestDoubles.hpp"
#include "M00TestDoubles.hpp"

namespace M00::WatchDogTests
{
    using std::chrono::microseconds;
    using ETaskId = M30::Types::ETaskId;

    namespace
    {
        std::vector<ETaskId> recoveredTasks;
        std::vector<ETaskId> restartedTasks;

        void RecordRecovery(ETaskId taskId)
        {
            recoveredTasks.push_back(taskId);
        }

        void RecordRestart(ETaskId taskId)
        {
            restartedTasks.push_back(taskId);
        }

        struct WatchDogFixture
        {
            UnitTests::RecordingAssert assertion;
            M90::UnitTests::TestLog log;
            UnitTests::RecordingStringUtilities strings{ assertion };
            UnitTests::CapturingDiagnosticsRtosQueue rtosQueue;
            M30::Diagnostics::DiagnosticsQueue queue{ rtosQueue };
            Queues::DiagnosticsQueueWriter writer{
                queue, assertion, log, strings };
            UnitTests::TestTimeUtilities time;
            UnitTests::RecordingUartService uart;
            M00::DiagnosticsManager manager{ assertion, strings, uart };
            M00::WatchDog watchDog;

            explicit WatchDogFixture(
                M00::WatchDog::RecoveryAction recoveryAction = nullptr,
                M00::WatchDog::RestartAction restartAction = nullptr)
                : watchDog(
                    manager, writer, time, assertion,
                    recoveryAction, restartAction)
            {
            }
        };

        struct TaskTimeout
        {
            ETaskId taskId;
            microseconds timeout;
            const char* message;
        };

        std::vector<TaskTimeout> TaskTimeouts()
        {
            return
            {
                { ETaskId::ApplicationsTask,
                    M00::WatchDog::APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US,
                    "ApplicationsTask heartbeat timeout" },
                { ETaskId::DiagnosticsTask,
                    M00::WatchDog::DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US,
                    "DiagnosticsTask heartbeat timeout" },
                { ETaskId::I2cTask,
                    M00::WatchDog::I2C_TASK_HEARTBEAT_TIMEOUT_US,
                    "I2cTask heartbeat timeout" },
                { ETaskId::LedStripsTask,
                    M00::WatchDog::LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US,
                    "LedStripsTask heartbeat timeout" },
                { ETaskId::PassiveBuzzerTask,
                    M00::WatchDog::PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US,
                    "PassiveBuzzerTask heartbeat timeout" },
                { ETaskId::SevenSegmentsDisplaysTask,
                    M00::WatchDog::SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US,
                    "SevenSegmentsDisplaysTask heartbeat timeout" },
                { ETaskId::SpiTask,
                    M00::WatchDog::SPI_TASK_HEARTBEAT_TIMEOUT_US,
                    "SpiTask heartbeat timeout" }
            };
        }
    }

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

    TEST(WatchDogTest, HeartbeatTimeoutConstantsMatchDesign)
    {
        EXPECT_EQ(M00::WatchDog::APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        EXPECT_EQ(M00::WatchDog::DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        EXPECT_EQ(M00::WatchDog::I2C_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        EXPECT_EQ(M00::WatchDog::LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US.count(), 500'000);
        EXPECT_EQ(M00::WatchDog::PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        EXPECT_EQ(M00::WatchDog::SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US.count(),
            1'000'000);
        EXPECT_EQ(M00::WatchDog::SPI_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
    }

    TEST(WatchDogTest, CheckTimeoutsUsesStrictBoundaryForLedStrips)
    {
        WatchDogFixture fixture;

        fixture.time.now = microseconds{ 500'000 };
        fixture.watchDog.CheckTimeouts();
        EXPECT_EQ(SentLogTexts(fixture.uart).size(), 0U);

        fixture.time.now = microseconds{ 500'001 };
        fixture.watchDog.CheckTimeouts();
        const std::vector<std::string> texts = SentLogTexts(fixture.uart);
        ASSERT_EQ(texts.size(), 1U);
        EXPECT_EQ(texts[0], "LedStripsTask heartbeat timeout");
    }

    TEST(WatchDogTest, CheckTimeoutsReportsAllTasksOnce)
    {
        WatchDogFixture fixture;
        const std::vector<TaskTimeout> timeouts = TaskTimeouts();

        fixture.time.now = microseconds{ 1'000'001 };
        fixture.watchDog.CheckTimeouts();
        ASSERT_EQ(SentLogTexts(fixture.uart).size(), 7U);

        std::vector<std::string> expectedMessages;
        for (const TaskTimeout& timeout : timeouts)
        {
            expectedMessages.emplace_back(timeout.message);
        }
        EXPECT_EQ(SentLogTexts(fixture.uart), expectedMessages);
        EXPECT_EQ(fixture.assertion.isNotNullptrCalls, 7);

        fixture.time.now = microseconds{ 1'000'002 };
        fixture.watchDog.CheckTimeouts();
        EXPECT_EQ(SentLogTexts(fixture.uart).size(), 7U);
    }

    TEST(WatchDogTest, OnHeartBeatClearsTimeoutAndUpdatesTimestampForEveryTask)
    {
        for (const TaskTimeout& timeout : TaskTimeouts())
        {
            WatchDogFixture fixture;
            fixture.time.now = microseconds{ 5'000'000 };
            fixture.watchDog.CheckTimeouts();
            ASSERT_EQ(SentLogTexts(fixture.uart).size(), 7U);
            fixture.uart.sentData.clear();

            fixture.time.now = microseconds{ 10'000'000 };
            fixture.watchDog.OnHeartBeat(timeout.taskId, fixture.time.now);

            fixture.time.now = microseconds{ 10'000'000 } + timeout.timeout;
            fixture.watchDog.CheckTimeouts();
            std::vector<std::string> targetTexts;
            for (const std::string& text : SentLogTexts(fixture.uart))
            {
                if (text.rfind(timeout.message, 0) == 0u)
                {
                    targetTexts.push_back(text);
                }
            }
            EXPECT_TRUE(targetTexts.empty());

            fixture.uart.sentData.clear();
            fixture.time.now += microseconds{ 1 };
            fixture.watchDog.CheckTimeouts();
            const std::vector<std::string> texts = SentLogTexts(fixture.uart);
            ASSERT_EQ(texts.size(), 1U);
            EXPECT_EQ(texts[0], timeout.message);
        }
    }

    TEST(WatchDogTest, ResetClearsTimestampsAndReportedTimeouts)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 5'000'000 };
        fixture.watchDog.CheckTimeouts();
        ASSERT_EQ(SentLogTexts(fixture.uart).size(), 7U);
        fixture.uart.sentData.clear();

        fixture.time.now = microseconds{ 10'000'000 };
        fixture.watchDog.Reset();

        fixture.time.now = microseconds{ 10'500'001 };
        fixture.watchDog.CheckTimeouts();
        std::vector<std::string> texts = SentLogTexts(fixture.uart);
        ASSERT_EQ(texts.size(), 1U);
        EXPECT_EQ(texts[0], "LedStripsTask heartbeat timeout");

        fixture.time.now = microseconds{ 11'000'001 };
        fixture.watchDog.CheckTimeouts();
        texts = SentLogTexts(fixture.uart);
        ASSERT_EQ(texts.size(), 7U);
        const std::vector<std::string> expectedTail =
        {
            "ApplicationsTask heartbeat timeout",
            "DiagnosticsTask heartbeat timeout",
            "I2cTask heartbeat timeout",
            "PassiveBuzzerTask heartbeat timeout",
            "SevenSegmentsDisplaysTask heartbeat timeout",
            "SpiTask heartbeat timeout"
        };
        const std::vector<std::string> actualTail(
            texts.begin() + 1,
            texts.end());
        EXPECT_EQ(actualTail, expectedTail);
    }

    TEST(WatchDogTest, FirstMissLogsErrorWithoutRecoveryOrRestart)
    {
        recoveredTasks.clear();
        restartedTasks.clear();
        WatchDogFixture fixture{ RecordRecovery, RecordRestart };

        fixture.time.now = microseconds{ 5'000'000 };
        fixture.watchDog.CheckTimeouts();

        EXPECT_EQ(SentLogTexts(fixture.uart).size(), 7U);
        EXPECT_TRUE(recoveredTasks.empty());
        EXPECT_TRUE(restartedTasks.empty());
    }

    TEST(WatchDogTest, SecondMissTriesRecoveryOncePerTimedOutTask)
    {
        recoveredTasks.clear();
        restartedTasks.clear();
        WatchDogFixture fixture{ RecordRecovery, RecordRestart };
        const std::vector<ETaskId> expected =
        {
            ETaskId::ApplicationsTask,
            ETaskId::DiagnosticsTask,
            ETaskId::I2cTask,
            ETaskId::LedStripsTask,
            ETaskId::PassiveBuzzerTask,
            ETaskId::SevenSegmentsDisplaysTask,
            ETaskId::SpiTask
        };

        fixture.time.now = microseconds{ 5'000'000 };
        fixture.watchDog.CheckTimeouts();
        fixture.uart.sentData.clear();

        fixture.time.now = microseconds{ 7'000'000 };
        fixture.watchDog.CheckTimeouts();

        const std::vector<std::string> texts = SentLogTexts(fixture.uart);
        ASSERT_EQ(texts.size(), 7U);
        for (const std::string& text : texts)
        {
            EXPECT_NE(text.find("recovery attempt"), std::string::npos);
        }
        EXPECT_EQ(recoveredTasks, expected);
        EXPECT_TRUE(restartedTasks.empty());

        fixture.time.now = microseconds{ 9'000'000 };
        fixture.watchDog.CheckTimeouts();
        EXPECT_EQ(recoveredTasks, expected);
    }

    TEST(WatchDogTest, ThirdMissRestartsWithCausingTaskAndHeartBeatResetsMisses)
    {
        recoveredTasks.clear();
        restartedTasks.clear();
        WatchDogFixture fixture{ RecordRecovery, RecordRestart };
        const std::vector<ETaskId> expected =
        {
            ETaskId::ApplicationsTask,
            ETaskId::DiagnosticsTask,
            ETaskId::I2cTask,
            ETaskId::LedStripsTask,
            ETaskId::PassiveBuzzerTask,
            ETaskId::SevenSegmentsDisplaysTask,
            ETaskId::SpiTask
        };

        for (const microseconds now :
            { microseconds{ 5'000'000 }, microseconds{ 7'000'000 } })
        {
            fixture.time.now = now;
            fixture.watchDog.CheckTimeouts();
        }
        fixture.uart.sentData.clear();

        fixture.time.now = microseconds{ 9'000'000 };
        fixture.watchDog.CheckTimeouts();

        const std::vector<std::string> texts = SentLogTexts(fixture.uart);
        ASSERT_EQ(texts.size(), 7U);
        EXPECT_NE(texts[0].find("ApplicationsTask heartbeat timeout"),
            std::string::npos);
        EXPECT_NE(texts[0].find("restart after 3 misses"),
            std::string::npos);
        EXPECT_EQ(recoveredTasks, expected);
        EXPECT_EQ(restartedTasks, expected);

        fixture.watchDog.CheckTimeouts();
        EXPECT_EQ(restartedTasks, expected);

        fixture.time.now = microseconds{ 10'000'000 };
        fixture.watchDog.OnHeartBeat(
            ETaskId::ApplicationsTask, fixture.time.now);
        fixture.uart.sentData.clear();
        fixture.time.now = microseconds{ 11'000'001 };
        fixture.watchDog.CheckTimeouts();
        ASSERT_FALSE(SentLogTexts(fixture.uart).empty());
        EXPECT_EQ(SentLogTexts(fixture.uart)[0],
            "ApplicationsTask heartbeat timeout");
    }

    TEST(WatchDogTest, SendHeartBeatWritesCurrentTimeToDiagnosticsQueue)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 123'456 };

        fixture.watchDog.SendHeartBeat(ETaskId::LedStripsTask);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const auto& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type,
            M30::Diagnostics::DiagnosticsQueue::Message::EType::HeartBeat);
        EXPECT_EQ(message.heartBeat.header.taskId, ETaskId::LedStripsTask);
        EXPECT_EQ(message.heartBeat.header.timeStamp, microseconds{ 123'456 });
    }

    TEST(WatchDogTest, StackDataIntervalConstantMatchesDesign)
    {
        EXPECT_EQ(M00::WatchDog::STACK_DATA_INTERVAL_US.count(), 1'000'000);
    }

    TEST(WatchDogTest, SendStackDataWritesStackDataOncePerSecond)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };

        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const auto& message = fixture.rtosQueue.sent.back();
        EXPECT_EQ(message.type,
            M30::Diagnostics::DiagnosticsQueue::Message::EType::StackData);
        EXPECT_EQ(message.stackData.header.taskId, ETaskId::I2cTask);
        EXPECT_EQ(message.stackData.header.timeStamp, microseconds{ 1'000'000 });
        EXPECT_EQ(message.stackData.freeBytes, 1536U);

        fixture.time.now = microseconds{ 1'999'999 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 2048);
        EXPECT_EQ(fixture.rtosQueue.sent.size(), 1U);

        fixture.time.now = microseconds{ 2'000'000 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 2048);
        ASSERT_EQ(fixture.rtosQueue.sent.size(), 2U);
        const auto& second = fixture.rtosQueue.sent.back();
        EXPECT_EQ(second.stackData.header.taskId, ETaskId::I2cTask);
        EXPECT_EQ(second.stackData.header.timeStamp, microseconds{ 2'000'000 });
        EXPECT_EQ(second.stackData.freeBytes, 2048U);
    }

    TEST(WatchDogTest, SendStackDataUsesOneIntervalPerTask)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };

        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        fixture.watchDog.SendStackData(ETaskId::SpiTask, 2048);
        ASSERT_EQ(fixture.rtosQueue.sent.size(), 2U);
        EXPECT_EQ(fixture.rtosQueue.sent[0].stackData.header.taskId,
            ETaskId::I2cTask);
        EXPECT_EQ(fixture.rtosQueue.sent[1].stackData.header.taskId,
            ETaskId::SpiTask);

        fixture.time.now = microseconds{ 1'000'001 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        fixture.watchDog.SendStackData(ETaskId::SpiTask, 2048);
        EXPECT_EQ(fixture.rtosQueue.sent.size(), 2U);
    }

    TEST(WatchDogTest, ResetRestartsStackDataInterval)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);

        fixture.time.now = microseconds{ 1'500'000 };
        fixture.watchDog.Reset();
        fixture.time.now = microseconds{ 2'000'000 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        EXPECT_EQ(fixture.rtosQueue.sent.size(), 1U);

        fixture.time.now = microseconds{ 2'500'000 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        EXPECT_EQ(fixture.rtosQueue.sent.size(), 2U);
    }

    TEST(WatchDogTest, SendStackDataReachesUartAsKLine)
    {
        WatchDogFixture fixture;
        Queues::DiagnosticsQueueReader reader{
            fixture.queue, fixture.watchDog, fixture.manager,
            fixture.assertion, fixture.log, fixture.strings };
        fixture.time.now = microseconds{ 1'000'000 };

        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        fixture.rtosQueue.incoming.push_back(fixture.rtosQueue.sent.back());
        while (reader.HandleMessage())
        {
            // Handle all messages until the queue is empty.
        }

        ASSERT_EQ(fixture.uart.sentData.size(), 1U);
        EXPECT_EQ(
            LineToString(fixture.uart.sentData[0]),
            "#K|I2C|1000|1536*1C\n");
    }
}

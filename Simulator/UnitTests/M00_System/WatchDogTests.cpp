// @file WatchDogTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <chrono>
#include <string>
#include <vector>
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "../../../main/M00_System/WatchDog.hpp"
#include "../../../main/M00_System/Queues/DiagnosticsQueueWriter.hpp"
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

        void RecordRecovery(ETaskId taskId)
        {
            recoveredTasks.push_back(taskId);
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
            M00::DiagnosticsManager manager{ assertion, strings };
            M00::WatchDog watchDog;

            explicit WatchDogFixture(
                M00::WatchDog::RecoveryAction recoveryAction = nullptr)
                : watchDog(manager, writer, time, recoveryAction)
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

    TEST(WatchDogTest, HeartbeatTimeoutConstantsMatchDesign)
    {
        EXPECT_EQ(M00::WatchDog::APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        EXPECT_EQ(M00::WatchDog::DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        EXPECT_EQ(M00::WatchDog::I2C_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        EXPECT_EQ(M00::WatchDog::LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US.count(), 200'000);
        EXPECT_EQ(M00::WatchDog::PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        EXPECT_EQ(M00::WatchDog::SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US.count(),
            1'000'000);
        EXPECT_EQ(M00::WatchDog::SPI_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
    }

    TEST(WatchDogTest, CheckTimeoutsUsesStrictBoundaryForLedStrips)
    {
        WatchDogFixture fixture;

        fixture.time.now = microseconds{ 200'000 };
        fixture.watchDog.CheckTimeouts();
        EXPECT_EQ(fixture.strings.copiedTexts.size(), 0U);

        fixture.time.now = microseconds{ 200'001 };
        fixture.watchDog.CheckTimeouts();
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedTexts[0],
            "LedStripsTask heartbeat timeout");
    }

    TEST(WatchDogTest, CheckTimeoutsReportsAllTasksOnce)
    {
        WatchDogFixture fixture;
        const std::vector<TaskTimeout> timeouts = TaskTimeouts();

        fixture.time.now = microseconds{ 1'000'001 };
        fixture.watchDog.CheckTimeouts();
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 7U);

        std::vector<std::string> expectedMessages;
        for (const TaskTimeout& timeout : timeouts)
        {
            expectedMessages.emplace_back(timeout.message);
        }
        EXPECT_EQ(fixture.strings.copiedTexts, expectedMessages);
        EXPECT_EQ(fixture.assertion.isNotNullptrCalls, 7);

        fixture.time.now = microseconds{ 10'000'000 };
        fixture.watchDog.CheckTimeouts();
        EXPECT_EQ(fixture.strings.copiedTexts.size(), 7U);
    }

    TEST(WatchDogTest, OnHeartBeatClearsTimeoutAndUpdatesTimestampForEveryTask)
    {
        for (const TaskTimeout& timeout : TaskTimeouts())
        {
            WatchDogFixture fixture;
            fixture.time.now = microseconds{ 5'000'000 };
            fixture.watchDog.CheckTimeouts();
            ASSERT_EQ(fixture.strings.copiedTexts.size(), 7U);
            fixture.strings.copiedTexts.clear();

            fixture.time.now = microseconds{ 10'000'000 };
            fixture.watchDog.OnHeartBeat(timeout.taskId, fixture.time.now);

            fixture.time.now = microseconds{ 10'000'000 } + timeout.timeout;
            fixture.watchDog.CheckTimeouts();
            EXPECT_EQ(fixture.strings.copiedTexts.size(), 0U);

            fixture.time.now += microseconds{ 1 };
            fixture.watchDog.CheckTimeouts();
            ASSERT_EQ(fixture.strings.copiedTexts.size(), 1U);
            EXPECT_EQ(fixture.strings.copiedTexts[0], timeout.message);
        }
    }

    TEST(WatchDogTest, ResetClearsTimestampsAndReportedTimeouts)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 5'000'000 };
        fixture.watchDog.CheckTimeouts();
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 7U);
        fixture.strings.copiedTexts.clear();

        fixture.time.now = microseconds{ 10'000'000 };
        fixture.watchDog.Reset();

        fixture.time.now = microseconds{ 10'200'001 };
        fixture.watchDog.CheckTimeouts();
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 1U);
        EXPECT_EQ(fixture.strings.copiedTexts[0],
            "LedStripsTask heartbeat timeout");

        fixture.time.now = microseconds{ 11'000'001 };
        fixture.watchDog.CheckTimeouts();
        ASSERT_EQ(fixture.strings.copiedTexts.size(), 7U);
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
            fixture.strings.copiedTexts.begin() + 1,
            fixture.strings.copiedTexts.end());
        EXPECT_EQ(actualTail, expectedTail);
    }

    TEST(WatchDogTest, CheckTimeoutsCallsRecoveryActionOncePerTimedOutTask)
    {
        recoveredTasks.clear();
        WatchDogFixture fixture{ RecordRecovery };

        fixture.time.now = microseconds{ 5'000'000 };
        fixture.watchDog.CheckTimeouts();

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
        EXPECT_EQ(recoveredTasks, expected);

        fixture.time.now = microseconds{ 10'000'000 };
        fixture.watchDog.CheckTimeouts();
        EXPECT_EQ(recoveredTasks, expected);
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
}

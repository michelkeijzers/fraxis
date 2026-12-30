// @file WatchDogTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M00TestDoubles.hpp"
#include "M00_System/DiagnosticsManager.hpp"
#include "M00_System/WatchDog.hpp"
#include "M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "M30_Messages/Diagnostics/DiagnosticsQueue.hpp"

#include <chrono>
#include <string>
#include <vector>

namespace
{
    using std::chrono::microseconds;
    using ETaskId = M30::Types::ETaskId;

    std::vector<ETaskId> recoveredTasks;

    void RecordRecovery(ETaskId taskId)
    {
        recoveredTasks.push_back(taskId);
    }

    struct WatchDogFixture
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;
        ut::CapturingDiagnosticsRtosQueue rtosQueue;
        M30::Diagnostics::DiagnosticsQueue queue{ rtosQueue };
        M00::Queues::DiagnosticsQueueWriter writer{
            queue, assertMock, logMock, stringUtilities };
        ut::MockTimeUtilities time;
        M00::DiagnosticsManager manager{ assertMock, stringUtilities };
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
            { ETaskId::ApplicationsTask, M00::WatchDog::APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US,
                "ApplicationsTask heartbeat timeout" },
            { ETaskId::DiagnosticsTask, M00::WatchDog::DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US,
                "DiagnosticsTask heartbeat timeout" },
            { ETaskId::I2cTask, M00::WatchDog::I2C_TASK_HEARTBEAT_TIMEOUT_US,
                "I2cTask heartbeat timeout" },
            { ETaskId::LedStripsTask, M00::WatchDog::LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US,
                "LedStripsTask heartbeat timeout" },
            { ETaskId::PassiveBuzzerTask,
                M00::WatchDog::PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US,
                "PassiveBuzzerTask heartbeat timeout" },
            { ETaskId::SevenSegmentsDisplaysTask,
                M00::WatchDog::SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US,
                "SevenSegmentsDisplaysTask heartbeat timeout" },
            { ETaskId::SpiTask, M00::WatchDog::SPI_TASK_HEARTBEAT_TIMEOUT_US,
                "SpiTask heartbeat timeout" }
        };
    }

    TEST(M00WatchDog, HeartbeatTimeoutConstantsMatchDesign)
    {
        CHECK_EQ(M00::WatchDog::APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        CHECK_EQ(M00::WatchDog::DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        CHECK_EQ(M00::WatchDog::I2C_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        CHECK_EQ(M00::WatchDog::LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US.count(), 200'000);
        CHECK_EQ(M00::WatchDog::PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        CHECK_EQ(M00::WatchDog::SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US.count(),
            1'000'000);
        CHECK_EQ(M00::WatchDog::SPI_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
    }

    TEST(M00WatchDog, CheckTimeoutsUsesStrictBoundaryForLedStrips)
    {
        WatchDogFixture fixture;

        fixture.time.now = microseconds{ 200'000 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 0u);

        fixture.time.now = microseconds{ 200'001 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 1u);
        CHECK(fixture.stringUtilities.copiedTexts[0] ==
            "LedStripsTask heartbeat timeout");
    }

    TEST(M00WatchDog, CheckTimeoutsReportsAllTasksOnce)
    {
        WatchDogFixture fixture;
        const std::vector<TaskTimeout> timeouts = TaskTimeouts();

        fixture.time.now = microseconds{ 1'000'001 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 7u);

        std::vector<std::string> expectedMessages;
        for (const TaskTimeout& timeout : timeouts)
        {
            expectedMessages.emplace_back(timeout.message);
        }
        CHECK(fixture.stringUtilities.copiedTexts == expectedMessages);
        CHECK_EQ(fixture.assertMock.isNotNullptrCalls, 7);

        fixture.time.now = microseconds{ 10'000'000 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 7u);
    }

    TEST(M00WatchDog, OnHeartBeatClearsTimeoutAndUpdatesTimestampForEveryTask)
    {
        for (const TaskTimeout& timeout : TaskTimeouts())
        {
            WatchDogFixture fixture;
            fixture.time.now = microseconds{ 5'000'000 };
            fixture.watchDog.CheckTimeouts();
            CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 7u);
            fixture.stringUtilities.copiedTexts.clear();

            fixture.time.now = microseconds{ 10'000'000 };
            fixture.watchDog.OnHeartBeat(timeout.taskId, fixture.time.now);

            fixture.time.now = microseconds{ 10'000'000 } + timeout.timeout;
            fixture.watchDog.CheckTimeouts();
            CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 0u);

            fixture.time.now += microseconds{ 1 };
            fixture.watchDog.CheckTimeouts();
            CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 1u);
            CHECK(fixture.stringUtilities.copiedTexts[0] == timeout.message);
        }
    }

    TEST(M00WatchDog, ResetClearsTimestampsAndReportedTimeouts)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 5'000'000 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 7u);
        fixture.stringUtilities.copiedTexts.clear();

        fixture.time.now = microseconds{ 10'000'000 };
        fixture.watchDog.Reset();

        fixture.time.now = microseconds{ 10'200'001 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 1u);
        CHECK(fixture.stringUtilities.copiedTexts[0] ==
            "LedStripsTask heartbeat timeout");

        fixture.time.now = microseconds{ 11'000'001 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(fixture.stringUtilities.copiedTexts.size(), 7u);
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
            fixture.stringUtilities.copiedTexts.begin() + 1,
            fixture.stringUtilities.copiedTexts.end());
        CHECK(actualTail == expectedTail);
    }

    TEST(M00WatchDog, CheckTimeoutsCallsRecoveryActionOncePerTimedOutTask)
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
        CHECK(recoveredTasks == expected);

        fixture.time.now = microseconds{ 10'000'000 };
        fixture.watchDog.CheckTimeouts();
        CHECK(recoveredTasks == expected);
    }

    TEST(M00WatchDog, SendHeartBeatWritesCurrentTimeToDiagnosticsQueue)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 123'456 };

        fixture.watchDog.SendHeartBeat(ETaskId::LedStripsTask);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const auto& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == M30::Diagnostics::DiagnosticsQueue::Message::EType::HeartBeat);
        CHECK(message.heartBeat.header.taskId == ETaskId::LedStripsTask);
        CHECK(message.heartBeat.header.timeStamp == microseconds{ 123'456 });
    }
}

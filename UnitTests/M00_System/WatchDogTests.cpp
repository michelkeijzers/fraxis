// @file WatchDogTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M00TestDoubles.hpp"
#include "M00_System/DiagnosticsManager.hpp"
#include "M00_System/WatchDog.hpp"
#include "M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "M30_Messages/Diagnostics/DiagnosticsQueue.hpp"

#include <chrono>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using std::chrono::microseconds;
    using ETaskId = M30::Types::ETaskId;

    // NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables)
    std::vector<ETaskId> recoveredTasks;
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables)
    std::vector<ETaskId> restartedTasks;

    constexpr auto FIVE_SECONDS = microseconds{5'000'000};
    constexpr auto SEVEN_SECONDS = microseconds{7'000'000};
    constexpr auto NINE_SECONDS = microseconds{9'000'000};
    constexpr auto TEN_SECONDS = microseconds{10'000'000};
    constexpr auto ELEVEN_SECONDS = microseconds{11'000'001};
    constexpr auto HALF_SECOND = microseconds{500'000};
    constexpr auto HALF_SECOND_PLUS_ONE = microseconds{500'001};
    constexpr auto ONE_SECOND_PLUS_TWO = microseconds{1'000'002};
    constexpr auto TEN_SECONDS_PLUS_HALF = microseconds{10'500'001};

    void RecordRecovery(ETaskId taskId)
    {
        recoveredTasks.push_back(taskId);
    }

    void RecordRestart(ETaskId taskId) { restartedTasks.push_back(taskId); }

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
        ut::MockUartService uart;
        M00::DiagnosticsManager manager{ assertMock, stringUtilities, uart };
        M00::WatchDog watchDog;

        explicit WatchDogFixture(
            M00::WatchDog::RecoveryAction recoveryAction = nullptr,
            M00::WatchDog::RestartAction restartAction = nullptr)
            : watchDog(manager, writer, time, assertMock,
                       std::move(recoveryAction), std::move(restartAction))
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

    TEST(M00WatchDog, HeartbeatTimeoutConstantsMatchDesign)
    {
        CHECK_EQ(M00::WatchDog::APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        CHECK_EQ(M00::WatchDog::DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        CHECK_EQ(M00::WatchDog::I2C_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        CHECK_EQ(M00::WatchDog::LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US.count(),
                 500'000);
        CHECK_EQ(M00::WatchDog::PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
        CHECK_EQ(M00::WatchDog::SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US.count(),
            1'000'000);
        CHECK_EQ(M00::WatchDog::SPI_TASK_HEARTBEAT_TIMEOUT_US.count(), 1'000'000);
    }

    TEST(M00WatchDog, CheckTimeoutsUsesStrictBoundaryForLedStrips)
    {
        WatchDogFixture fixture;

        fixture.time.now = HALF_SECOND;
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(SentLogTexts(fixture.uart).size(), 0u);

        fixture.time.now = HALF_SECOND_PLUS_ONE;
        fixture.watchDog.CheckTimeouts();
        const std::vector<std::string> texts = SentLogTexts(fixture.uart);
        CHECK_EQ(texts.size(), 1U);
        CHECK(texts[0] == "LedStripsTask heartbeat timeout");
    }

    TEST(M00WatchDog, CheckTimeoutsReportsAllTasksOnce)
    {
        WatchDogFixture fixture;
        const std::vector<TaskTimeout> timeouts = TaskTimeouts();

        fixture.time.now = microseconds{ 1'000'001 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(SentLogTexts(fixture.uart).size(), 7u);

        std::vector<std::string> expectedMessages;
        expectedMessages.reserve(timeouts.size());
        for (const TaskTimeout& timeout : timeouts)
        {
            expectedMessages.emplace_back(timeout.message);
        }
        CHECK(SentLogTexts(fixture.uart) == expectedMessages);
        CHECK_EQ(fixture.assertMock.isNotNullptrCalls, 7);

        fixture.time.now = ONE_SECOND_PLUS_TWO;
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(SentLogTexts(fixture.uart).size(), 7u);
    }

    void CheckHeartBeatResetsTimeoutForTask(const TaskTimeout &timeout)
    {
        WatchDogFixture fixture;
        fixture.time.now = FIVE_SECONDS;
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(SentLogTexts(fixture.uart).size(), 7U);
        fixture.uart.sentData.clear();

        fixture.time.now = TEN_SECONDS;
        fixture.watchDog.OnHeartBeat(timeout.taskId, fixture.time.now);

        fixture.time.now = TEN_SECONDS + timeout.timeout;
        fixture.watchDog.CheckTimeouts();
        std::vector<std::string> targetTexts;
        for (const std::string &text : SentLogTexts(fixture.uart))
        {
            if (text.starts_with(timeout.message))
            {
                targetTexts.push_back(text);
            }
        }
        CHECK(targetTexts.empty());

        fixture.uart.sentData.clear();
        fixture.time.now += microseconds{1};
        fixture.watchDog.CheckTimeouts();
        const std::vector<std::string> texts = SentLogTexts(fixture.uart);
        CHECK_EQ(texts.size(), 1U);
        CHECK(texts[0] == timeout.message);
    }

    TEST(M00WatchDog, OnHeartBeatClearsTimeoutAndUpdatesTimestampForEveryTask)
    {
        for (const TaskTimeout &timeout : TaskTimeouts())
        {
            CheckHeartBeatResetsTimeoutForTask(timeout);
        }
    }

    TEST(M00WatchDog, ResetClearsTimestampsAndReportedTimeouts)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 5'000'000 };
        fixture.watchDog.CheckTimeouts();
        CHECK_EQ(SentLogTexts(fixture.uart).size(), 7u);
        fixture.uart.sentData.clear();

        fixture.time.now = microseconds{ 10'000'000 };
        fixture.watchDog.Reset();

        fixture.time.now = TEN_SECONDS_PLUS_HALF;
        fixture.watchDog.CheckTimeouts();
        std::vector<std::string> texts = SentLogTexts(fixture.uart);
        CHECK_EQ(texts.size(), 1U);
        CHECK(texts[0] == "LedStripsTask heartbeat timeout");

        fixture.time.now = microseconds{ 11'000'001 };
        fixture.watchDog.CheckTimeouts();
        texts = SentLogTexts(fixture.uart);
        CHECK_EQ(texts.size(), 7u);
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
        CHECK(actualTail == expectedTail);
    }

    TEST(M00WatchDog, FirstMissLogsErrorWithoutRecoveryOrRestart)
    {
        recoveredTasks.clear();
        restartedTasks.clear();
        WatchDogFixture fixture{RecordRecovery, RecordRestart};

        fixture.time.now = FIVE_SECONDS;
        fixture.watchDog.CheckTimeouts();

        CHECK_EQ(SentLogTexts(fixture.uart).size(), 7U);
        CHECK(recoveredTasks.empty());
        CHECK(restartedTasks.empty());
    }

    TEST(M00WatchDog, SecondMissTriesRecoveryOncePerTimedOutTask)
    {
        recoveredTasks.clear();
        restartedTasks.clear();
        WatchDogFixture fixture{RecordRecovery, RecordRestart};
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

        fixture.time.now = FIVE_SECONDS;
        fixture.watchDog.CheckTimeouts();
        fixture.uart.sentData.clear();

        fixture.time.now = SEVEN_SECONDS;
        fixture.watchDog.CheckTimeouts();

        const std::vector<std::string> texts = SentLogTexts(fixture.uart);
        CHECK_EQ(texts.size(), 7U);
        for (const std::string &text : texts)
        {
            CHECK(text.find("recovery attempt") != std::string::npos);
        }
        CHECK(recoveredTasks == expected);
        CHECK(restartedTasks.empty());

        fixture.time.now = NINE_SECONDS;
        fixture.watchDog.CheckTimeouts();
        CHECK(recoveredTasks == expected);
    }

    TEST(M00WatchDog, ThirdMissRestartsWithCausingTaskAndHeartBeatResetsMisses)
    {
        recoveredTasks.clear();
        restartedTasks.clear();
        WatchDogFixture fixture{RecordRecovery, RecordRestart};
        const std::vector<ETaskId> expected = {
            ETaskId::ApplicationsTask,
            ETaskId::DiagnosticsTask,
            ETaskId::I2cTask,
            ETaskId::LedStripsTask,
            ETaskId::PassiveBuzzerTask,
            ETaskId::SevenSegmentsDisplaysTask,
            ETaskId::SpiTask};

        for (const microseconds now : {FIVE_SECONDS, SEVEN_SECONDS})
        {
            fixture.time.now = now;
            fixture.watchDog.CheckTimeouts();
        }
        fixture.uart.sentData.clear();

        fixture.time.now = NINE_SECONDS;
        fixture.watchDog.CheckTimeouts();

        const std::vector<std::string> texts = SentLogTexts(fixture.uart);
        CHECK_EQ(texts.size(), 7U);
        CHECK(texts[0].find("ApplicationsTask heartbeat timeout") !=
              std::string::npos);
        CHECK(texts[0].find("restart after 3 misses") != std::string::npos);
        CHECK(recoveredTasks == expected);
        CHECK(restartedTasks == expected);

        fixture.watchDog.CheckTimeouts();
        CHECK(restartedTasks == expected);

        fixture.time.now = TEN_SECONDS;
        fixture.watchDog.OnHeartBeat(ETaskId::ApplicationsTask,
                                     fixture.time.now);
        fixture.uart.sentData.clear();
        fixture.time.now = ELEVEN_SECONDS;
        fixture.watchDog.CheckTimeouts();
        const std::vector<std::string> resetTexts = SentLogTexts(fixture.uart);
        CHECK(!resetTexts.empty());
        CHECK(resetTexts[0] == "ApplicationsTask heartbeat timeout");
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

    TEST(M00WatchDog, StackDataIntervalConstantMatchesDesign)
    {
        CHECK_EQ(M00::WatchDog::STACK_DATA_INTERVAL_US.count(), 1'000'000);
    }

    TEST(M00WatchDog, SendStackDataWritesStackDataOncePerSecond)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };

        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const auto& message = fixture.rtosQueue.sent.back();
        CHECK(message.type == M30::Diagnostics::DiagnosticsQueue::Message::EType::StackData);
        CHECK(message.stackData.header.taskId == ETaskId::I2cTask);
        CHECK(message.stackData.header.timeStamp == microseconds{ 1'000'000 });
        CHECK_EQ(message.stackData.freeBytes, 1536u);

        fixture.time.now = microseconds{ 1'999'999 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 2048);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);

        fixture.time.now = microseconds{ 2'000'000 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 2048);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 2u);
        const auto& second = fixture.rtosQueue.sent.back();
        CHECK(second.stackData.header.taskId == ETaskId::I2cTask);
        CHECK(second.stackData.header.timeStamp == microseconds{ 2'000'000 });
        CHECK_EQ(second.stackData.freeBytes, 2048u);
    }

    TEST(M00WatchDog, SendStackDataUsesOneIntervalPerTask)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };

        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        fixture.watchDog.SendStackData(ETaskId::SpiTask, 2048);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 2u);
        CHECK(fixture.rtosQueue.sent[0].stackData.header.taskId == ETaskId::I2cTask);
        CHECK(fixture.rtosQueue.sent[1].stackData.header.taskId == ETaskId::SpiTask);

        fixture.time.now = microseconds{ 1'000'001 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        fixture.watchDog.SendStackData(ETaskId::SpiTask, 2048);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 2u);
    }

    TEST(M00WatchDog, ResetRestartsStackDataInterval)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);

        fixture.time.now = microseconds{ 1'500'000 };
        fixture.watchDog.Reset();
        fixture.time.now = microseconds{ 2'000'000 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);

        fixture.time.now = microseconds{ 2'500'000 };
        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 2u);
    }

    TEST(M00WatchDog, QueueDataIntervalConstantMatchesDesign)
    {
        CHECK_EQ(M00::WatchDog::QUEUE_DATA_INTERVAL_US.count(), 1'000'000);
    }

    TEST(M00WatchDog, MakeQueueDataReadsFilledAndDroppedFromQueue)
    {
        ut::CapturingDiagnosticsRtosQueue queueRtos;
        M30::Queue rawQueue{ queueRtos };
        queueRtos.incoming.push_back({});
        queueRtos.incoming.push_back({});
        rawQueue.CountDroppedMessage();
        rawQueue.CountDroppedMessage();
        rawQueue.CountDroppedMessage();

        const M00::WatchDog::TaskQueueInfo queueInfo{ "I2CI", 25 };
        const M00::WatchDog::QueueData data =
            M00::WatchDog::MakeQueueData(queueInfo, rawQueue);

        CHECK(std::string(data.queueName) == "I2CI");
        CHECK_EQ(data.filled, 2u);
        CHECK_EQ(data.capacity, 25u);
        CHECK_EQ(data.dropped, 3u);
    }

    TEST(M00WatchDog, SendQueueDataWritesOncePerSecondForEachQueue)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };
        const M00::WatchDog::QueueData queues[] =
        {
            { "I2CI", 2, 25, 1 },
            { "SPII", 3, 25, 4 }
        };

        fixture.watchDog.SendQueueData(ETaskId::ApplicationsTask, queues);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 2u);
        const auto& first = fixture.rtosQueue.sent[0];
        CHECK(first.type == M30::Diagnostics::DiagnosticsQueue::Message::EType::QueueData);
        CHECK(first.queueData.header.taskId == ETaskId::ApplicationsTask);
        CHECK(first.queueData.header.timeStamp == microseconds{ 1'000'000 });
        CHECK(std::string(first.queueData.queueName.data()) == "I2CI");
        CHECK_EQ(first.queueData.filled, 2u);
        CHECK_EQ(first.queueData.capacity, 25u);
        CHECK_EQ(first.queueData.dropped, 1u);
        const auto& second = fixture.rtosQueue.sent[1];
        CHECK(std::string(second.queueData.queueName.data()) == "SPII");
        CHECK_EQ(second.queueData.filled, 3u);
        CHECK_EQ(second.queueData.capacity, 25u);
        CHECK_EQ(second.queueData.dropped, 4u);

        fixture.time.now = microseconds{ 1'999'999 };
        fixture.watchDog.SendQueueData(ETaskId::ApplicationsTask, queues);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 2u);

        fixture.time.now = microseconds{ 2'000'000 };
        fixture.watchDog.SendQueueData(ETaskId::ApplicationsTask, queues);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 4u);
    }

    TEST(M00WatchDog, ResetRestartsQueueDataInterval)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 1'000'000 };
        const M00::WatchDog::QueueData queues[] = { { "DIAG", 0, 64, 0 } };
        fixture.watchDog.SendQueueData(ETaskId::DiagnosticsTask, queues);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);

        fixture.time.now = microseconds{ 1'500'000 };
        fixture.watchDog.Reset();
        fixture.time.now = microseconds{ 2'000'000 };
        fixture.watchDog.SendQueueData(ETaskId::DiagnosticsTask, queues);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);

        fixture.time.now = microseconds{ 2'500'000 };
        fixture.watchDog.SendQueueData(ETaskId::DiagnosticsTask, queues);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 2u);
    }

    TEST(M00WatchDog, ApplicationDataIntervalConstantMatchesDesign)
    {
        CHECK_EQ(M00::WatchDog::APPLICATION_DATA_INTERVAL_US.count(), 1'000'000);
    }

    TEST(M00WatchDog, SendApplicationDataSendsOnChangeThenOncePerSecond)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 0 };
        fixture.watchDog.SendApplicationData(
            "Pong", M30::Types::EApplicationState::Running);

        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        const auto& first = fixture.rtosQueue.sent[0];
        CHECK(first.type == M30::Diagnostics::DiagnosticsQueue::Message::EType::ApplicationData);
        CHECK(first.applicationData.header.taskId == ETaskId::ApplicationsTask);
        CHECK(first.applicationData.header.timeStamp == microseconds{ 0 });
        CHECK(std::string(first.applicationData.appName.data()) == "Pong");
        CHECK(first.applicationData.state == M30::Types::EApplicationState::Running);
        CHECK_EQ(first.applicationData.timeInStateMs, 0u);

        fixture.time.now = microseconds{ 999'999 };
        fixture.watchDog.SendApplicationData(
            "Pong", M30::Types::EApplicationState::Running);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);

        fixture.time.now = microseconds{ 1'000'000 };
        fixture.watchDog.SendApplicationData(
            "Pong", M30::Types::EApplicationState::Running);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 2u);
        const auto& second = fixture.rtosQueue.sent[1];
        CHECK(second.applicationData.header.timeStamp == microseconds{ 1'000'000 });
        CHECK_EQ(second.applicationData.timeInStateMs, 1000u);

        fixture.time.now = microseconds{ 1'500'000 };
        fixture.watchDog.SendApplicationData(
            "Pong", M30::Types::EApplicationState::Paused);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 3u);
        const auto& third = fixture.rtosQueue.sent[2];
        CHECK(third.applicationData.state == M30::Types::EApplicationState::Paused);
        CHECK_EQ(third.applicationData.timeInStateMs, 0u);

        fixture.time.now = microseconds{ 2'000'000 };
        fixture.watchDog.SendApplicationData(
            "Pong", M30::Types::EApplicationState::Paused);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 3u);

        fixture.time.now = microseconds{ 2'500'000 };
        fixture.watchDog.SendApplicationData(
            "Pong", M30::Types::EApplicationState::Paused);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 4u);
        CHECK_EQ(fixture.rtosQueue.sent.back().applicationData.timeInStateMs, 1000u);

        fixture.time.now = microseconds{ 2'600'000 };
        fixture.watchDog.SendApplicationData(
            "AutoRun", M30::Types::EApplicationState::Running);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 5u);
        const auto& last = fixture.rtosQueue.sent.back();
        CHECK(std::string(last.applicationData.appName.data()) == "AutoRun");
        CHECK(last.applicationData.state == M30::Types::EApplicationState::Running);
        CHECK_EQ(last.applicationData.timeInStateMs, 0u);
    }

    TEST(M00WatchDog, ResetRestartsApplicationData)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 0 };
        fixture.watchDog.SendApplicationData(
            "Menu", M30::Types::EApplicationState::Running);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);

        fixture.time.now = microseconds{ 500'000 };
        fixture.watchDog.Reset();
        fixture.time.now = microseconds{ 1'000'000 };
        fixture.watchDog.SendApplicationData(
            "Menu", M30::Types::EApplicationState::Running);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 2u);
        CHECK_EQ(fixture.rtosQueue.sent.back().applicationData.timeInStateMs, 0u);
    }

    TEST(M00WatchDog, SendRegisteredTaskInfoWritesTaskFactsWithCurrentTime)
    {
        WatchDogFixture fixture;
        fixture.time.now = microseconds{ 123'000 };
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            { "I2CI", 25 },
            { "SPII", 25 }
        };

        fixture.watchDog.RegisterTaskInfo(
            ETaskId::ApplicationsTask, 3, 1, 16384, queues);
        CHECK(fixture.rtosQueue.sent.empty());
        fixture.watchDog.SendRegisteredTaskInfo();

        CHECK_EQ(fixture.rtosQueue.sent.size(), 5u);
        const std::pair<std::string, std::string> expected[] =
        {
            { "priority", "3" },
            { "core", "1" },
            { "stackTotal", "16384" },
            { "queue", "I2CI,25" },
            { "queue", "SPII,25" }
        };
        for (std::size_t index = 0u; index < 5u; ++index)
        {
            const auto& message = fixture.rtosQueue.sent[index];
            CHECK(message.type == M30::Diagnostics::DiagnosticsQueue::Message::EType::Info);
            CHECK(message.info.header.taskId == ETaskId::ApplicationsTask);
            CHECK(message.info.header.timeStamp == microseconds{ 123'000 });
            CHECK(std::string(message.info.key.data()) == expected[index].first);
            CHECK(std::string(message.info.value.data()) == expected[index].second);
        }
    }

    TEST(M00WatchDog, RegisterTaskInfoReportsErrorForEleventhTask)
    {
        WatchDogFixture fixture;
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            { "I2CI", 25 }
        };
        for (int index = 0; index < 10; ++index)
        {
            fixture.watchDog.RegisterTaskInfo(
                ETaskId::I2cTask, 3, 1, 4096, queues);
        }
        CHECK_EQ(fixture.assertMock.failCalls, 0);

        bool failed = false;
        try
        {
            fixture.watchDog.RegisterTaskInfo(
                ETaskId::I2cTask, 3, 1, 4096, queues);
        }
        catch (const std::runtime_error& error)
        {
            failed = true;
            CHECK(std::string(error.what()) ==
                "Too many task info registrations (max 10)");
        }
        CHECK(failed);
        CHECK_EQ(fixture.assertMock.failCalls, 1);
        CHECK(fixture.assertMock.lastFailMessage ==
            "Too many task info registrations (max 10)");

        fixture.watchDog.SendRegisteredTaskInfo();
        CHECK_EQ(fixture.rtosQueue.sent.size(), 40u);
    }

    TEST(M00WatchDog, RegisterTaskInfoReportsErrorWhenInfoFactsDoNotFitQueue)
    {
        WatchDogFixture fixture;
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            { "Q1", 1 },
            { "Q2", 2 },
            { "Q3", 3 },
            { "Q4", 4 }
        };
        constexpr int TASK_COUNT_THAT_FITS = 7;
        for (int index = 0; index < TASK_COUNT_THAT_FITS; ++index)
        {
            fixture.watchDog.RegisterTaskInfo(
                ETaskId::I2cTask, 3, 1, 4096, queues);
        }
        CHECK_EQ(fixture.assertMock.failCalls, 0);

        bool failed = false;
        try
        {
            fixture.watchDog.RegisterTaskInfo(
                ETaskId::I2cTask, 3, 1, 4096, queues);
        }
        catch (const std::runtime_error& error)
        {
            failed = true;
            CHECK(std::string(error.what()) ==
                "Too many info facts for the diagnostics queue");
        }
        CHECK(failed);
        CHECK_EQ(fixture.assertMock.failCalls, 1);
        CHECK(fixture.assertMock.lastFailMessage ==
            "Too many info facts for the diagnostics queue");

        fixture.watchDog.SendRegisteredTaskInfo();
        CHECK_EQ(fixture.rtosQueue.sent.size(), 49U);
    }

    TEST(M00WatchDog, RegisterTaskInfoReportsErrorForFifthQueue)
    {
        WatchDogFixture fixture;
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            { "Q1", 1 },
            { "Q2", 2 },
            { "Q3", 3 },
            { "Q4", 4 },
            { "Q5", 5 }
        };

        bool failed = false;
        try
        {
            fixture.watchDog.RegisterTaskInfo(
                ETaskId::ApplicationsTask, 3, 1, 16384, queues);
        }
        catch (const std::runtime_error& error)
        {
            failed = true;
            CHECK(std::string(error.what()) ==
                "Too many task queues (max 4)");
        }
        CHECK(failed);
        CHECK_EQ(fixture.assertMock.failCalls, 1);
        CHECK(fixture.assertMock.lastFailMessage ==
            "Too many task queues (max 4)");

        fixture.watchDog.SendRegisteredTaskInfo();
        CHECK(fixture.rtosQueue.sent.empty());
    }

    TEST(M00WatchDog, RegisterTaskInfoReportsErrorForLongQueueName)
    {
        WatchDogFixture fixture;
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            { "TOOLONG", 10 }
        };

        bool failed = false;
        try
        {
            fixture.watchDog.RegisterTaskInfo(
                ETaskId::I2cTask, 3, 1, 4096, queues);
        }
        catch (const std::runtime_error& error)
        {
            failed = true;
            CHECK(std::string(error.what()) ==
                "Task queue name too long (max 4)");
        }
        CHECK(failed);
        CHECK_EQ(fixture.assertMock.failCalls, 1);
        CHECK(fixture.assertMock.lastFailMessage ==
            "Task queue name too long (max 4)");

        fixture.watchDog.SendRegisteredTaskInfo();
        CHECK(fixture.rtosQueue.sent.empty());
    }

    TEST(M00WatchDog, SendStackDataReachesUartAsKLine)
    {
        WatchDogFixture fixture;
        M00::Queues::DiagnosticsQueueReader reader{
            fixture.queue, fixture.watchDog, fixture.manager,
            fixture.assertMock, fixture.logMock, fixture.stringUtilities };
        fixture.time.now = microseconds{ 1'000'000 };

        fixture.watchDog.SendStackData(ETaskId::I2cTask, 1536);
        CHECK_EQ(fixture.rtosQueue.sent.size(), 1u);
        fixture.rtosQueue.incoming.push_back(fixture.rtosQueue.sent.back());
        while (reader.HandleMessage())
        {
            // Handle all messages until the queue is empty.
        }

        CHECK_EQ(fixture.uart.sentData.size(), 1u);
        CHECK(LineToString(fixture.uart.sentData[0]) == "#K|I2C|1000|1536*1C\n");
    }
}

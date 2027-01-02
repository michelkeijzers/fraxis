// @file WatchDog.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "WatchDog.hpp"
#include "../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../M30_Messages/Queue.hpp"
#include "../M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "../M90_Utilities/Time/TimeUtilities.hpp"
#include "DiagnosticsManager.hpp"
#include "Queues/DiagnosticsQueueWriter.hpp"
#include <algorithm>
#include <array>
#include <cstdio>
#include <utility>

namespace M00
{
    const std::chrono::microseconds WatchDog::APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::I2C_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds
        WatchDog::LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US =
            std::chrono::microseconds(500'000); // 500 milliseconds
    const std::chrono::microseconds WatchDog::PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::SPI_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::STACK_DATA_INTERVAL_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::QUEUE_DATA_INTERVAL_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::APPLICATION_DATA_INTERVAL_US =
        std::chrono::microseconds(1'000'000); // 1 second

    WatchDog::WatchDog(
        DiagnosticsManager &diagnosticsManager,
        M00::Queues::DiagnosticsQueueWriter &diagnosticsQueueWriter,
        M90::Time::ITimeUtilities &timeUtilities, M90::Assert::IAssert &assert,
        // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
        RecoveryAction recoveryAction, RestartAction restartAction)
        : _diagnosticsManager(diagnosticsManager),
          _diagnosticsQueueWriter(diagnosticsQueueWriter),
          _timeUtilities(timeUtilities), _assert(assert),
          _recoveryAction(std::move(recoveryAction)),
          _restartAction(std::move(restartAction)),
          _lastApplicationsTaskHeartBeatTimeStamp(
              timeUtilities.GetCurrentTimeInUs()),
          _lastDiagnosticsTaskHeartBeatTimeStamp(
              timeUtilities.GetCurrentTimeInUs()),
          _lastI2cTaskHeartBeatTimeStamp(timeUtilities.GetCurrentTimeInUs()),
          _lastLedStripsTaskHeartBeatTimeStamp(
              timeUtilities.GetCurrentTimeInUs()),
          _lastPassiveBuzzerTaskHeartBeatTimeStamp(
              timeUtilities.GetCurrentTimeInUs()),
          _lastSevenSegmentsDisplaysTaskHeartBeatTimeStamp(
              timeUtilities.GetCurrentTimeInUs()),
          _lastSpiTaskHeartBeatTimeStamp(timeUtilities.GetCurrentTimeInUs()),
          _lastStackDataTimeStamps{}, _lastQueueDataTimeStamps{},
          _lastApplicationName(),
          _lastApplicationState(M30::Types::EApplicationState::Idle),
          _applicationStateSince(timeUtilities.GetCurrentTimeInUs()),
          _lastApplicationDataTimeStamp(timeUtilities.GetCurrentTimeInUs())
    {
        _lastStackDataTimeStamps.fill(timeUtilities.GetCurrentTimeInUs());
        _lastQueueDataTimeStamps.fill(timeUtilities.GetCurrentTimeInUs());
    }

    void WatchDog::Reset()
    {
        const std::chrono::microseconds now = _timeUtilities.GetCurrentTimeInUs();

        _lastApplicationsTaskHeartBeatTimeStamp = now;
        _lastDiagnosticsTaskHeartBeatTimeStamp = now;
        _lastI2cTaskHeartBeatTimeStamp = now;
        _lastLedStripsTaskHeartBeatTimeStamp = now;
        _lastPassiveBuzzerTaskHeartBeatTimeStamp = now;
        _lastSevenSegmentsDisplaysTaskHeartBeatTimeStamp = now;
        _lastSpiTaskHeartBeatTimeStamp = now;
        _lastStackDataTimeStamps.fill(now);
        _lastQueueDataTimeStamps.fill(now);
        _lastApplicationName.fill('\0');
        _lastApplicationState = M30::Types::EApplicationState::Idle;
        _applicationStateSince = now;
        _lastApplicationDataTimeStamp = now;
        _hasApplicationData = false;

        _consecutiveMissCounts.fill(0U);
        _lastTimeoutTimeStamps.fill(std::chrono::microseconds{0});
    }

    void WatchDog::SendHeartBeat(
        M30::Types::ETaskId taskId)
    {
        _diagnosticsQueueWriter.SendHeartBeat(
            taskId, _timeUtilities.GetCurrentTimeInUs());
    }

    void WatchDog::SendStackData(
        M30::Types::ETaskId taskId,
        uint32_t freeBytes)
    {
        const std::chrono::microseconds now = _timeUtilities.GetCurrentTimeInUs();
        const std::size_t taskIndex = static_cast<std::size_t>(taskId);
        if (taskIndex >= _lastStackDataTimeStamps.size())
        {
            return;
        }
        if (now - _lastStackDataTimeStamps[taskIndex] < STACK_DATA_INTERVAL_US)
        {
            return;
        }
        _lastStackDataTimeStamps[taskIndex] = now;
        _diagnosticsQueueWriter.SendStackData(taskId, now, freeBytes);
    }

    /* static */ WatchDog::QueueData WatchDog::MakeQueueData(
        const TaskQueueInfo& queueInfo,
        M30::Queue& queue)
    {
        return
        {
            queueInfo.queueName,
            static_cast<uint16_t>(queue.GetRtosQueue().MessagesWaiting()),
            queueInfo.capacity,
            queue.GetDroppedMessageCount()
        };
    }

    void WatchDog::SendQueueData(
        M30::Types::ETaskId taskId,
        std::span<const QueueData> queues)
    {
        const std::chrono::microseconds now = _timeUtilities.GetCurrentTimeInUs();
        const std::size_t taskIndex = static_cast<std::size_t>(taskId);
        if (taskIndex >= _lastQueueDataTimeStamps.size())
        {
            return;
        }
        if (now - _lastQueueDataTimeStamps[taskIndex] < QUEUE_DATA_INTERVAL_US)
        {
            return;
        }
        _lastQueueDataTimeStamps[taskIndex] = now;
        for (const QueueData& queue : queues)
        {
            _diagnosticsQueueWriter.SendQueueData(
                taskId, now, queue.queueName, queue.filled, queue.capacity,
                queue.dropped);
        }
    }

    void WatchDog::SendApplicationData(
        std::string_view appName,
        M30::Types::EApplicationState state)
    {
        const std::chrono::microseconds now = _timeUtilities.GetCurrentTimeInUs();
        constexpr std::size_t MAX_APP_NAME_CHARACTERS =
            static_cast<std::size_t>(
                M30::Diagnostics::DiagnosticsQueue::MAX_APP_NAME_LENGTH) -
            1U;
        const std::string_view boundedAppName =
            appName.substr(0U, MAX_APP_NAME_CHARACTERS);
        const bool changed =
            !_hasApplicationData ||
            (boundedAppName != std::string_view(_lastApplicationName.data())) ||
            (state != _lastApplicationState);
        if (changed)
        {
            _lastApplicationName.fill('\0');
            std::copy(boundedAppName.begin(), boundedAppName.end(),
                      _lastApplicationName.begin());
            _lastApplicationState = state;
            _applicationStateSince = now;
            _hasApplicationData = true;
        }
        if (!changed &&
            (now - _lastApplicationDataTimeStamp <
                APPLICATION_DATA_INTERVAL_US))
        {
            return;
        }
        _lastApplicationDataTimeStamp = now;
        const auto elapsedUs =
            (now - _applicationStateSince).count();
        const uint32_t timeInStateMs =
            static_cast<uint32_t>(elapsedUs / 1000);
        _diagnosticsQueueWriter.SendApplicationData(
            M30::Types::ETaskId::ApplicationsTask,
            now,
            appName,
            state,
            timeInStateMs);
    }

    void WatchDog::RegisterTaskInfo(
        M30::Types::ETaskId taskId,
        uint8_t priority,
        uint8_t core,
        uint16_t stackTotal,
        std::span<const TaskQueueInfo> queues)
    {
        if (_registeredTaskInfoCount >= MAX_TASK_INFO_COUNT)
        {
            _assert.Fail(
                M30::Types::ETaskId::System,
                "Too many task info registrations (max 10)");
            return;
        }
        if (queues.size() > MAX_TASK_QUEUE_COUNT)
        {
            _assert.Fail(
                M30::Types::ETaskId::System,
                "Too many task queues (max 4)");
            return;
        }
        for (const TaskQueueInfo& queue : queues)
        {
            if (queue.queueName == nullptr)
            {
                _assert.Fail(
                    M30::Types::ETaskId::System,
                    "Task queue name is missing");
                return;
            }
            const std::string_view queueName{ queue.queueName };
            if (queueName.size() > MAX_QUEUE_NAME_LENGTH)
            {
                _assert.Fail(
                    M30::Types::ETaskId::System,
                    "Task queue name too long (max 4)");
                return;
            }
        }

        constexpr std::size_t BASE_FACTS_PER_TASK = 3u;
        std::size_t factCount =
            M30::Diagnostics::DiagnosticsQueue::SYSTEM_INFO_FACT_COUNT;
        for (uint8_t index = 0u; index < _registeredTaskInfoCount; ++index)
        {
            factCount += BASE_FACTS_PER_TASK +
                static_cast<std::size_t>(
                    _registeredTaskInfos[index].queueCount);
        }
        factCount += BASE_FACTS_PER_TASK + queues.size();
        if (factCount > static_cast<std::size_t>(
            M30::Diagnostics::DiagnosticsQueue::MESSAGE_QUEUE_LENGTH))
        {
            _assert.Fail(
                M30::Types::ETaskId::System,
                "Too many info facts for the diagnostics queue");
            return;
        }

        RegisteredTaskInfo& info =
            _registeredTaskInfos[_registeredTaskInfoCount];
        info.taskId = taskId;
        info.priority = priority;
        info.core = core;
        info.stackTotal = stackTotal;
        info.queueCount = 0;
        for (const TaskQueueInfo& queue : queues)
        {
            RegisteredTaskQueue& registeredQueue =
                info.queues[info.queueCount];
            std::size_t index = 0u;
            while (queue.queueName[index] != '\0')
            {
                registeredQueue.queueName[index] = queue.queueName[index];
                ++index;
            }
            registeredQueue.queueName[index] = '\0';
            registeredQueue.capacity = queue.capacity;
            ++info.queueCount;
        }
        ++_registeredTaskInfoCount;
    }

    void WatchDog::SendRegisteredTaskInfo()
    {
        const std::chrono::microseconds now =
            _timeUtilities.GetCurrentTimeInUs();
        char value[24]{};
        for (uint8_t infoIndex = 0u;
            infoIndex < _registeredTaskInfoCount; ++infoIndex)
        {
            const RegisteredTaskInfo& info =
                _registeredTaskInfos[infoIndex];
            std::snprintf(value, sizeof(value), "%u",
                static_cast<unsigned>(info.priority));
            _diagnosticsQueueWriter.SendInfo(
                info.taskId, now, "priority", value);
            std::snprintf(value, sizeof(value), "%u",
                static_cast<unsigned>(info.core));
            _diagnosticsQueueWriter.SendInfo(
                info.taskId, now, "core", value);
            std::snprintf(value, sizeof(value), "%u",
                static_cast<unsigned>(info.stackTotal));
            _diagnosticsQueueWriter.SendInfo(
                info.taskId, now, "stackTotal", value);
            for (uint8_t queueIndex = 0u;
                queueIndex < info.queueCount; ++queueIndex)
            {
                const RegisteredTaskQueue& queue =
                    info.queues[queueIndex];
                std::snprintf(value, sizeof(value), "%s,%u",
                    queue.queueName.data(),
                    static_cast<unsigned>(queue.capacity));
                _diagnosticsQueueWriter.SendInfo(
                    info.taskId, now, "queue", value);
            }
        }
    }

    void WatchDog::OnHeartBeat(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp)
    {
        using enum M30::Types::ETaskId;
        switch (taskId)
        {
            case ApplicationsTask:
                _lastApplicationsTaskHeartBeatTimeStamp = timeStamp;
                break;

            case DiagnosticsTask:
                _lastDiagnosticsTaskHeartBeatTimeStamp = timeStamp;
                break;

            case I2cTask:
                _lastI2cTaskHeartBeatTimeStamp = timeStamp;
                break;

            case LedStripsTask:
                _lastLedStripsTaskHeartBeatTimeStamp = timeStamp;
                break;

            case PassiveBuzzerTask:
                _lastPassiveBuzzerTaskHeartBeatTimeStamp = timeStamp;
                break;

            case SevenSegmentsDisplaysTask:
                _lastSevenSegmentsDisplaysTaskHeartBeatTimeStamp = timeStamp;
                break;

            case SpiTask:
                _lastSpiTaskHeartBeatTimeStamp = timeStamp;
                break;

            default:
                break;
            }
            const auto taskIndex = static_cast<std::size_t>(taskId);
            if (taskIndex < _consecutiveMissCounts.size())
            {
                // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-constant-array-index)
                _consecutiveMissCounts[taskIndex] = 0U;
                // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-constant-array-index)
                _lastTimeoutTimeStamps[taskIndex] =
                    std::chrono::microseconds{0};
            }
    }

    void WatchDog::ReportTimeout(M30::Types::ETaskId taskId,
                                 std::chrono::microseconds currentTime,
                                 uint8_t missCount, const char *message)
    {
        constexpr std::size_t MAX_TIMEOUT_TEXT_LENGTH = 128U;
        std::array<char, MAX_TIMEOUT_TEXT_LENGTH> text{};
        if (missCount <= 1U)
        {
            // NOLINTNEXTLINE(cppcoreguidelines-pro-type-vararg)
            std::snprintf(text.data(), text.size(), "%s", message);
        }
        else if (missCount == 2U)
        {
            // NOLINTNEXTLINE(cppcoreguidelines-pro-type-vararg)
            std::snprintf(text.data(), text.size(), "%s: recovery attempt",
                          message);
        }
        else
        {
            // NOLINTNEXTLINE(cppcoreguidelines-pro-type-vararg)
            std::snprintf(text.data(), text.size(),
                          "%s: restart after %u misses", message,
                          static_cast<unsigned>(missCount));
        }
        _diagnosticsManager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask, currentTime,
            M30::Types::ELogLevel::Error, text.data());
        if ((missCount == 2U) && _recoveryAction)
        {
            _recoveryAction(taskId);
        }
        else if ((missCount >= RESTART_AFTER_MISSES) && _restartAction)
        {
            _restartAction(taskId);
        }
    }

    void WatchDog::CheckTimeouts()
    {
        const std::chrono::microseconds currentTickCount =
            _timeUtilities.GetCurrentTimeInUs();
        auto checkTask = [&](M30::Types::ETaskId taskId,
                             std::chrono::microseconds lastHeartBeat,
                             std::chrono::microseconds timeout,
                             const char *message)
        {
            const auto taskIndex = static_cast<std::size_t>(taskId);
            if (taskIndex >= _consecutiveMissCounts.size())
            {
                return;
            }
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-constant-array-index)
            uint8_t &missCount = _consecutiveMissCounts[taskIndex];
            if (missCount >= RESTART_AFTER_MISSES)
            {
                return;
            }
            const std::chrono::microseconds deadline =
                (missCount == 0U)
                    ? (lastHeartBeat + timeout)
                    // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-constant-array-index)
                    : (_lastTimeoutTimeStamps[taskIndex] + timeout);
            if (deadline < currentTickCount)
            {
                ++missCount;
                // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-constant-array-index)
                _lastTimeoutTimeStamps[taskIndex] = currentTickCount;
                ReportTimeout(taskId, currentTickCount, missCount, message);
            }
        };

        checkTask(M30::Types::ETaskId::ApplicationsTask,
                  _lastApplicationsTaskHeartBeatTimeStamp,
                  APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US,
                  "ApplicationsTask heartbeat timeout");
        checkTask(M30::Types::ETaskId::DiagnosticsTask,
                  _lastDiagnosticsTaskHeartBeatTimeStamp,
                  DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US,
                  "DiagnosticsTask heartbeat timeout");
        checkTask(M30::Types::ETaskId::I2cTask, _lastI2cTaskHeartBeatTimeStamp,
                  I2C_TASK_HEARTBEAT_TIMEOUT_US, "I2cTask heartbeat timeout");
        checkTask(M30::Types::ETaskId::LedStripsTask,
                  _lastLedStripsTaskHeartBeatTimeStamp,
                  LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US,
                  "LedStripsTask heartbeat timeout");
        checkTask(M30::Types::ETaskId::PassiveBuzzerTask,
                  _lastPassiveBuzzerTaskHeartBeatTimeStamp,
                  PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US,
                  "PassiveBuzzerTask heartbeat timeout");
        checkTask(M30::Types::ETaskId::SevenSegmentsDisplaysTask,
                  _lastSevenSegmentsDisplaysTaskHeartBeatTimeStamp,
                  SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US,
                  "SevenSegmentsDisplaysTask heartbeat timeout");
        checkTask(M30::Types::ETaskId::SpiTask, _lastSpiTaskHeartBeatTimeStamp,
                  SPI_TASK_HEARTBEAT_TIMEOUT_US, "SpiTask heartbeat timeout");
    }
}

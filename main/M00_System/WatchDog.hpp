// @file WatchDog.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../M30_Messages/Types.hpp"
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <string_view>

namespace M00
{
class DiagnosticsManager;
}

namespace M00::Queues
{
    class DiagnosticsQueueWriter;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M30
{
    class Queue;
}

namespace M00
{
    class WatchDog
    {
    public:
      using RecoveryAction = std::function<void(M30::Types::ETaskId)>;

      using RestartAction = std::function<void(M30::Types::ETaskId)>;

      static constexpr uint8_t RESTART_AFTER_MISSES = 3;

      const static std::chrono::microseconds
          APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US;

      const static std::chrono::microseconds
          DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US;

      const static std::chrono::microseconds I2C_TASK_HEARTBEAT_TIMEOUT_US;

      const static std::chrono::microseconds
          LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US;

      const static std::chrono::microseconds
          PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US;

      const static std::chrono::microseconds
          SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US;

      const static std::chrono::microseconds SPI_TASK_HEARTBEAT_TIMEOUT_US;

      const static std::chrono::microseconds STACK_DATA_INTERVAL_US;

      const static std::chrono::microseconds QUEUE_DATA_INTERVAL_US;

      const static std::chrono::microseconds APPLICATION_DATA_INTERVAL_US;

      struct QueueData
      {
          const char *queueName;
          uint16_t filled;
          uint16_t capacity;
          uint32_t dropped;
      };

        struct TaskQueueInfo
        {
            const char* queueName;
            uint16_t capacity;
        };

        WatchDog(DiagnosticsManager &diagnosticsManager,
                 M00::Queues::DiagnosticsQueueWriter &diagnosticsQueueWriter,
                 M90::Time::ITimeUtilities &timeUtilities,
                 M90::Assert::IAssert &assert,
                 RecoveryAction recoveryAction = nullptr,
                 RestartAction restartAction = nullptr);

        WatchDog(
            const WatchDog&) = delete;
    
        WatchDog& operator=(
            const WatchDog&) = delete;
    
        WatchDog(
            WatchDog&&) = delete;
    
        WatchDog& operator=(
            WatchDog&&) = delete;

        virtual ~WatchDog() = default;

        void Reset();

        void SendHeartBeat(
            M30::Types::ETaskId taskId);

        void SendStackData(
            M30::Types::ETaskId taskId,
            uint32_t freeBytes);

        static QueueData MakeQueueData(
            const TaskQueueInfo& queueInfo,
            M30::Queue& queue);

        void SendQueueData(
            M30::Types::ETaskId taskId,
            std::span<const QueueData> queues);

        void SendApplicationData(
            std::string_view appName,
            M30::Types::EApplicationState state);

        void RegisterTaskInfo(
            M30::Types::ETaskId taskId,
            uint8_t priority,
            uint8_t core,
            uint16_t stackTotal,
            std::span<const TaskQueueInfo> queues);

        void SendRegisteredTaskInfo();

        void OnHeartBeat(
            M30::Types::ETaskId taskId, 
            std::chrono::microseconds timeStamp);

        void CheckTimeouts();

    private:
        static constexpr std::size_t MAX_TASK_INFO_COUNT =
            static_cast<std::size_t>(M30::Types::ETaskId::I2sTask) + 1u;

        static constexpr std::size_t MAX_TASK_QUEUE_COUNT = 4u;

        static constexpr std::size_t MAX_QUEUE_NAME_LENGTH = 4u;

        struct RegisteredTaskQueue
        {
            std::array<char, MAX_QUEUE_NAME_LENGTH + 1u> queueName{};
            uint16_t capacity = 0;
        };

        struct RegisteredTaskInfo
        {
            M30::Types::ETaskId taskId = M30::Types::ETaskId::System;
            uint8_t priority = 0;
            uint8_t core = 0;
            uint16_t stackTotal = 0;
            uint8_t queueCount = 0;
            std::array<RegisteredTaskQueue, MAX_TASK_QUEUE_COUNT> queues{};
        };

        void ReportTimeout(M30::Types::ETaskId taskId,
                           std::chrono::microseconds currentTime,
                           uint8_t missCount, const char *message);

        DiagnosticsManager& _diagnosticsManager;   

        M00::Queues::DiagnosticsQueueWriter& _diagnosticsQueueWriter;

        M90::Time::ITimeUtilities& _timeUtilities;

        M90::Assert::IAssert& _assert;

        RecoveryAction _recoveryAction;

        RestartAction _restartAction;

        std::chrono::microseconds _lastApplicationsTaskHeartBeatTimeStamp;
    
        std::chrono::microseconds _lastDiagnosticsTaskHeartBeatTimeStamp;

        std::chrono::microseconds _lastI2cTaskHeartBeatTimeStamp;
    
        std::chrono::microseconds _lastLedStripsTaskHeartBeatTimeStamp;

        std::chrono::microseconds _lastPassiveBuzzerTaskHeartBeatTimeStamp;

        std::chrono::microseconds _lastSevenSegmentsDisplaysTaskHeartBeatTimeStamp;

        std::chrono::microseconds _lastSpiTaskHeartBeatTimeStamp;

        std::array<std::chrono::microseconds,
            static_cast<std::size_t>(M30::Types::ETaskId::I2sTask) + 1u>
            _lastStackDataTimeStamps;

        std::array<std::chrono::microseconds,
            static_cast<std::size_t>(M30::Types::ETaskId::I2sTask) + 1u>
            _lastQueueDataTimeStamps;

        std::array<char,
                   M30::Diagnostics::DiagnosticsQueue::MAX_APP_NAME_LENGTH>
            _lastApplicationName{};

        M30::Types::EApplicationState _lastApplicationState;

        std::chrono::microseconds _applicationStateSince;

        std::chrono::microseconds _lastApplicationDataTimeStamp;

        bool _hasApplicationData{false};

        std::array<uint8_t, MAX_TASK_INFO_COUNT> _consecutiveMissCounts{};

        std::array<std::chrono::microseconds, MAX_TASK_INFO_COUNT>
            _lastTimeoutTimeStamps{};

        std::array<RegisteredTaskInfo, MAX_TASK_INFO_COUNT> _registeredTaskInfos{};

        uint8_t _registeredTaskInfoCount = 0;
    };
}

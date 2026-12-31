// @file WatchDog.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "WatchDog.hpp"
#include "DiagnosticsManager.hpp"
#include "Queues/DiagnosticsQueueWriter.hpp"
#include "../M90_Utilities/Time/TimeUtilities.hpp"

namespace M00
{
    const std::chrono::microseconds WatchDog::APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::I2C_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(200'000); // 200 milliseconds
    const std::chrono::microseconds WatchDog::PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::SPI_TASK_HEARTBEAT_TIMEOUT_US =
        std::chrono::microseconds(1'000'000); // 1 second
    const std::chrono::microseconds WatchDog::STACK_DATA_INTERVAL_US =
        std::chrono::microseconds(1'000'000); // 1 second

    WatchDog::WatchDog(
        DiagnosticsManager& diagnosticsManager,
        M00::Queues::DiagnosticsQueueWriter& diagnosticsQueueWriter,
        M90::Time::ITimeUtilities& timeUtilities,
        RecoveryAction recoveryAction)
    : 
        _diagnosticsManager(diagnosticsManager),
        _diagnosticsQueueWriter(diagnosticsQueueWriter),
        _timeUtilities(timeUtilities),
        _recoveryAction(recoveryAction),
        _lastApplicationsTaskHeartBeatTimeStamp(
            timeUtilities.GetCurrentTimeInUs()),
        _lastDiagnosticsTaskHeartBeatTimeStamp(
            timeUtilities.GetCurrentTimeInUs()),
        _lastI2cTaskHeartBeatTimeStamp(
            timeUtilities.GetCurrentTimeInUs()),
        _lastLedStripsTaskHeartBeatTimeStamp(
            timeUtilities.GetCurrentTimeInUs()),
        _lastPassiveBuzzerTaskHeartBeatTimeStamp(
            timeUtilities.GetCurrentTimeInUs()),
        _lastSevenSegmentsDisplaysTaskHeartBeatTimeStamp(
            timeUtilities.GetCurrentTimeInUs()),
        _lastSpiTaskHeartBeatTimeStamp(
            timeUtilities.GetCurrentTimeInUs()),
        _lastStackDataTimeStamps{},
        _applicationsTaskTimeoutReported(false),
        _diagnosticsTaskTimeoutReported(false),
        _i2cTaskTimeoutReported(false),
        _ledStripsTaskTimeoutReported(false),
        _passiveBuzzerTaskTimeoutReported(false),
        _sevenSegmentsDisplaysTaskTimeoutReported(false),
        _spiTaskTimeoutReported(false)
    {
        _lastStackDataTimeStamps.fill(timeUtilities.GetCurrentTimeInUs());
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

        _applicationsTaskTimeoutReported = false;
        _diagnosticsTaskTimeoutReported = false;
        _i2cTaskTimeoutReported = false;
        _ledStripsTaskTimeoutReported = false;
        _passiveBuzzerTaskTimeoutReported = false;
        _sevenSegmentsDisplaysTaskTimeoutReported = false;
        _spiTaskTimeoutReported = false;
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

    void WatchDog::OnHeartBeat(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp)
    {
        using enum M30::Types::ETaskId;
        switch (taskId)
        {
            case ApplicationsTask:
                _lastApplicationsTaskHeartBeatTimeStamp = timeStamp;
                _applicationsTaskTimeoutReported = false;
                break;

            case DiagnosticsTask:
                _lastDiagnosticsTaskHeartBeatTimeStamp = timeStamp;
                _diagnosticsTaskTimeoutReported = false;
                break;

            case I2cTask:
                _lastI2cTaskHeartBeatTimeStamp = timeStamp;
                _i2cTaskTimeoutReported = false;
                break;

            case LedStripsTask:
                _lastLedStripsTaskHeartBeatTimeStamp = timeStamp;
                _ledStripsTaskTimeoutReported = false;
                break;

            case PassiveBuzzerTask:
                _lastPassiveBuzzerTaskHeartBeatTimeStamp = timeStamp;
                _passiveBuzzerTaskTimeoutReported = false;
                break;

            case SevenSegmentsDisplaysTask:
                _lastSevenSegmentsDisplaysTaskHeartBeatTimeStamp = timeStamp;
                _sevenSegmentsDisplaysTaskTimeoutReported = false;
                break;

            case SpiTask:
                _lastSpiTaskHeartBeatTimeStamp = timeStamp;
                _spiTaskTimeoutReported = false;
                break;

            default:
                break;
        }   
    }

    void WatchDog::ReportTimeout(
        M30::Types::ETaskId taskId,
        std::chrono::microseconds currentTime,
        const char* message)
    {
        _diagnosticsManager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask,
            currentTime,
            M30::Types::ELogLevel::Error,
            message);
        if (_recoveryAction != nullptr)
        {
            _recoveryAction(taskId);
        }
    }

    void WatchDog::CheckTimeouts()
    {
        std::chrono::microseconds currentTickCount = _timeUtilities.GetCurrentTimeInUs();
        if (!_applicationsTaskTimeoutReported &&
            _lastApplicationsTaskHeartBeatTimeStamp + APPLICATIONS_TASK_HEARTBEAT_TIMEOUT_US < 
            currentTickCount)
        {
            _applicationsTaskTimeoutReported = true;
            ReportTimeout(
                M30::Types::ETaskId::ApplicationsTask,
                currentTickCount,
                "ApplicationsTask heartbeat timeout");
        }

        if (!_diagnosticsTaskTimeoutReported &&
            _lastDiagnosticsTaskHeartBeatTimeStamp + DIAGNOSTICS_TASK_HEARTBEAT_TIMEOUT_US < 
            currentTickCount)
        {
            _diagnosticsTaskTimeoutReported = true;
            ReportTimeout(
                M30::Types::ETaskId::DiagnosticsTask,
                currentTickCount,
                "DiagnosticsTask heartbeat timeout");
        }

        if (!_i2cTaskTimeoutReported &&
            _lastI2cTaskHeartBeatTimeStamp + I2C_TASK_HEARTBEAT_TIMEOUT_US < currentTickCount)
        {
            _i2cTaskTimeoutReported = true;
            ReportTimeout(
                M30::Types::ETaskId::I2cTask,
                currentTickCount,
                "I2cTask heartbeat timeout");
        }

        if (!_ledStripsTaskTimeoutReported &&
            _lastLedStripsTaskHeartBeatTimeStamp + LED_STRIPS_TASK_HEARTBEAT_TIMEOUT_US < 
            currentTickCount)
        {
            _ledStripsTaskTimeoutReported = true;
            ReportTimeout(
                M30::Types::ETaskId::LedStripsTask,
                currentTickCount,
                "LedStripsTask heartbeat timeout");
        }

        if (!_passiveBuzzerTaskTimeoutReported &&
            _lastPassiveBuzzerTaskHeartBeatTimeStamp + PASSIVE_BUZZER_TASK_HEARTBEAT_TIMEOUT_US < 
            currentTickCount)
        {
            _passiveBuzzerTaskTimeoutReported = true;
            ReportTimeout(
                M30::Types::ETaskId::PassiveBuzzerTask,
                currentTickCount,
                "PassiveBuzzerTask heartbeat timeout");
        }

        if (!_sevenSegmentsDisplaysTaskTimeoutReported &&
            _lastSevenSegmentsDisplaysTaskHeartBeatTimeStamp + 
            SEVEN_SEGMENTS_DISPLAYS_TASK_HEARTBEAT_TIMEOUT_US < currentTickCount)
        {
            _sevenSegmentsDisplaysTaskTimeoutReported = true;
            ReportTimeout(
                M30::Types::ETaskId::SevenSegmentsDisplaysTask,
                currentTickCount,
                "SevenSegmentsDisplaysTask heartbeat timeout");
        }

        if (!_spiTaskTimeoutReported &&
            _lastSpiTaskHeartBeatTimeStamp + SPI_TASK_HEARTBEAT_TIMEOUT_US < currentTickCount)
        {
            _spiTaskTimeoutReported = true;
            ReportTimeout(
                M30::Types::ETaskId::SpiTask,
                currentTickCount,
                "SpiTask heartbeat timeout");
        }
    }
}

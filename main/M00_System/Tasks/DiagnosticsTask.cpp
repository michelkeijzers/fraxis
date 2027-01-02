// @file DiagnosticsTask.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsTask.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M80_Services/NvsService/INvsService.hpp"
#include "../../M80_Services/UartService/IUartService.hpp"
#include "../../M81_RtosServices/RtosService/IRtosService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "../../M90_Utilities/Time/ITimeUtilities.hpp"
#include "../DeviceSettings.hpp"
#include "../Queues/DiagnosticsQueueWriter.hpp"
#include <array>
#include <charconv>
#include <cstddef>
#include <cstdio>

namespace
{
constexpr size_t NVS_ENTRY_TEXT_SIZE = 12U;

void FormatNvsEntryCount(uint32_t value,
                         std::array<char, NVS_ENTRY_TEXT_SIZE> &text)
{
    text.fill('\0');
    const auto result =
        std::to_chars(text.data(), text.data() + text.size() - 1U, value);
    if (result.ec == std::errc())
    {
        *result.ptr = '\0';
    }
}
} // namespace

namespace M00::Tasks
{
    const std::chrono::microseconds DiagnosticsTask::MEMORY_DATA_INTERVAL_US =
        std::chrono::microseconds(1'000'000); // 1 second

    DiagnosticsTask::DiagnosticsTask(
        M00::WatchDog &watchDog,
        M00::Queues::DiagnosticsQueueReader &diagnosticsQueueReader,
        M00::Queues::DiagnosticsQueueWriter &diagnosticsQueueWriter,
        M81::RtosService::IRtosService &rtosService,
        M90::Time::ITimeUtilities &timeUtilities,
        M80::UartService::IUartService &uartService,
        M90::Assert::IAssert &assert, M90::Log::ILog &log,
        M80::NvsService::INvsService *nvsService)
        : Task(assert, log), _diagnosticsQueueReader(diagnosticsQueueReader),
          _diagnosticsQueueWriter(diagnosticsQueueWriter), _watchDog(watchDog),
          _rtosService(rtosService), _timeUtilities(timeUtilities),
          _uartService(uartService),
          _lastMemoryDataTimeStamp(timeUtilities.GetCurrentTimeInUs()),
          _nvsService(nvsService)
    {
        // No actions required.
    }

    void DiagnosticsTask::Initialize()
    {
    }

    void DiagnosticsTask::Run()
    {
        GetLog().Entry(M30::Types::ETaskId::DiagnosticsTask, "DiagnosticsTask::Run()");
        SendInfoFacts();
        while (true)
        {
            PollInfoRequest();
            _watchDog.SendHeartBeat(M30::Types::ETaskId::DiagnosticsTask);
            _watchDog.SendStackData(
                M30::Types::ETaskId::DiagnosticsTask,
                GetRtosTask().GetStackFreeBytes());
            SendMemoryData();
            const M00::WatchDog::QueueData queues[] =
            {
                M00::WatchDog::MakeQueueData(
                    TASK_QUEUES[0],
                    _diagnosticsQueueReader.GetQueue())
            };
            _watchDog.SendQueueData(M30::Types::ETaskId::DiagnosticsTask, queues);

            DrainQueue();

            _watchDog.CheckTimeouts();
            GetRtosTask().DelayTask(1);
        }
        GetLog().Exit(M30::Types::ETaskId::DiagnosticsTask, "DiagnosticsTask::Run()");
    }

    void DiagnosticsTask::SendBootInfo()
    {
        const std::chrono::microseconds now = _timeUtilities.GetCurrentTimeInUs();
        const M81::RtosService::IRtosService::PlatformInfo info =
            _rtosService.GetPlatformInfo();
        char cpuMHz[12]{};
        std::snprintf(cpuMHz, sizeof(cpuMHz), "%lu",
            static_cast<unsigned long>(info.cpuMHz));
        _diagnosticsQueueWriter.SendInfo(
            M30::Types::ETaskId::System, now, "chip", info.chip);
        _diagnosticsQueueWriter.SendInfo(
            M30::Types::ETaskId::System, now, "reset", info.resetReason);
        _diagnosticsQueueWriter.SendInfo(
            M30::Types::ETaskId::System, now, "version", info.version);
        _diagnosticsQueueWriter.SendInfo(
            M30::Types::ETaskId::System, now, "cpuMHz", cpuMHz);
        _diagnosticsQueueWriter.SendInfo(
            M30::Types::ETaskId::System, now, "buildDate", info.buildDate);
        _diagnosticsQueueWriter.SendInfo(
            M30::Types::ETaskId::System, now, "buildTime", info.buildTime);
        _diagnosticsQueueWriter.SendInfo(
            M30::Types::ETaskId::System, now, "commit", info.commit);
        _diagnosticsQueueWriter.SendInfo(
            M30::Types::ETaskId::System, now, "idf", info.idfVersion);
        SendNvsInfo();
    }

    void DiagnosticsTask::SendNvsInfo()
    {
        if (_nvsService == nullptr)
        {
            return;
        }
        M80::NvsService::NvsStats stats{};
        if (!_nvsService->GetStats(stats))
        {
            return;
        }
        const std::chrono::microseconds now =
            _timeUtilities.GetCurrentTimeInUs();
        std::array<char, NVS_ENTRY_TEXT_SIZE> freeEntries{};
        std::array<char, NVS_ENTRY_TEXT_SIZE> totalEntries{};
        FormatNvsEntryCount(stats.freeEntries, freeEntries);
        FormatNvsEntryCount(stats.totalEntries, totalEntries);
        _diagnosticsQueueWriter.SendInfo(M30::Types::ETaskId::System, now,
                                         "nvsFree", freeEntries.data());
        _diagnosticsQueueWriter.SendInfo(M30::Types::ETaskId::System, now,
                                         "nvsTotal", totalEntries.data());
    }

    void DiagnosticsTask::DrainQueue()
    {
        while (_diagnosticsQueueReader.HandleMessage())
        {
            // Handle all messages until the queue is empty.
        }
    }

    void DiagnosticsTask::SendInfoFacts()
    {
        DrainQueue();
        SendBootInfo();
        _watchDog.SendRegisteredTaskInfo();
        DrainQueue();
    }

    void DiagnosticsTask::PollInfoRequest()
    {
        std::byte buffer[16]{};
        const std::size_t count = _uartService.Receive(
            M00::DeviceSettings::UART_PC_PORT, buffer);
        if (count == 0u)
        {
            return;
        }
        for (std::size_t index = 0u; index < count; ++index)
        {
            const char value = static_cast<char>(buffer[index]);
            if (value == '\n')
            {
                const bool isInfoRequest =
                    !_infoRequestOverflow &&
                    (_infoRequestLength == 2u) &&
                    (_infoRequestBuffer[0] == '#') &&
                    (_infoRequestBuffer[1] == 'Y');
                _infoRequestLength = 0u;
                _infoRequestOverflow = false;
                if (isInfoRequest)
                {
                    SendInfoFacts();
                }
            }
            else if (value != '\r')
            {
                if (_infoRequestLength < _infoRequestBuffer.size())
                {
                    _infoRequestBuffer[_infoRequestLength++] = value;
                }
                else
                {
                    _infoRequestOverflow = true;
                }
            }
        }
    }

    void DiagnosticsTask::SendMemoryData()
    {
        const std::chrono::microseconds now = _timeUtilities.GetCurrentTimeInUs();
        if (now - _lastMemoryDataTimeStamp < MEMORY_DATA_INTERVAL_US)
        {
            return;
        }
        _lastMemoryDataTimeStamp = now;
        _diagnosticsQueueWriter.SendMemoryData(
            M30::Types::ETaskId::System,
            now,
            _rtosService.GetFreeHeapBytes(),
            _rtosService.GetMinimumFreeHeapBytes(),
            _rtosService.GetLargestFreeBlockBytes());
    }

    /* static */ void DiagnosticsTask::TaskEntry(
        void* param) // NOSONAR: RTOS task entry must use void* by design
    {
        auto* self = static_cast<DiagnosticsTask*>(param);
        self->Run();
    }
}

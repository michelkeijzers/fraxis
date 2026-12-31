// @file DiagnosticsTask.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsTask.hpp"
#include "../DeviceSettings.hpp"
#include "../Queues/DiagnosticsQueueWriter.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M81_RtosServices/RtosService/IRtosService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "../../M90_Utilities/Time/ITimeUtilities.hpp"
#include <cstdio>

namespace M00::Tasks
{
    const std::chrono::microseconds DiagnosticsTask::MEMORY_DATA_INTERVAL_US =
        std::chrono::microseconds(1'000'000); // 1 second

    DiagnosticsTask::DiagnosticsTask(
        M00::WatchDog& watchDog,
        M00::Queues::DiagnosticsQueueReader& diagnosticsQueueReader,
        M00::Queues::DiagnosticsQueueWriter& diagnosticsQueueWriter,
        M81::RtosService::IRtosService& rtosService,
        M90::Time::ITimeUtilities& timeUtilities,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :   
        Task(assert, log),
        _diagnosticsQueueReader(diagnosticsQueueReader),
        _diagnosticsQueueWriter(diagnosticsQueueWriter),
        _watchDog(watchDog),
        _rtosService(rtosService),
        _timeUtilities(timeUtilities),
        _lastMemoryDataTimeStamp(timeUtilities.GetCurrentTimeInUs())
    {
        // No actions required.
    }

    void DiagnosticsTask::Initialize()
    {
    }

    void DiagnosticsTask::Run()
    {
        GetLog().Entry(M30::Types::ETaskId::DiagnosticsTask, "DiagnosticsTask::Run()");
        while (_diagnosticsQueueReader.HandleMessage())
        {
            // Drain startup messages before sending the boot facts.
        }
        SendBootInfo();
        _watchDog.SendRegisteredTaskInfo();
        while (_diagnosticsQueueReader.HandleMessage())
        {
            // Drain the boot facts before other messages fill the queue.
        }
        while (true)
        {
            _watchDog.SendHeartBeat(M30::Types::ETaskId::DiagnosticsTask);
            _watchDog.SendStackData(
                M30::Types::ETaskId::DiagnosticsTask,
                GetRtosTask().GetStackFreeBytes());
            SendMemoryData();
            const M00::WatchDog::QueueData queues[] =
            {
                M00::WatchDog::MakeQueueData(
                    "DIAG",
                    _diagnosticsQueueReader.GetQueue(),
                    static_cast<uint16_t>(
                        M30::Diagnostics::DiagnosticsQueue::MESSAGE_QUEUE_LENGTH))
            };
            _watchDog.SendQueueData(M30::Types::ETaskId::DiagnosticsTask, queues);

            while (_diagnosticsQueueReader.HandleMessage())
            {
                // Handle all messages until the queue is empty.
            }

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

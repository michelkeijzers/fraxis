// @file DiagnosticsTask.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsTask.hpp"
#include "../DeviceSettings.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/Log.hpp"

namespace M00::Tasks
{
    DiagnosticsTask::DiagnosticsTask(
        M00::WatchDog& watchDog,
        M00::Queues::DiagnosticsQueueReader& diagnosticsQueueReader,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :   
        Task(assert, log),
        _diagnosticsQueueReader(diagnosticsQueueReader),
        _watchDog(watchDog)
    {
        // No actions required.
    }

    void DiagnosticsTask::Initialize()
    {
    }

    void DiagnosticsTask::Run()
    {
        GetLog().Entry(M30::Types::ETaskId::DiagnosticsTask, "DiagnosticsTask::Run()");
        while (true)
        {
            _watchDog.SendHeartBeat(M30::Types::ETaskId::DiagnosticsTask);
            _watchDog.SendStackData(
                M30::Types::ETaskId::DiagnosticsTask,
                GetRtosTask().GetStackFreeBytes());

            while (_diagnosticsQueueReader.HandleMessage())
            {
                // Handle all messages until the queue is empty.
            }

            _watchDog.CheckTimeouts();
            GetRtosTask().DelayTask(1);
        }
        GetLog().Exit(M30::Types::ETaskId::DiagnosticsTask, "DiagnosticsTask::Run()");
    }

    /* static */ void DiagnosticsTask::TaskEntry(
        void* param) // NOSONAR: RTOS task entry must use void* by design
    {
        auto* self = static_cast<DiagnosticsTask*>(param);
        self->Run();
    }
}

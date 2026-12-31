// @file PassiveBuzzerTask.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerTask.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReader.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

#include "../../M90_Utilities/Log/Log.hpp"
#include "../WatchDog.hpp"

namespace M00::Tasks
{
    PassiveBuzzerTask::PassiveBuzzerTask(
        M40::PassiveBuzzer::PassiveBuzzerQueueReader& passiveBuzzerQueueReader,
        M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate& 
            passiveBuzzerTaskDeviceDriversDelegate,
        M00::WatchDog& watchDog,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :   
        Task(assert, log),
        _passiveBuzzerQueueReader(passiveBuzzerQueueReader),
        _passiveBuzzerTaskDeviceDriversDelegate(passiveBuzzerTaskDeviceDriversDelegate),
        _watchDog(watchDog)
    {
        // No functionality required.
    }

    void PassiveBuzzerTask::Initialize()
    {
        _passiveBuzzerTaskDeviceDriversDelegate.Initialize();
    }

    void PassiveBuzzerTask::Run()
    {
        GetLog().Entry(M30::Types::ETaskId::PassiveBuzzerTask, "PassiveBuzzerTask::Run()");
        while (true)
        {
            while (_passiveBuzzerQueueReader.HandleMessage())
            {
                // Endless loop.
            }

            _passiveBuzzerTaskDeviceDriversDelegate.Run();
            _watchDog.SendHeartBeat(M30::Types::ETaskId::PassiveBuzzerTask);
            _watchDog.SendStackData(
                M30::Types::ETaskId::PassiveBuzzerTask,
                GetRtosTask().GetStackFreeBytes());
            GetRtosTask().DelayTask(1);
        }
        GetLog().Exit(M30::Types::ETaskId::PassiveBuzzerTask, "PassiveBuzzerTask::Run()");
    }

    void PassiveBuzzerTask::TaskEntry(
        void* param) // NOSONAR S5008: replace void*
    {
        auto* self = static_cast<PassiveBuzzerTask*>(param);
        self->Run();
    }
}

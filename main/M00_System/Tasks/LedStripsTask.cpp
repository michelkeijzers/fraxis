// @file LedStripsTask.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "LedStripsTask.hpp"

#include "../../M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"
#include "../WatchDog.hpp"

namespace M00::Tasks
{
    LedStripsTask::LedStripsTask(
        M40::LedStrips::LedStripsQueueReader& ledStripsQueueReader,
        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate& ws28xxTaskDeviceDriversDelegate,
        M00::WatchDog& watchDog,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :
        Task(assert, log),
        _ledStripsQueueReader(ledStripsQueueReader),
        _ws28xxTaskDeviceDriversDelegate(ws28xxTaskDeviceDriversDelegate),
        _watchDog(watchDog)
    {
        // No functionality required.
    }

    void LedStripsTask::Initialize()
    {
        _ws28xxTaskDeviceDriversDelegate.Initialize();
    }

    void LedStripsTask::Run()
    {
        GetLog().Entry(M30::Types::ETaskId::LedStripsTask, "LedStripsTask::Run()");
        while (true)
        {
            while (_ledStripsQueueReader.HandleMessage())
            {
                // Handle all messages until the queue is empty.
            }

            _ws28xxTaskDeviceDriversDelegate.Run();
            _watchDog.SendHeartBeat(M30::Types::ETaskId::LedStripsTask);
            _watchDog.SendStackData(
                M30::Types::ETaskId::LedStripsTask,
                GetRtosTask().GetStackFreeBytes());
            const M00::WatchDog::QueueData queues[] =
            {
                M00::WatchDog::MakeQueueData(
                    "LED",
                    _ledStripsQueueReader.GetQueue(),
                    static_cast<uint16_t>(
                        M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_LENGTH))
            };
            _watchDog.SendQueueData(M30::Types::ETaskId::LedStripsTask, queues);
            GetRtosTask().DelayTask(1);
        }
        GetLog().Exit(M30::Types::ETaskId::LedStripsTask, "LedStripsTask::Run()");
    }

    /* static */ void LedStripsTask::TaskEntry(
        void* param) // NOSONAR: ESP32 expects void*
    {
        auto* self = static_cast<LedStripsTask*>(param);
        self->Run();
    }
}

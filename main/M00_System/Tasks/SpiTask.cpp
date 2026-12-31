// @file SpiTask.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiTask.hpp"

#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"
#include "../WatchDog.hpp"

namespace M00::Tasks
{
    SpiTask::SpiTask(
        M40::SpiService::SpiOutputQueueReader& spiOutputQueueReader,
        M60::SpiService::SpiTaskDeviceDriversDelegate& spiTaskDeviceDriversDelegate,
        M00::WatchDog& watchDog,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :   
        Task(assert, log),
        _spiOutputQueueReader(spiOutputQueueReader),
        _spiTaskDeviceDriversDelegate(spiTaskDeviceDriversDelegate),
        _watchDog(watchDog)
    {
        // No functionality required.
    }

    void SpiTask::Initialize()
    {
        _spiTaskDeviceDriversDelegate.Initialize();
    }

    void SpiTask::Run()
    {
        GetLog().Entry(M30::Types::ETaskId::SpiTask, "SpiTask::Run()");
        while (true)
        {
            while (_spiOutputQueueReader.HandleMessage())
            {
                // Handle all messages until the queue is empty.
            }

            _spiTaskDeviceDriversDelegate.Run();
            _watchDog.SendHeartBeat(M30::Types::ETaskId::SpiTask);
            _watchDog.SendStackData(
                M30::Types::ETaskId::SpiTask,
                GetRtosTask().GetStackFreeBytes());
            const M00::WatchDog::QueueData queues[] =
            {
                M00::WatchDog::MakeQueueData(
                    "SPIO",
                    _spiOutputQueueReader.GetQueue(),
                    static_cast<uint16_t>(
                        M30::Spi::SpiOutputQueue::MESSAGE_QUEUE_LENGTH))
            };
            _watchDog.SendQueueData(M30::Types::ETaskId::SpiTask, queues);
            GetRtosTask().DelayTask(1);
        }
        GetLog().Exit(M30::Types::ETaskId::SpiTask, "SpiTask::Run()");
    }

    /* static */ void SpiTask::TaskEntry(
        void* param) // NOSONAR: RTOS task entry must use void* by design
    {
        auto* self = static_cast<SpiTask*>(param);
        self->Run();
    }
}

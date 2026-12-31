// @file I2cTask.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cTask.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "../WatchDog.hpp"

namespace M60
{
    class I2cTaskDeviceDriversDelegate;
}

namespace M00::Tasks
{
    I2cTask::I2cTask(
        M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
        M60::I2c::I2cTaskDeviceDriversDelegate& i2cTaskDeviceDriversDelegate,
        M00::WatchDog& watchDog,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :
        Task(assert, log),
        _i2cOutputQueueReader(i2cOutputQueueReader),
        _i2cTaskDeviceDriversDelegate(i2cTaskDeviceDriversDelegate),
        _watchDog(watchDog)
    {
        // No actions required.
    }

    void I2cTask::Initialize()
    {
        _i2cTaskDeviceDriversDelegate.Initialize();
    }

    void I2cTask::Run()
    {
        GetLog().Entry(M30::Types::ETaskId::I2cTask, "I2cTask::Run()");
        while (true)
        {
            while (_i2cOutputQueueReader.HandleMessage())
            {
                // Handle all messages until the queue is empty.
            }

            _i2cTaskDeviceDriversDelegate.Run();
            _watchDog.SendHeartBeat(M30::Types::ETaskId::I2cTask);
            _watchDog.SendStackData(
                M30::Types::ETaskId::I2cTask,
                GetRtosTask().GetStackFreeBytes());
            const M00::WatchDog::QueueData queues[] =
            {
                M00::WatchDog::MakeQueueData(
                    "I2CO",
                    _i2cOutputQueueReader.GetQueue(),
                    static_cast<uint16_t>(
                        M30::I2c::I2cOutputQueue::MESSAGE_QUEUE_LENGTH))
            };
            _watchDog.SendQueueData(M30::Types::ETaskId::I2cTask, queues);
            GetRtosTask().DelayTask(1);
        }
        GetLog().Exit(M30::Types::ETaskId::I2cTask, "I2cTask::Run()");
    }

    /* static */ void I2cTask::TaskEntry(
        void* param) // NOSONAR: RTOS task entry must use void* by design
    {
        auto* self = static_cast<I2cTask*>(param);
        self->Run();
    }
}

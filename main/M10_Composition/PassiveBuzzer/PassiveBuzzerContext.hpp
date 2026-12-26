// @file PassiveBuzzerContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReader.hpp"
#include <memory>

namespace M00::Tasks
{
class PassiveBuzzerTask;
}

namespace M30::PassiveBuzzer
{
    class PassiveBuzzerQueue;
}

namespace M40::PassiveBuzzer
{
    class PassiveBuzzerQueueReader;
    class PassiveBuzzerDomainModel;
}

namespace M50
{
    class IDeviceModel;
}

namespace M50::PassiveBuzzer
{
    class PassiveBuzzerDeviceModel;
}

namespace M60::PassiveBuzzer
{
    class PassiveBuzzerDeviceDriver;
    class PassiveBuzzerTaskDeviceDriversDelegate;
} // namespace M60::PassiveBuzzer

namespace M81::RtosQueue
{
    class RtosQueue;
}

namespace M10::PassiveBuzzer
{
using M00::Tasks::PassiveBuzzerTask;

    class PassiveBuzzerContext
    {
    public:
        PassiveBuzzerContext();

        ~PassiveBuzzerContext() = default;

        // Task 

        void Initialize();

        PassiveBuzzerTask& GetTask();

        void SetTask(std::unique_ptr<PassiveBuzzerTask> task);

        M30::PassiveBuzzer::PassiveBuzzerQueue& GetQueue();

        // Messages

        void SetQueue(std::unique_ptr<M30::PassiveBuzzer::PassiveBuzzerQueue> queue);

        void SetRtosQueue(std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

        M40::PassiveBuzzer::PassiveBuzzerQueueReader& GetQueueReader();

        void SetQueueReader(
            std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzerQueueReader>
                queueReader);

        // Domain model

        M40::PassiveBuzzer::PassiveBuzzerDomainModel& GetModel();

        void SetModel(std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzerDomainModel> model);

        // Device model

        M50::IDeviceModel& GetDeviceModel();

        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& 
        GetPassiveBuzzerDeviceModel();

        void SetDeviceModel(
            std::unique_ptr<M50::PassiveBuzzer::PassiveBuzzerDeviceModel>
                deviceModel);

        // Device driver

        M60::PassiveBuzzer::PassiveBuzzerDeviceDriver& GetDeviceDriver();

        void SetDeviceDriver(
            std::unique_ptr<M60::PassiveBuzzer::PassiveBuzzerDeviceDriver>
                deviceDriver);

        // Device drivers delegate

        M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate&
            GetTaskDeviceDriversDelegate();

        void SetTaskDeviceDriversDelegate(
            std::unique_ptr<
                M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate>
                taskDeviceDriversDelegate);

    private:
        // Task

        std::unique_ptr<PassiveBuzzerTask> _task;

        // Messages

        std::unique_ptr<M30::PassiveBuzzer::PassiveBuzzerQueue> _queue;

        std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosQueue;

        std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzerQueueReader>
            _queueReader;

        // Domain model

        std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzerDomainModel> _model;

        std::unique_ptr<M50::PassiveBuzzer::PassiveBuzzerDeviceModel>
            _deviceModel;

        // Device driver

        std::unique_ptr<M60::PassiveBuzzer::PassiveBuzzerDeviceDriver>
            _deviceDriver;

        // Device drivers delegate

        std::unique_ptr<
            M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate>
            _taskDeviceDriversDelegate = nullptr;
    };
} // namespace M10::PassiveBuzzer

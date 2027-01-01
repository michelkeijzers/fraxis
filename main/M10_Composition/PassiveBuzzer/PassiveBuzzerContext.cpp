// @file PassiveBuzzerContext.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerContext.hpp"
#include "../../M00_System/Tasks/PassiveBuzzerTask.hpp"
#include "../../M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

namespace M10::PassiveBuzzer
{
    PassiveBuzzerContext::PassiveBuzzerContext()
    :
        _task(nullptr),
        _queue(nullptr), 
        _rtosQueue(nullptr),
        _queueReader(nullptr),
        _model(nullptr), 
        _deviceModel(nullptr),
        _deviceDriver(nullptr),
        _taskDeviceDriversDelegate(nullptr)
    {
        // No functionality required.
    }

    void PassiveBuzzerContext::Initialize()
    {
        GetDeviceModel().Initialize();
        GetDeviceDriver().Initialize();
        GetTaskDeviceDriversDelegate().Initialize();
    }

    PassiveBuzzerContext::~PassiveBuzzerContext() = default;

    PassiveBuzzerTask& PassiveBuzzerContext::GetTask()
    {
        return *_task; 
    }

    void PassiveBuzzerContext::SetTask(std::unique_ptr<PassiveBuzzerTask> task)
    {
        _task = std::move(task);
    }

    M30::PassiveBuzzer::PassiveBuzzerQueue& PassiveBuzzerContext::GetQueue()
    {
        return *_queue;
    }

    void PassiveBuzzerContext::SetQueue(
        std::unique_ptr<M30::PassiveBuzzer::PassiveBuzzerQueue> queue)
    {
        _queue = std::move(queue);
    }

    void PassiveBuzzerContext::SetRtosQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue)
    {
        _rtosQueue = std::move(queue);
    }

    M40::PassiveBuzzer::PassiveBuzzerQueueReader& 
    PassiveBuzzerContext::GetQueueReader()
    {
        return *_queueReader;
    }

    void PassiveBuzzerContext::SetQueueReader(
        std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzerQueueReader>
            queueReader)
    {
        _queueReader = std::move(queueReader);
    }

    M40::PassiveBuzzer::PassiveBuzzerDomainModel& PassiveBuzzerContext::GetModel()
    {
        return *_model;
    }

    void PassiveBuzzerContext::SetModel(
        std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzerDomainModel> model)
    {
        _model = std::move(model);
    }

    M50::IDeviceModel& PassiveBuzzerContext::GetDeviceModel()
    {
        return *_deviceModel;
    }

    M50::PassiveBuzzer::IPassiveBuzzerDeviceModel&
        PassiveBuzzerContext::GetPassiveBuzzerDeviceModel()
    {
        return *_deviceModel;
    }

    void PassiveBuzzerContext::SetDeviceModel(
        std::unique_ptr<M50::PassiveBuzzer::PassiveBuzzerDeviceModel>
            deviceModel)
    {
        _deviceModel = std::move(deviceModel);
    }

    M60::PassiveBuzzer::PassiveBuzzerDeviceDriver& PassiveBuzzerContext::GetDeviceDriver()
    {
        return *_deviceDriver;
    }

    void PassiveBuzzerContext::SetDeviceDriver(
        std::unique_ptr<M60::PassiveBuzzer::PassiveBuzzerDeviceDriver>
            deviceDriver)
    {
        _deviceDriver = std::move(deviceDriver);
    }

    M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate&
    PassiveBuzzerContext::GetTaskDeviceDriversDelegate()
    {
        return *_taskDeviceDriversDelegate;
    }

    void PassiveBuzzerContext::SetTaskDeviceDriversDelegate(
        std::unique_ptr<
            M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate>
            taskDeviceDriversDelegate)
    {
        _taskDeviceDriversDelegate = std::move(taskDeviceDriversDelegate);
    }
} // namespace M10::PassiveBuzzer

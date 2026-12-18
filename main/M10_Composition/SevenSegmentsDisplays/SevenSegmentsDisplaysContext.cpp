// @file SevenSegmentsDisplaysContext.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SevenSegmentsDisplaysContext.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M00_System/Tasks/SevenSegmentsDisplaysTask.hpp"
#include "../../M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskDeviceDriversDelegate.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

namespace M10::SevenSegmentsDisplays
{
    SevenSegmentsDisplaysContext::SevenSegmentsDisplaysContext()
    :
        _task(nullptr),
        _queue(nullptr),
        _rtosQueue(nullptr),
        _queueReader(nullptr),
        _models({nullptr}), 
        _deviceModels({nullptr}),
        _deviceDrivers({nullptr}),
        _taskDeviceDriversDelegate(nullptr)
    {
        // No functionality required.
    }

    SevenSegmentsDisplaysContext::~SevenSegmentsDisplaysContext() = default;

    void SevenSegmentsDisplaysContext::Initialize()
    {
        for (auto tm1637Id = static_cast<M30::Types::ETm1637Id>(0);
             tm1637Id < M30::Types::ETm1637Id::Last;
             tm1637Id = static_cast<M30::Types::ETm1637Id>(
                 static_cast<uint8_t>(tm1637Id) + 1))
        {
            GetDeviceModel(tm1637Id).Initialize();
            _deviceDrivers[static_cast<uint8_t>(tm1637Id)].get()->Initialize();
        }

        GetTaskDeviceDriversDelegate().Initialize();
    }

    SevenSegmentsDisplaysTask& SevenSegmentsDisplaysContext::GetTask()
    {
        return *_task;
    }

    void SevenSegmentsDisplaysContext::SetTask(
        std::unique_ptr<SevenSegmentsDisplaysTask> task)
    {
        _task = std::move(task);
    }

    M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& 
    SevenSegmentsDisplaysContext::GetQueue()
    {
        return *_queue;
    }

    void SevenSegmentsDisplaysContext::SetQueue(
        std::unique_ptr<M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue>
            queue)
    {
        _queue = std::move(queue);
    }

    void SevenSegmentsDisplaysContext::SetRtosQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue)
    {
        _rtosQueue = std::move(queue);
    }

    M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& 
    SevenSegmentsDisplaysContext::GetQueueReader()
    {
        return *_queueReader;
    }

    void SevenSegmentsDisplaysContext::SetQueueReader(
        std::unique_ptr<
            M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader>
            queueReader)
    {
        _queueReader = std::move(queueReader);
    }

    M40::SevenSegmentsDisplays::Tm1637DomainModel& 
    SevenSegmentsDisplaysContext::GetModel(M30::Types::ETm1637Id tm1637Id)
    {
        return *_models[static_cast<uint8_t>(tm1637Id)];
    }

    M40::SevenSegmentsDisplays::Tm1637DomainModelArray& 
    SevenSegmentsDisplaysContext::GetModels()
    {
        return _models;
    }

    void SevenSegmentsDisplaysContext::SetModel(
        M30::Types::ETm1637Id tm1637Id,
        std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637DomainModel> model)
    {
        _models[static_cast<uint8_t>(tm1637Id)] = std::move(model);
    }

    M50::IDeviceModel& 
    SevenSegmentsDisplaysContext::GetDeviceModel(M30::Types::ETm1637Id tm1637Id)
    {
        return *_deviceModels[static_cast<uint8_t>(tm1637Id)];
    }

    M50::SevenSegmentsDisplays::ITm1637DeviceModel& 
    SevenSegmentsDisplaysContext::GetTm1637DeviceModel(
        M30::Types::ETm1637Id tm1637Id)
    {
        return *_deviceModels[static_cast<uint8_t>(tm1637Id)];
    }

    M50::SevenSegmentsDisplays::Tm1637DeviceModelArray& 
    SevenSegmentsDisplaysContext::GetTm1637DeviceModels()
    {
        return _deviceModels;
    }

    void SevenSegmentsDisplaysContext::SetDeviceModel(
        M30::Types::ETm1637Id tm1637Id,
        std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel>
            deviceModel)
    {
        _deviceModels[static_cast<uint8_t>(tm1637Id)] = std::move(deviceModel);
    }

    M60::SevenSegmentsDisplays::ITm1637DeviceDriver& 
    SevenSegmentsDisplaysContext::GetDeviceDriver(
        M30::Types::ETm1637Id tm1637Id)
    {
        return *_deviceDrivers[static_cast<uint8_t>(tm1637Id)];
    }

    M60::SevenSegmentsDisplays::Tm1637DeviceDriverArray& 
    SevenSegmentsDisplaysContext::GetDeviceDrivers()
    {
        return _deviceDrivers;
    }

    void SevenSegmentsDisplaysContext::SetDeviceDriver(
        M30::Types::ETm1637Id tm1637Id,
        std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver>
            deviceDriver)
    {
        _deviceDrivers[static_cast<uint8_t>(tm1637Id)] =
            std::move(deviceDriver);
    }

    M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate& 
    SevenSegmentsDisplaysContext::GetTaskDeviceDriversDelegate()
    {
        return *_taskDeviceDriversDelegate;
    }

    void SevenSegmentsDisplaysContext::SetTaskDeviceDriversDelegate(
        std::unique_ptr<M60::SevenSegmentsDisplays::
                            SevenSegmentsDisplaysTaskDeviceDriversDelegate>
            taskDeviceDriversDelegate)
    {
        _taskDeviceDriversDelegate = std::move(taskDeviceDriversDelegate);
    }
} // namespace M10::SevenSegmentsDisplays

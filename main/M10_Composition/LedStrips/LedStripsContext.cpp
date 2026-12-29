// @file LedStripsContext.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "LedStripsContext.hpp"
#include "../../M00_System/Tasks/LedStripsTask.hpp"
#include "../../M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../../M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws2812Rmt.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws28xxDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws28xxTaskDeviceDriversDelegate.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

namespace M10::LedStrips
{
    LedStripsContext::LedStripsContext()
    :
        _task(nullptr),
        _queue(nullptr), 
        _rtosQueue(nullptr),
        _queueReader(nullptr), 
        _model(nullptr),
        _deviceModels{},
        _ws2812Rmts{}, 
        _deviceDrivers{},
        _taskDeviceDriversDelegate(nullptr)
    {
        // No functionality required.
    }

    LedStripsContext::~LedStripsContext() = default;

    void LedStripsContext::Initialize()
    {
        for (uint8_t panelIndex = 0;
            panelIndex < M00::DeviceSettings::NUMBER_OF_LED_PANELS;
            panelIndex++)
        {
            _deviceModels[panelIndex]->Initialize();
            // The device driver initializes its own WS2812 RMT channel.
            _deviceDrivers[panelIndex]->Initialize();
        }
        GetTaskDeviceDriversDelegate().Initialize();
    }

    LedStripsTask& LedStripsContext::GetTask() 
    {
        return *_task; 
    }

    void LedStripsContext::SetTask(std::unique_ptr<LedStripsTask> task)
    {
        _task = std::move(task);
    }

    M30::LedStrips::LedStripsQueue& LedStripsContext::GetQueue()
    {
        return *_queue;
    }

    void LedStripsContext::SetQueue(
        std::unique_ptr<M30::LedStrips::LedStripsQueue> queue)
    {
        _queue = std::move(queue);
    }

    void LedStripsContext::SetRtosQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue)
    {
        _rtosQueue = std::move(queue);
    }

    M40::LedStrips::LedStripsQueueReader& LedStripsContext::GetQueueReader()
    {
        return *_queueReader;
    }

    void LedStripsContext::SetQueueReader(
        std::unique_ptr<M40::LedStrips::LedStripsQueueReader> queueReader)
    {
        _queueReader = std::move(queueReader);
    }

    M40::LedStrips::LedStripsDomainModel& LedStripsContext::GetModel()
    {
        return *_model;
    }

    void LedStripsContext::SetModel(
        std::unique_ptr<M40::LedStrips::LedStripsDomainModel> model)
    {
        _model = std::move(model);
    }

    M50::IDeviceModel& LedStripsContext::GetDeviceModel(uint8_t panelIndex)
    {
        return *_deviceModels[panelIndex];
    }

    M50::Ws28xx::IWs28xxDeviceModel& LedStripsContext::GetWs28xxDeviceModel(
        uint8_t panelIndex)
    {
        return *_deviceModels[panelIndex];
    }

    void LedStripsContext::SetDeviceModel(
        uint8_t panelIndex,
        std::unique_ptr<M50::Ws28xx::Ws28xxDeviceModel> deviceModel)
    {
        _deviceModels[panelIndex] = std::move(deviceModel);
    }

    M60::Ws28xx::Ws2812Rmt& LedStripsContext::GetWs2812Rmt(uint8_t panelIndex)
    {
        return *_ws2812Rmts[panelIndex];
    }

    void LedStripsContext::SetWs2812Rmt(
        uint8_t panelIndex,
        std::unique_ptr<M60::Ws28xx::Ws2812Rmt> ws2812Rmt)
    {
        _ws2812Rmts[panelIndex] = std::move(ws2812Rmt);
    }

    M60::Ws28xx::IWs28xxDeviceDriver& LedStripsContext::GetDeviceDriver(
        uint8_t panelIndex)
    {
        return *_deviceDrivers[panelIndex];
    }

    void LedStripsContext::SetDeviceDriver(
        uint8_t panelIndex,
        std::unique_ptr<M60::Ws28xx::Ws28xxDeviceDriver> deviceDriver)
    {
        _deviceDrivers[panelIndex] = std::move(deviceDriver);
    }

    M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate& 
    LedStripsContext::GetTaskDeviceDriversDelegate()
    {
        return *_taskDeviceDriversDelegate;
    }

    void LedStripsContext::SetTaskDeviceDriversDelegate(
        std::unique_ptr<M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate>
            taskDeviceDriversDelegate)
    {
        _taskDeviceDriversDelegate = std::move(taskDeviceDriversDelegate);
    }
} // namespace M10::LedStrips

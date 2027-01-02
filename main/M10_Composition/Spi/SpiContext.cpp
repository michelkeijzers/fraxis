// @file SpiContext.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiContext.hpp"
#include "../../M00_System/Tasks/SpiTask.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Spi/SpiDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

namespace M10::Spi
{
    SpiContext::SpiContext()
    :
        _task(nullptr), 
        _inputQueue(nullptr),
        _rtosInputQueue(nullptr),
        _outputQueue(nullptr),
        _rtosOutputQueue(nullptr),
        _inputQueueWriter(nullptr),
        _outputQueueReader(nullptr),
        _model(nullptr),
        _deviceModel(nullptr),
        _spiDeviceDriver(nullptr),
        _deviceDriver(nullptr),
        _taskDeviceDriversDelegate(nullptr)
    {
        // No functionality required.
    }

    SpiContext::~SpiContext() = default;

    void SpiContext::Initialize()
    {
        const bool spiReady = GetSpiDeviceDriver().Initialize();
        GetDeviceModel().Initialize();
        if (!spiReady)
        {
            GetMicroSdCardDeviceModel().SetMounted(false);
        }
        GetDeviceDriver().Initialize();
        GetTaskDeviceDriversDelegate().Initialize();
    }

    SpiTask& SpiContext::GetTask() { return *_task; }

    void SpiContext::SetTask(std::unique_ptr<SpiTask> task)
    {
        _task = std::move(task);
    }

    M30::Spi::SpiInputQueue& SpiContext::GetInputQueue()
    {
        return *_inputQueue;
    }

    void
    SpiContext::SetInputQueue(std::unique_ptr<M30::Spi::SpiInputQueue> queue)
    {
        _inputQueue = std::move(queue);
    }

    void SpiContext::SetRtosInputQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue)
    {
        _rtosInputQueue = std::move(queue);
    }

    M30::Spi::SpiOutputQueue& SpiContext::GetOutputQueue()
    {
        return *_outputQueue;
    }

    void SpiContext::SetRtosOutputQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue)
    {
        _rtosOutputQueue = std::move(queue);
    }

    void SpiContext::SetOutputQueue(std::unique_ptr<M30::Spi::SpiOutputQueue> queue)
    {
        _outputQueue = std::move(queue);
    }

    M40::SpiService::SpiInputQueueWriter& SpiContext::GetInputQueueWriter()
    {
        return *_inputQueueWriter;
    }

    void SpiContext::SetInputQueueWriter(
        std::unique_ptr<M40::SpiService::SpiInputQueueWriter> inputQueueWriter)
    {
        _inputQueueWriter = std::move(inputQueueWriter);
    }

    M40::SpiService::SpiOutputQueueReader& SpiContext::GetOutputQueueReader()
    {
        return *_outputQueueReader;
    }

    void SpiContext::SetOutputQueueReader(
        std::unique_ptr<M40::SpiService::SpiOutputQueueReader>
            outputQueueReader)
    {
        _outputQueueReader = std::move(outputQueueReader);
    }

    M40::SpiService::MicroSdCardDomainModel& SpiContext::GetModel()
    {
        return *_model;
    }

    void SpiContext::SetModel(
        std::unique_ptr<M40::SpiService::MicroSdCardDomainModel> model)
    {
        _model = std::move(model);
    }

    M50::IDeviceModel& SpiContext::GetDeviceModel()
    {
        return *_deviceModel; 
    }

    M50::SpiService::IMicroSdCardDeviceModel& SpiContext::GetMicroSdCardDeviceModel()
    {
        return *_deviceModel;
    }

    void SpiContext::SetDeviceModel(
        std::unique_ptr<M50::SpiService::MicroSdCardDeviceModel> deviceModel)
    {
        _deviceModel = std::move(deviceModel);
    }

    M60::SpiService::ISpiDeviceDriver& SpiContext::GetSpiDeviceDriver()
    {
        return *_spiDeviceDriver;
    }

    void SpiContext::SetSpiDeviceDriver(
        std::unique_ptr<M60::SpiService::SpiDeviceDriver> spiDeviceDriver)
    {
        _spiDeviceDriver = std::move(spiDeviceDriver);
    }

    M60::SpiService::MicroSdCardDeviceDriver& SpiContext::GetDeviceDriver()
    {
        return *_deviceDriver;
    }

    void SpiContext::SetDeviceDriver(
        std::unique_ptr<M60::SpiService::MicroSdCardDeviceDriver> deviceDriver)
    {
        _deviceDriver = std::move(deviceDriver);
    }

    M60::SpiService::SpiTaskDeviceDriversDelegate& SpiContext::GetTaskDeviceDriversDelegate()
    {
        return *_taskDeviceDriversDelegate;
    }

    void SpiContext::SetTaskDeviceDriversDelegate(
        std::unique_ptr<M60::SpiService::SpiTaskDeviceDriversDelegate> taskDeviceDriversDelegate)
    {
        _taskDeviceDriversDelegate = std::move(taskDeviceDriversDelegate);
    }
} // namespace M10::Spi

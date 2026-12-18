// @file SpiContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../M60_DeviceDrivers/Spi/SpiDeviceDriver.hpp"

#include <memory>

namespace M00::Tasks
{
class SpiTask;
}

namespace M30::Spi
{
    class SpiInputQueue;
}
namespace M30::Spi
{
    class SpiOutputQueue;
}

namespace M40::SpiService
{
    class SpiQueueReader;
    class Spi;
} // namespace M40::SpiService

namespace M50
{
    class IDeviceModel;
}

namespace M50::SpiService
{
    class IMicroSdCardDeviceModel;
    class MicroSdCardDeviceModel;
} // namespace M50::SpiService

namespace M60::SpiService
{
    class SpiDeviceDriver;
    class MicroSdCardDeviceDriver;
    class SpiTaskDeviceDriversDelegate;
} // namespace M60::SpiService

namespace M10::Spi
{
using M00::Tasks::SpiTask;

    class SpiContext
    {
    public:
        SpiContext();

        ~SpiContext();

        void Initialize();

        SpiTask& GetTask();

        void SetTask(std::unique_ptr<SpiTask> task);

        M30::Spi::SpiInputQueue& GetInputQueue();

        M30::Spi::SpiOutputQueue& GetOutputQueue();

        void SetInputQueue(std::unique_ptr<M30::Spi::SpiInputQueue> queue);

        void SetRtosInputQueue(std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

        void SetOutputQueue(std::unique_ptr<M30::Spi::SpiOutputQueue> queue);

        void SetRtosOutputQueue(std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

        M40::SpiService::SpiInputQueueWriter& GetInputQueueWriter();

        void SetInputQueueWriter(
            std::unique_ptr<M40::SpiService::SpiInputQueueWriter> inputQueueWriter);

        M40::SpiService::SpiOutputQueueReader& GetOutputQueueReader();

        void SetOutputQueueReader(
            std::unique_ptr<M40::SpiService::SpiOutputQueueReader>
                outputQueueReader);

        M40::SpiService::MicroSdCardDomainModel& GetModel();

        void SetModel(
            std::unique_ptr<M40::SpiService::MicroSdCardDomainModel> model);

        M50::IDeviceModel& GetDeviceModel();

        M50::SpiService::IMicroSdCardDeviceModel& GetMicroSdCardDeviceModel();

        void
        SetDeviceModel(std::unique_ptr<M50::SpiService::MicroSdCardDeviceModel>
                           deviceModel);

        M60::SpiService::ISpiDeviceDriver& GetSpiDeviceDriver();

        void SetSpiDeviceDriver(
            std::unique_ptr<M60::SpiService::SpiDeviceDriver> spiDeviceDriver);

        M60::SpiService::MicroSdCardDeviceDriver& GetDeviceDriver();

        void SetDeviceDriver(
            std::unique_ptr<M60::SpiService::MicroSdCardDeviceDriver>
                deviceDriver);

        M60::SpiService::SpiTaskDeviceDriversDelegate& 
        GetTaskDeviceDriversDelegate();

        void SetTaskDeviceDriversDelegate(
            std::unique_ptr<M60::SpiService::SpiTaskDeviceDriversDelegate> 
                taskDeviceDriversDelegate);

    private:
        std::unique_ptr<SpiTask> _task;

        std::unique_ptr<M30::Spi::SpiInputQueue> _inputQueue;

        std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosInputQueue;

        std::unique_ptr<M30::Spi::SpiOutputQueue> _outputQueue;

        std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosOutputQueue;

        std::unique_ptr<M40::SpiService::SpiInputQueueWriter> _inputQueueWriter;

        std::unique_ptr<M40::SpiService::SpiOutputQueueReader> _outputQueueReader;

        std::unique_ptr<M40::SpiService::MicroSdCardDomainModel> _model;

        std::unique_ptr<M50::SpiService::MicroSdCardDeviceModel> _deviceModel;

        std::unique_ptr<M60::SpiService::SpiDeviceDriver> _spiDeviceDriver;

        std::unique_ptr<M60::SpiService::MicroSdCardDeviceDriver> _deviceDriver;

        std::unique_ptr<M60::SpiService::SpiTaskDeviceDriversDelegate> _taskDeviceDriversDelegate;
    };
} // namespace M10::Spi

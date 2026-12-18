#pragma once

#include "../../../M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../../M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../../M60_DeviceDrivers/Spi/SpiDeviceDriver.hpp"

#include <memory>

class SpiTask;

class SpiInputQueue;
class SpiOutputQueue;

namespace M40::Spi
{
    class SpiQueueReader;
    class Spi;
}

namespace M50
{
    class IDeviceModel;
}

namespace M50::Spi
{
    class IMicroSdCardDeviceModel;
    class MicroSdCardDeviceModel;
}   

namespace M60::Spi
{
    class SpiDeviceDriver;
    class MicroSdCardDeviceDriver;
    class SpiTaskDeviceDriversDelegate;
}

class SpiContext
{
public:
    SpiContext();

    ~SpiContext();

    void Initialize();

    SpiTask& GetTask();

    void SetTask(
        std::unique_ptr<SpiTask> task);

    SpiInputQueue& GetInputQueue();

    SpiOutputQueue& GetOutputQueue();

    void SetInputQueue(
        std::unique_ptr<SpiInputQueue> queue);

    void SetRtosInputQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

    void SetOutputQueue(
        std::unique_ptr<SpiOutputQueue> queue);

    void SetRtosOutputQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

    M40::Spi::SpiInputQueueWriter& GetInputQueueWriter();

    void SetInputQueueWriter(
        std::unique_ptr<M40::Spi::SpiInputQueueWriter> inputQueueWriter);

    M40::Spi::SpiOutputQueueReader& GetOutputQueueReader();

    void SetOutputQueueReader(
        std::unique_ptr<M40::Spi::SpiOutputQueueReader> outputQueueReader);

    M40::Spi::MicroSdCardDomainModel& GetModel();

    void SetModel(
        std::unique_ptr<M40::Spi::MicroSdCardDomainModel> model);

    M50::IDeviceModel& GetDeviceModel();

    M50::Spi::IMicroSdCardDeviceModel& GetMicroSdCardDeviceModel();

    void SetDeviceModel(
        std::unique_ptr<M50::Spi::MicroSdCardDeviceModel> deviceModel);

    M60::Spi::ISpiDeviceDriver& GetSpiDeviceDriver();

    void SetSpiDeviceDriver(
        std::unique_ptr<M60::Spi::SpiDeviceDriver> spiDeviceDriver);
   
    M60::Spi::MicroSdCardDeviceDriver& GetDeviceDriver();

    void SetDeviceDriver(
        std::unique_ptr <M60::Spi::MicroSdCardDeviceDriver> deviceDriver);

    M60::Spi::SpiTaskDeviceDriversDelegate& GetTaskDeviceDriversDelegate();

    void SetTaskDeviceDriversDelegate(
        std::unique_ptr<M60::Spi::SpiTaskDeviceDriversDelegate>
            taskDeviceDriversDelegate);

private:
    std::unique_ptr<SpiTask> _task;

    std::unique_ptr<SpiInputQueue> _inputQueue;

    std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosInputQueue;

    std::unique_ptr<SpiOutputQueue> _outputQueue;

    std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosOutputQueue;

    std::unique_ptr<M40::Spi::SpiInputQueueWriter> _inputQueueWriter;

    std::unique_ptr<M40::Spi::SpiOutputQueueReader> _outputQueueReader;

    std::unique_ptr<M40::Spi::MicroSdCardDomainModel> _model;

    std::unique_ptr<M50::Spi::MicroSdCardDeviceModel> _deviceModel;

    std::unique_ptr<M60::Spi::SpiDeviceDriver> _spiDeviceDriver;

    std::unique_ptr<M60::Spi::MicroSdCardDeviceDriver> _deviceDriver;

    std::unique_ptr<M60::Spi::SpiTaskDeviceDriversDelegate>
        _taskDeviceDriversDelegate;
};

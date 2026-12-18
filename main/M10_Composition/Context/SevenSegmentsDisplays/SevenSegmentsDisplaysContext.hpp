#pragma once

#include "../../../M30_Messages/Types.hpp"
#include "../../../M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.hpp"
#include "../../../M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModelArray.hpp"
#include "../../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModelArray.hpp"
#include "../../../M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriverArray.hpp"
#include <memory>
#include <array>

class SevenSegmentsDisplaysTask;

class SevenSegmentsDisplaysQueue;

namespace M40::SevenSegmentsDisplays
{
    class SevenSegmentsDisplaysQueueReader;
    class Tm1637DomainModel;
}

namespace M50
{
    class IDeviceModel;
}

namespace M50::SevenSegmentsDisplays
{
    class ITm1637DeviceModel;
    class Tm1637DeviceModel;
}

namespace M60::SevenSegmentsDisplays
{
    class ITm1637DeviceDriver;
    class Tm1637DeviceDriver;
    class SevenSegmentsDisplaysTaskDeviceDriversDelegate;
}

namespace M81::RtosQueue
{
    class RtosQueue;
}

/// @brief Led strips context.
/// @rema
class SevenSegmentsDisplaysContext
{
public:
    SevenSegmentsDisplaysContext();

    ~SevenSegmentsDisplaysContext();

    void Initialize();

    SevenSegmentsDisplaysTask& GetTask();

    void SetTask(
        std::unique_ptr<SevenSegmentsDisplaysTask> task);

    SevenSegmentsDisplaysQueue& GetQueue();

    void SetQueue(
        std::unique_ptr<SevenSegmentsDisplaysQueue> queue);

    void SetRtosQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

    M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& GetQueueReader();

    void SetQueueReader(
        std::unique_ptr<M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader> queueReader);

    M40::SevenSegmentsDisplays::Tm1637DomainModel& GetModel(
        Types::ETm1637Id tm1637Id);

    M40::SevenSegmentsDisplays::Tm1637DomainModelArray& GetModels();

    void SetModel(
        Types::ETm1637Id tm1637id,
        std::unique_ptr < M40::SevenSegmentsDisplays::Tm1637DomainModel> model);

    M50::IDeviceModel& GetDeviceModel(
        Types::ETm1637Id tm1637id);

    M50::SevenSegmentsDisplays::ITm1637DeviceModel& GetTm1637DeviceModel(
        Types::ETm1637Id tm1637id);

    M50::SevenSegmentsDisplays::Tm1637DeviceModelArray& GetTm1637DeviceModels();

    void SetDeviceModel(
        Types::ETm1637Id tm1637id,
        std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> deviceModel);

    M60::SevenSegmentsDisplays::ITm1637DeviceDriver& GetDeviceDriver(
        Types::ETm1637Id tm1637id);

    M60::SevenSegmentsDisplays::Tm1637DeviceDriverArray& GetDeviceDrivers();

    void SetDeviceDriver(
        Types::ETm1637Id tm1637id,
        std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver> deviceDriver);

    M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate& 
        GetTaskDeviceDriversDelegate();

    void SetTaskDeviceDriversDelegate(
        std::unique_ptr<M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate>
            taskDeviceDriversDelegate);

private:
    std::unique_ptr<SevenSegmentsDisplaysTask> _task;

    std::unique_ptr<SevenSegmentsDisplaysQueue> _queue;

    std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosQueue;

    std::unique_ptr<M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader> _queueReader;

    M40::SevenSegmentsDisplays::Tm1637DomainModelArray _models;

    M50::SevenSegmentsDisplays::Tm1637DeviceModelArray _deviceModels;

    M60::SevenSegmentsDisplays::Tm1637DeviceDriverArray _deviceDrivers; 

    std::unique_ptr<M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate> 
        _taskDeviceDriversDelegate;
};

// @file SevenSegmentsDisplaysContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModelArray.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModelArray.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriverArray.hpp"
#include <array>
#include <memory>

namespace M00::Tasks
{
class SevenSegmentsDisplaysTask;
}

namespace M30::SevenSegmentsDisplays
{
    class SevenSegmentsDisplaysQueue;
}

namespace M40::SevenSegmentsDisplays
{
    class SevenSegmentsDisplaysQueueReader;
    class Tm1637DomainModel;
} // namespace M40::SevenSegmentsDisplays

namespace M50
{
    class IDeviceModel;
}

namespace M50::SevenSegmentsDisplays
{
    class ITm1637DeviceModel;
    class Tm1637DeviceModel;
} // namespace M50::SevenSegmentsDisplays

namespace M60::SevenSegmentsDisplays
{
    class ITm1637DeviceDriver;
    class Tm1637DeviceDriver;
    class SevenSegmentsDisplaysTaskDeviceDriversDelegate;
} // namespace M60::SevenSegmentsDisplays

namespace M81::RtosQueue
{
    class RtosQueue;
}

/// @brief Led strips context.
/// @rema
namespace M10::SevenSegmentsDisplays
{
using M00::Tasks::SevenSegmentsDisplaysTask;

    class SevenSegmentsDisplaysContext
    {
    public:
        SevenSegmentsDisplaysContext();

        ~SevenSegmentsDisplaysContext();

        // Task

        void Initialize();

        SevenSegmentsDisplaysTask& GetTask();

        void SetTask(std::unique_ptr<SevenSegmentsDisplaysTask> task);

        // Messages

        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& GetQueue();

        void SetQueue(
            std::unique_ptr<M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue> queue);

        void SetRtosQueue(std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

        M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& GetQueueReader();

        void SetQueueReader(
            std::unique_ptr<M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader>
                queueReader);

        // Domain models

        M40::SevenSegmentsDisplays::Tm1637DomainModel& GetModel(M30::Types::ETm1637Id tm1637Id);

        M40::SevenSegmentsDisplays::Tm1637DomainModelArray& GetModels();

        void SetModel(
            M30::Types::ETm1637Id tm1637id,
            std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637DomainModel> model);

        // Device model

        M50::IDeviceModel& GetDeviceModel(M30::Types::ETm1637Id tm1637id);

        M50::SevenSegmentsDisplays::ITm1637DeviceModel& 
            GetTm1637DeviceModel(M30::Types::ETm1637Id tm1637id);

        M50::SevenSegmentsDisplays::Tm1637DeviceModelArray& 
            GetTm1637DeviceModels();

        void SetDeviceModel(
            M30::Types::ETm1637Id tm1637id,
            std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel>
                deviceModel);

        // Device driver

        M60::SevenSegmentsDisplays::ITm1637DeviceDriver& 
            GetDeviceDriver(M30::Types::ETm1637Id tm1637id);

        M60::SevenSegmentsDisplays::Tm1637DeviceDriverArray& GetDeviceDrivers();

        void SetDeviceDriver(
            M30::Types::ETm1637Id tm1637id,
            std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver>
                deviceDriver);

        // Devicei drivers delegate

        M60::SevenSegmentsDisplays::
            SevenSegmentsDisplaysTaskDeviceDriversDelegate& 
            GetTaskDeviceDriversDelegate();

        void SetTaskDeviceDriversDelegate(
            std::unique_ptr<M60::SevenSegmentsDisplays::
                SevenSegmentsDisplaysTaskDeviceDriversDelegate> taskDeviceDriversDelegate);

    private:
        // Task

        std::unique_ptr<SevenSegmentsDisplaysTask> _task;

        // Messages

        std::unique_ptr<M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue>
            _queue;

        std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosQueue;

        std::unique_ptr<
            M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader> _queueReader;

        // Domain model

        M40::SevenSegmentsDisplays::Tm1637DomainModelArray _models;

        // Device model

        M50::SevenSegmentsDisplays::Tm1637DeviceModelArray _deviceModels;

        // Device driver

        M60::SevenSegmentsDisplays::Tm1637DeviceDriverArray _deviceDrivers;

        // Device drivers delegate

        std::unique_ptr<M60::SevenSegmentsDisplays::
            SevenSegmentsDisplaysTaskDeviceDriversDelegate> _taskDeviceDriversDelegate;
    };
} // namespace M10::SevenSegmentsDisplays

// @file LedStripsContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M40_DomainModels/LedStrips/LedStripsQueueReader.hpp"
#include <array>
#include <memory>

namespace M81::RtosQueue
{
    class RtosQueue;
}

namespace M00::Tasks
{
class LedStripsTask;
}

namespace M30::LedStrips
{
    class LedStripsQueue;
}

namespace M40::LedStrips
{
    class LedStripsQueueReader;
    class LedStripsDomainModel;
} // namespace M40::LedStrips

namespace M50
{
    class IDeviceModel;
}

namespace M50::Ws28xx
{
    class IWs28xxDeviceModel;
    class Ws28xxDeviceModel;
} // namespace M50::Ws28xx

namespace M60::Ws28xx
{
    class IWs28xxDeviceDriver;
    class Ws2812Rmt;
    class Ws28xxDeviceDriver;
    class Ws28xxTaskDeviceDriversDelegate;
} // namespace M60::Ws28xx

namespace M80::RmtService
{
    class IRmtService;
    class Rmt;
} // namespace M80::RmtService

/// @brief Led strips context.
/// @rema
namespace M10::LedStrips
{
using M00::Tasks::LedStripsTask;

class LedStripsContext
    {
    public:
        static constexpr uint8_t NUMBER_OF_LED_STRIP_CHANNELS = 3;

        LedStripsContext();

        ~LedStripsContext();

        // Tasks

        void Initialize();

        LedStripsTask& GetTask();

        void SetTask(std::unique_ptr<LedStripsTask> task);

        // Messages

        M30::LedStrips::LedStripsQueue& GetQueue();

        void SetQueue(std::unique_ptr<M30::LedStrips::LedStripsQueue> queue);

        void SetRtosQueue(std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

        M40::LedStrips::LedStripsQueueReader& GetQueueReader();

        void SetQueueReader(
            std::unique_ptr<M40::LedStrips::LedStripsQueueReader> queueReader);

        M40::LedStrips::LedStripsDomainModel& GetModel();

        // Domain model

        void SetModel(std::unique_ptr<M40::LedStrips::LedStripsDomainModel> model);

        // Device model

        M50::IDeviceModel& GetDeviceModel();

        M50::Ws28xx::IWs28xxDeviceModel& GetWs28xxDeviceModel();

        void SetDeviceModel(
            std::unique_ptr<M50::Ws28xx::Ws28xxDeviceModel> deviceModel);

        // Device driver

        M60::Ws28xx::Ws2812Rmt& GetWs2812Rmt(uint8_t channel);

        void SetWs2812Rmt(
            uint8_t channel,
            std::unique_ptr<M60::Ws28xx::Ws2812Rmt> ws2812Rmt);

        M60::Ws28xx::IWs28xxDeviceDriver& GetDeviceDriver();

        void SetDeviceDriver(
            std::unique_ptr<M60::Ws28xx::Ws28xxDeviceDriver> deviceDriver);

        // Drivers delegate

        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate& 
        GetTaskDeviceDriversDelegate();

        void SetTaskDeviceDriversDelegate(
            std::unique_ptr<M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate>
                taskDeviceDriversDelegate);

    private:
        // Task

        std::unique_ptr<LedStripsTask> _task;

        // Messages

        std::unique_ptr<M30::LedStrips::LedStripsQueue> _queue;

        std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosQueue;

        std::unique_ptr<M40::LedStrips::LedStripsQueueReader> _queueReader;

        // Domain model

        std::unique_ptr<M40::LedStrips::LedStripsDomainModel> _model;

        // Device model

        std::unique_ptr<M50::Ws28xx::Ws28xxDeviceModel> _deviceModel;

        // Device driver

        std::array<std::unique_ptr<M60::Ws28xx::Ws2812Rmt>,
            NUMBER_OF_LED_STRIP_CHANNELS> _ws2812Rmt;

        std::unique_ptr<M60::Ws28xx::Ws28xxDeviceDriver> _deviceDriver;

        // Drivers delegate

        std::unique_ptr<M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate>
            _taskDeviceDriversDelegate;
    };
} // namespace M10::LedStrips

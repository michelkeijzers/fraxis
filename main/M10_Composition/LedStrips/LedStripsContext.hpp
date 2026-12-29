// @file LedStripsContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M00_System/DeviceSettings.hpp"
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

/// @brief Led strips context, holding the strips and both 16x16 matrices.
namespace M10::LedStrips
{
using M00::Tasks::LedStripsTask;

class LedStripsContext
    {
    public:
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

        // Device models, one per LED panel (strips 5x72, matrix player 1, matrix player 2)

        M50::IDeviceModel& GetDeviceModel(
            uint8_t panelIndex = M00::DeviceSettings::LED_PANEL_STRIPS_5X72);

        M50::Ws28xx::IWs28xxDeviceModel& GetWs28xxDeviceModel(
            uint8_t panelIndex = M00::DeviceSettings::LED_PANEL_STRIPS_5X72);

        void SetDeviceModel(
            uint8_t panelIndex,
            std::unique_ptr<M50::Ws28xx::Ws28xxDeviceModel> deviceModel);

        // Device drivers, one per LED panel

        M60::Ws28xx::Ws2812Rmt& GetWs2812Rmt(
            uint8_t panelIndex = M00::DeviceSettings::LED_PANEL_STRIPS_5X72);

        void SetWs2812Rmt(
            uint8_t panelIndex,
            std::unique_ptr<M60::Ws28xx::Ws2812Rmt> ws2812Rmt);

        M60::Ws28xx::IWs28xxDeviceDriver& GetDeviceDriver(
            uint8_t panelIndex = M00::DeviceSettings::LED_PANEL_STRIPS_5X72);

        void SetDeviceDriver(
            uint8_t panelIndex,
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

        // Device models

        std::array<std::unique_ptr<M50::Ws28xx::Ws28xxDeviceModel>,
            M00::DeviceSettings::NUMBER_OF_LED_PANELS> _deviceModels;

        // Device drivers

        std::array<std::unique_ptr<M60::Ws28xx::Ws2812Rmt>,
            M00::DeviceSettings::NUMBER_OF_LED_PANELS> _ws2812Rmts;

        std::array<std::unique_ptr<M60::Ws28xx::Ws28xxDeviceDriver>,
            M00::DeviceSettings::NUMBER_OF_LED_PANELS> _deviceDrivers;

        // Drivers delegate

        std::unique_ptr<M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate>
            _taskDeviceDriversDelegate;
    };
} // namespace M10::LedStrips

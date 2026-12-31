// @file LedStripsTaskBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "LedStripsTaskBuilder.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M00_System/Tasks/LedStripsTask.hpp"
#include "../../M00_System/WatchDog.hpp"
#include "../../M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsQueueReader.hpp"
#include "../../M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws2812Rmt.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws28xxDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws28xxTaskDeviceDriversDelegate.hpp"
#include "../../M80_Services/RmtService/RmtService.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M81_RtosServices/RtosService/IRtosService.hpp"
#include "LedStripsContext.hpp"
#include <array>
#include <memory>
#include <utility>
#include <vector>

namespace M10::LedStrips
{
    void LedStripsTaskBuilder::Build(
        M81::RtosService::IRtosService& rtosService,
        M80::RmtService::IRmtService& rmtService,
        LedStripsContext& context,
        WatchDog& watchDog, 
        M90::Algorithm::IAlgorithm& algorithm,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    {
        std::unique_ptr<M81::RtosQueue::RtosQueue> rtosQueue =
            rtosService.CreateQueue(
                M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_LENGTH,
                M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_ITEM_SIZE);
        context.SetQueue(
            std::make_unique<M30::LedStrips::LedStripsQueue>(*rtosQueue));
        context.SetRtosQueue(std::move(rtosQueue));

        // Build one device model, one WS2812 RMT channel and one device driver
        // per LED panel: the 5x72 strips and both 16x16 matrices.
        for (uint8_t panelIndex = 0;
            panelIndex < DeviceSettings::NUMBER_OF_LED_PANELS;
            panelIndex++)
        {
            const DeviceSettings::LedPanelSettings& panel =
                DeviceSettings::LED_PANELS[panelIndex];

            context.SetDeviceModel(
                panelIndex,
                std::make_unique<M50::Ws28xx::Ws28xxDeviceModel>(
                    panel.numberOfLeds, panel.maxCurrentConsumptionInMa,
                    assert, log, stringUtilities));

            context.SetWs2812Rmt(
                panelIndex,
                std::make_unique<M60::Ws28xx::Ws2812Rmt>(
                    assert, panel.dataPin, panel.rmtChannel, panel.numberOfLeds,
                    rmtService));

            context.SetDeviceDriver(
                panelIndex,
                std::make_unique<M60::Ws28xx::Ws28xxDeviceDriver>(
                    context.GetDeviceModel(panelIndex),
                    context.GetWs28xxDeviceModel(panelIndex),
                    panel.numberOfLeds, context.GetWs2812Rmt(panelIndex),
                    assert, stringUtilities));
        }

        std::array<M50::Ws28xx::IWs28xxDeviceModel*,
            DeviceSettings::NUMBER_OF_LED_PANELS> ws28xxDeviceModels{};
        for (uint8_t panelIndex = 0;
            panelIndex < DeviceSettings::NUMBER_OF_LED_PANELS;
            panelIndex++)
        {
            ws28xxDeviceModels[panelIndex] =
                &context.GetWs28xxDeviceModel(panelIndex);
        }

        constexpr uint8_t stripsPanel = DeviceSettings::LED_PANEL_STRIPS_5X72;
        context.SetModel(std::make_unique<M40::LedStrips::LedStripsDomainModel>(
            ws28xxDeviceModels,
            context.GetDeviceModel(stripsPanel), assert, log, algorithm));

        context.SetQueueReader(
            std::make_unique<M40::LedStrips::LedStripsQueueReader>(
                context.GetQueue(), context.GetModel(), assert, log,
                stringUtilities));

        std::vector<M60::Ws28xx::IWs28xxDeviceDriver*> deviceDrivers;
        deviceDrivers.reserve(DeviceSettings::NUMBER_OF_LED_PANELS);
        for (uint8_t panelIndex = 0;
            panelIndex < DeviceSettings::NUMBER_OF_LED_PANELS;
            panelIndex++)
        {
            deviceDrivers.push_back(&context.GetDeviceDriver(panelIndex));
        }

        context.SetTaskDeviceDriversDelegate(
            std::make_unique<M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate>(
                std::move(deviceDrivers), assert, log));

        CreateTask(context, watchDog, rtosService, assert, log);
    }

    void LedStripsTaskBuilder::CreateTask(
        LedStripsContext& context, WatchDog& watchDog,
        M81::RtosService::IRtosService& rtosService,
        M90::Assert::IAssert& assert, M90::Log::ILog& log)
    {
        constexpr const char *TASK_NAME = "Led Strips Task";
        constexpr uint16_t TASK_STACK_SIZE = 4096;
        constexpr uint8_t TASK_PRIORITY = 3;
        constexpr uint8_t TASK_CORE = 1;

        context.SetTask(std::make_unique<LedStripsTask>(
            context.GetQueueReader(), context.GetTaskDeviceDriversDelegate(),
            watchDog, assert, log));

        std::unique_ptr<M81::RtosTask::IRtosTask> rtosTask =
            rtosService.CreateTask(
                LedStripsTask::TaskEntry, TASK_NAME, TASK_STACK_SIZE,
                TASK_PRIORITY, TASK_CORE, &(context.GetTask()));

        context.GetTask().SetRtosTask(std::move(rtosTask));
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            {
                "LED",
                static_cast<uint16_t>(
                    M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_LENGTH)
            }
        };
        watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::LedStripsTask,
            TASK_PRIORITY, TASK_CORE, TASK_STACK_SIZE, queues);
    }
} // namespace M10::LedStrips

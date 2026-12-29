// @file LedStripsTaskBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "LedStripsTaskBuilder.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M00_System/Tasks/LedStripsTask.hpp"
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
#include <memory>
#include <utility>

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

        uint16_t numberOfLeds =
            M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LEDS;

        context.SetDeviceModel(std::make_unique<M50::Ws28xx::Ws28xxDeviceModel>(
            numberOfLeds, DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT,
            assert, log, stringUtilities));

        context.SetModel(std::make_unique<M40::LedStrips::LedStripsDomainModel>(
            context.GetWs28xxDeviceModel(), context.GetDeviceModel(), assert,
            log, algorithm));

        context.SetWs2812Rmt(std::make_unique<M60::Ws28xx::Ws2812Rmt>(
            assert, DeviceSettings::PIN_WS2812_DATA, numberOfLeds, rmtService));

        context.SetDeviceDriver(
            std::make_unique<M60::Ws28xx::Ws28xxDeviceDriver>(
                context.GetDeviceModel(), context.GetWs28xxDeviceModel(),
                numberOfLeds, context.GetWs2812Rmt(), assert, stringUtilities));

        context.SetQueueReader(
            std::make_unique<M40::LedStrips::LedStripsQueueReader>(
                context.GetQueue(), context.GetModel(), assert, log,
                stringUtilities));

        context.SetTaskDeviceDriversDelegate(
            std::make_unique<M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate>(
                context.GetDeviceDriver(), assert, log));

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
    }
} // namespace M10::LedStrips

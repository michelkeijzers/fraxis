// @file PassiveBuzzerTaskBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerTaskBuilder.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M00_System/Tasks/PassiveBuzzerTask.hpp"
#include "../../M00_System/WatchDog.hpp"
#include "../../M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReader.hpp"
#include "../../M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M81_RtosServices/RtosService/IRtosService.hpp"
#include "PassiveBuzzerContext.hpp"
#include <memory>
#include <utility>

namespace M10::PassiveBuzzer
{
    void PassiveBuzzerTaskBuilder::Build(
        M81::RtosService::IRtosService& rtosService,
        M80::PwmService::IPwmService& pwmService,
        PassiveBuzzerContext& context, 
        WatchDog& watchDog,
        M90::Assert::IAssert& assert, 
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    {
        std::unique_ptr<M81::RtosQueue::RtosQueue> rtosQueue =
            rtosService.CreateQueue(
                M30::PassiveBuzzer::PassiveBuzzerQueue::MESSAGE_QUEUE_LENGTH,
                M30::PassiveBuzzer::PassiveBuzzerQueue::
                    MESSAGE_QUEUE_ITEM_SIZE);
        context.SetQueue(
            std::make_unique<M30::PassiveBuzzer::PassiveBuzzerQueue>(
                *rtosQueue));
        context.SetRtosQueue(std::move(rtosQueue));

        context.SetDeviceModel(
            std::make_unique<M50::PassiveBuzzer::PassiveBuzzerDeviceModel>(
                assert, log, stringUtilities));

        context.SetModel(
            std::make_unique<M40::PassiveBuzzer::PassiveBuzzerDomainModel>(
                context.GetPassiveBuzzerDeviceModel(), context.GetDeviceModel(),
                assert, log));

        context.SetDeviceDriver(
            std::make_unique<M60::PassiveBuzzer::PassiveBuzzerDeviceDriver>(
                DeviceSettings::PIN_PASSIVE_BUZZER, pwmService,
                context.GetDeviceModel(),
                context.GetPassiveBuzzerDeviceModel(), assert,
                stringUtilities, &log));

        context.SetQueueReader(
            std::make_unique<M40::PassiveBuzzer::PassiveBuzzerQueueReader>(
                context.GetQueue(), context.GetModel(), assert, log,
                stringUtilities));

        context.SetTaskDeviceDriversDelegate(
            std::make_unique<
                M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate>(
                assert, log, context.GetModel(),
                context.GetPassiveBuzzerDeviceModel(),
                context.GetDeviceDriver()));

        CreateTask(context, watchDog, rtosService, assert, log);
    }

    void PassiveBuzzerTaskBuilder::CreateTask(
        PassiveBuzzerContext& context, WatchDog& watchDog,
        M81::RtosService::IRtosService& rtosService,
        M90::Assert::IAssert& assert, 
        M90::Log::ILog& log)
    {
        constexpr const char *TASK_NAME = "Passive Buzzer Task";
        constexpr uint16_t TASK_STACK_SIZE = 8192;
        constexpr uint8_t TASK_PRIORITY = 3;
        constexpr uint8_t TASK_CORE = 1;

        context.SetTask(std::make_unique<PassiveBuzzerTask>(
            context.GetQueueReader(), context.GetTaskDeviceDriversDelegate(),
            watchDog, assert, log));

        std::unique_ptr<M81::RtosTask::IRtosTask> rtosTask =
            rtosService.CreateTask(PassiveBuzzerTask::TaskEntry, TASK_NAME,
                                   TASK_STACK_SIZE, TASK_PRIORITY, TASK_CORE,
                                   &(context.GetTask()));

        context.GetTask().SetRtosTask(std::move(rtosTask));
        watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::PassiveBuzzerTask,
            TASK_PRIORITY, TASK_CORE, TASK_STACK_SIZE,
            M00::Tasks::PassiveBuzzerTask::TASK_QUEUES);
    }
} // namespace M10::PassiveBuzzer

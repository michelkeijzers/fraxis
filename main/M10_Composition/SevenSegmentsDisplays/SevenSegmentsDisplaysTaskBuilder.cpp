// @file SevenSegmentsDisplaysTaskBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SevenSegmentsDisplaysTaskBuilder.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M00_System/Tasks/SevenSegmentsDisplaysTask.hpp"
#include "../../M00_System/WatchDog.hpp"
#include "../../M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskDeviceDriversDelegate.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M81_RtosServices/RtosService/IRtosService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "SevenSegmentsDisplaysContext.hpp"
#include <memory>
#include <utility>

namespace M10::SevenSegmentsDisplays
{
    void SevenSegmentsDisplaysTaskBuilder::Build(
        M81::RtosService::IRtosService& rtosService,
        SevenSegmentsDisplaysContext& context,
        WatchDog& watchDog,
        M80::GpioService::IGpioService& gpioService,
        M90::Assert::IAssert& assert, 
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities)
    {
        std::unique_ptr<M81::RtosQueue::RtosQueue> rtosQueue =
            rtosService.CreateQueue(
                M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::
                    MESSAGE_QUEUE_LENGTH,
                M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::
                    MESSAGE_QUEUE_ITEM_SIZE);
        context.SetQueue(
            std::make_unique<
                M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue>(
                *rtosQueue));
        context.SetRtosQueue(std::move(rtosQueue));

        for (auto tm1637Id = static_cast<M30::Types::ETm1637Id>(0);
             tm1637Id < M30::Types::ETm1637Id::Last;
             tm1637Id = static_cast<M30::Types::ETm1637Id>(
                 static_cast<uint8_t>(tm1637Id) + 1))
        {
            uint8_t numberOfDigits =
                tm1637Id == M30::Types::ETm1637Id::CentralPanel
                    ? DeviceSettings::TM1637_CENTRAL_PANEL_NUMBER_OF_DIGITS
                    : DeviceSettings::TM1637_PLAYERS_NUMBER_OF_DIGITS;

            context.SetDeviceModel(
                tm1637Id,
                std::make_unique<M50::SevenSegmentsDisplays::Tm1637DeviceModel>(
                    numberOfDigits, assert, log, stringUtilities));

            context.SetModel(
                tm1637Id,
                std::make_unique<M40::SevenSegmentsDisplays::Tm1637DomainModel>(
                    context.GetTm1637DeviceModel(tm1637Id),
                    context.GetDeviceModel(tm1637Id), assert, log));

            context.SetDeviceDriver(
                tm1637Id, std::make_unique<
                              M60::SevenSegmentsDisplays::Tm1637DeviceDriver>(
                              context.GetDeviceModel(tm1637Id),
                              context.GetTm1637DeviceModel(tm1637Id),
                              GetDataPin(assert, tm1637Id),
                              GetClockPin(assert, tm1637Id), gpioService,
                              assert, stringUtilities));
        }

        context.SetQueueReader(
            std::make_unique<
                M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader>(
                context.GetQueue(), context.GetModels(), assert, log,
                stringUtilities));

        context.SetTaskDeviceDriversDelegate(
            std::make_unique<
                M60::SevenSegmentsDisplays::
                    SevenSegmentsDisplaysTaskDeviceDriversDelegate>(
                context.GetDeviceDrivers(), assert, log, timeUtilities));

        CreateTask(context, watchDog, rtosService, assert, log);
    }

    void SevenSegmentsDisplaysTaskBuilder::CreateTask(
        SevenSegmentsDisplaysContext& context, WatchDog& watchDog,
        M81::RtosService::IRtosService& rtosService,
        M90::Assert::IAssert& assert, 
        M90::Log::ILog& log)
    {
        constexpr const char *TASK_NAME = "Seven Segments Displays Task";
        constexpr uint16_t TASK_STACK_SIZE = 4096;
        constexpr uint8_t TASK_PRIORITY = 3;
        constexpr uint8_t TASK_CORE = 1;

        context.SetTask(std::make_unique<SevenSegmentsDisplaysTask>(
            context.GetQueueReader(), context.GetTaskDeviceDriversDelegate(),
            watchDog, assert, log));

        std::unique_ptr<M81::RtosTask::IRtosTask> rtosTask =
            rtosService.CreateTask(SevenSegmentsDisplaysTask::TaskEntry,
                                   TASK_NAME, TASK_STACK_SIZE, TASK_PRIORITY,
                                   TASK_CORE, &(context.GetTask()));

        context.GetTask().SetRtosTask(std::move(rtosTask));
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            {
                "SEG",
                static_cast<uint16_t>(
                    M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::
                        MESSAGE_QUEUE_LENGTH)
            }
        };
        watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::SevenSegmentsDisplaysTask,
            TASK_PRIORITY, TASK_CORE, TASK_STACK_SIZE, queues);
    }

    uint8_t SevenSegmentsDisplaysTaskBuilder::GetDataPin(
        M90::Assert::IAssert& assert, M30::Types::ETm1637Id tm1637Id) const
    {
        uint8_t dataPin = 0;

        switch (tm1637Id)
        {
        case M30::Types::ETm1637Id::CentralPanel:
            dataPin = DeviceSettings::PIN_TM1637_CENTRAL_PANEL_DATA;
            break;

        case M30::Types::ETm1637Id::Player1:
            dataPin = DeviceSettings::PIN_TM1637_PLAYER_1_DATA;
            break;

        case M30::Types::ETm1637Id::Player2:
            dataPin = DeviceSettings::PIN_TM1637_PLAYER_2_DATA;
            break;

        default:
            assert.Fail(M30::Types::ETaskId::System, "Unknown Tm1637 ID");
        }

        return dataPin;
    }

    uint8_t SevenSegmentsDisplaysTaskBuilder::GetClockPin(
        M90::Assert::IAssert& assert, M30::Types::ETm1637Id tm1637Id) const
    {
        uint8_t clockPin = 0;

        switch (tm1637Id)
        {
        case M30::Types::ETm1637Id::CentralPanel:
            clockPin = DeviceSettings::PIN_TM1637_CENTRAL_PANEL_CLOCK;
            break;

        case M30::Types::ETm1637Id::Player1:
            clockPin = DeviceSettings::PIN_TM1637_PLAYER_1_CLOCK;
            break;

        case M30::Types::ETm1637Id::Player2:
            clockPin = DeviceSettings::PIN_TM1637_PLAYER_2_CLOCK;
            break;

        default:
            assert.Fail(M30::Types::ETaskId::System, "Unknown Tm1637 ID");
        }

        return clockPin;
    }
} // namespace M10::SevenSegmentsDisplays

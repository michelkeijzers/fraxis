// @file ApplicationsTaskBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationsTaskBuilder.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M20_Applications/ApplicationsTask.hpp"
#include "../../M27_Menu/Renderer/StatesRenderer.hpp"
#include "../../M27_Menu/Renderer/Renderer.hpp"
#include "../../M27_Menu/States/States.hpp"
#include "../../M00_System/WatchDog.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M27_Menu/MenuApplication.hpp"
#include "../../M81_RtosServices/RtosService/IRtosService.hpp"
#include "ApplicationsContext.hpp"
#include <memory>
#include <utility>

namespace M10::Applications
{
    void ApplicationsTaskBuilder::Build(
        ApplicationsContext& applicationsContext,
        M30::I2c::I2cInputQueue& i2cInputQueue,
        M30::I2c::I2cOutputQueue& i2cOutputQueue,
        M30::LedStrips::LedStripsQueue& ledStripsQueue,
        M30::PassiveBuzzer::PassiveBuzzerQueue& passiveBuzzerQueue,
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue&
        sevenSegmentsDisplaysQueue,
        M30::Spi::SpiInputQueue& spiInputQueue,
        M30::Spi::SpiOutputQueue& spiOutputQueue,
        M00::WatchDog& watchDog,
        M81::RtosService::IRtosService& rtosService,
        M80::NvsService::INvsService& nvsService,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Log::ILog& log,
        M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities)
    {
        constexpr const char* TASK_NAME = "Applications Task";
        constexpr uint16_t TASK_STACK_SIZE = 16384;
        constexpr uint8_t TASK_PRIORITY = 3;
        constexpr uint8_t TASK_CORE = 1;

        // Declare 16KB stack, because NVS keeps arrays of favorites/nr of
        // starts/last start times and checks against them. This alone is twice:
        // (4 + 2 + 1) * nr of applications.

        applicationsContext.SetSend(
            std::make_unique<M20::Applications::Send>(
                assert));

        applicationsContext.SetI2cOutputQueueWriter(
            std::make_unique<M20::Queues::I2cOutputQueueWriter>(
                assert,
                log,
                stringUtilities,
                i2cOutputQueue));

        applicationsContext.SetLedStripsQueueWriter(
            std::make_unique<M20::Queues::LedStripsQueueWriter>(
                assert,
                log,
                stringUtilities,
                ledStripsQueue));

        applicationsContext.SetSevenSegmentsDisplaysQueueWriter(
            std::make_unique<M20::Queues::SevenSegmentsDisplaysQueueWriter>(
                assert,
                log,
                stringUtilities,
                sevenSegmentsDisplaysQueue));

        applicationsContext.SetNvsSettings(
            std::make_unique<M20::Nvs::NvsSettings>(
                nvsService,
                assert,
                log,
                applicationsContext.GetI2cOutputQueueWriter(),
                applicationsContext.GetLedStripsQueueWriter(),
                applicationsContext.GetSevenSegmentsDisplaysQueueWriter()));

        applicationsContext.SetStates(
            std::make_unique<M27::States::States>(
                applicationsContext.MakeApplicationCommandsResolver(),
                applicationsContext.GetNvsSettings(),
                randomService,
                assert,
                mathUtilities,
                timeUtilities));

        applicationsContext.SetStatesRenderer(
            std::make_unique<M27::Renderer::StatesRenderer>(
                applicationsContext.GetStates(),
                assert,
                containerUtilities));

        applicationsContext.SetRenderer(
            std::make_unique<M27::Renderer::Renderer>(
                applicationsContext.GetStatesRenderer(),
                assert,
                stringUtilities,
                applicationsContext.GetStates()));

        applicationsContext.SetMenuApplication(
            std::make_unique<M27::MenuApplication>(
                [&applicationsContext]
                {
                    return applicationsContext.GetApplicationsManager().IsMenuApplicationActive();
                },
                applicationsContext.GetSend(),
                applicationsContext.GetRenderer(),
                applicationsContext.GetStates(),
                randomService,
                stringUtilities));

        applicationsContext.SetApplicationsManager(
            std::make_unique<M20::ApplicationsManager>(
                applicationsContext.GetSend(), 
                applicationsContext.GetNvsSettings(),
                applicationsContext.GetMenuApplication(),
                randomService,
                assert,
                stringUtilities));

        applicationsContext.SetTask(std::make_unique<M20::ApplicationsTask>(
            applicationsContext.GetApplicationsManager(),
            i2cInputQueue,
            i2cOutputQueue,
            ledStripsQueue,
            passiveBuzzerQueue,
            sevenSegmentsDisplaysQueue,
            spiInputQueue,
            spiOutputQueue, 
            nvsService,
            watchDog,
            assert,
            log,
            stringUtilities,
            timeUtilities));

        std::unique_ptr<M81::RtosTask::IRtosTask> rtosTask =
            rtosService.CreateTask(
                M20::ApplicationsTask::TaskEntry, TASK_NAME, TASK_STACK_SIZE,
                TASK_PRIORITY, TASK_CORE, &(applicationsContext.GetTask()));

        applicationsContext.GetTask().SetRtosTask(std::move(rtosTask));
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            {
                "I2CI",
                static_cast<uint16_t>(
                    M30::I2c::I2cInputQueue::MESSAGE_QUEUE_LENGTH)
            },
            {
                "SPII",
                static_cast<uint16_t>(
                    M30::Spi::SpiInputQueue::MESSAGE_QUEUE_LENGTH)
            }
        };
        watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::ApplicationsTask,
            TASK_PRIORITY, TASK_CORE, TASK_STACK_SIZE, queues);
    }
} // namespace M10::Applications

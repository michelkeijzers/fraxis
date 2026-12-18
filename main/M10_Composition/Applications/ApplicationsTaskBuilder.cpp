// @file ApplicationsTaskBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationsTaskBuilder.hpp"
#include "../../M20_Applications/ApplicationsTask.hpp"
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
        constexpr const char *TASK_NAME = "Applications Task";
        constexpr uint16_t TASK_STACK_SIZE = 16384;
        constexpr uint8_t TASK_PRIORITY = 3;
        constexpr uint8_t TASK_CORE = 1;

        // Declare 16KB stack, because NVS keeps arrays of favorites/nr of
        // starts/last start times and checks against them. This alone is twice:
        // (4 + 2 + 1) * nr of applications.

        applicationsContext.SetTask(std::make_unique<M20::ApplicationsTask>(
            i2cInputQueue, i2cOutputQueue, ledStripsQueue, passiveBuzzerQueue,
            sevenSegmentsDisplaysQueue, spiInputQueue, spiOutputQueue,
            nvsService, randomService, assert, containerUtilities, log,
            mathUtilities, stringUtilities, timeUtilities));

        M81::RtosTask::IRtosTask *applicationsRtosTask = rtosService.CreateTask(
            M20::ApplicationsTask::TaskEntry, TASK_NAME, TASK_STACK_SIZE,
            TASK_PRIORITY, TASK_CORE,& (applicationsContext.GetTask()));

        applicationsContext.GetTask().SetRtosTask(*applicationsRtosTask);
    }
} // namespace M10::Applications
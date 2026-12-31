// @file ApplicationsContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/Applications/ApplicationsContext.hpp"
#include "../../../main/M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../../main/M20_Applications/Applications/Send.hpp"
#include "../../../main/M20_Applications/ApplicationsManager.hpp"
#include "../../../main/M20_Applications/ApplicationsTask.hpp"
#include "../../../main/M20_Applications/Nvs/NvsSettings.hpp"
#include "../../../main/M20_Applications/Queues/I2cOutputQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/LedStripsQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/SevenSegmentsDisplaysQueueWriter.hpp"
#include "../../../main/M27_Menu/MenuApplication.hpp"
#include "../../../main/M27_Menu/Renderer/Renderer.hpp"
#include "../../../main/M27_Menu/Renderer/StatesRenderer.hpp"
#include "../../../main/M27_Menu/States/States.hpp"
#include "../../../main/M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../../main/M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../main/M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../../main/M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../../main/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiOutputQueue.hpp"
#include "M10TestDoubles.hpp"
#include <memory>
#include <utility>

namespace M10::CompositionTests
{
    TEST(ApplicationsContextTest, SettersStoreInstances)
    {
        M10::UnitTests::TestEnvironment env;

        auto i2cInputQueue = std::make_unique<M30::I2c::I2cInputQueue>(
            env.rtosQueue);
        auto i2cOutputQueue = std::make_unique<M30::I2c::I2cOutputQueue>(
            env.rtosQueue);
        auto ledStripsQueue =
            std::make_unique<M30::LedStrips::LedStripsQueue>(
                env.rtosQueue);
        auto passiveBuzzerQueue = std::make_unique<
            M30::PassiveBuzzer::PassiveBuzzerQueue>(env.rtosQueue);
        auto sevenSegmentsDisplaysQueue = std::make_unique<
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue>(
            env.rtosQueue);
        auto spiInputQueue = std::make_unique<M30::Spi::SpiInputQueue>(
            env.rtosQueue);
        auto spiOutputQueue = std::make_unique<M30::Spi::SpiOutputQueue>(
            env.rtosQueue);

        M10::Applications::ApplicationsContext context;

        auto i2cOutputQueueWriter = std::make_unique<
            M20::Queues::I2cOutputQueueWriter>(
            env.assertion, env.log, env.stringUtilities, *i2cOutputQueue);
        auto ledStripsQueueWriter = std::make_unique<
            M20::Queues::LedStripsQueueWriter>(
            env.assertion, env.log, env.stringUtilities, *ledStripsQueue);
        auto sevenSegmentsDisplaysQueueWriter = std::make_unique<
            M20::Queues::SevenSegmentsDisplaysQueueWriter>(
            env.assertion, env.log, env.stringUtilities,
            *sevenSegmentsDisplaysQueue);
        auto send = std::make_unique<M20::Applications::Send>(
            env.assertion);
        auto nvsSettings = std::make_unique<M20::Nvs::NvsSettings>(
            env.nvs, env.assertion, env.log, *i2cOutputQueueWriter,
            *ledStripsQueueWriter, *sevenSegmentsDisplaysQueueWriter);

        auto states = std::make_unique<M27::States::States>(
            context.MakeApplicationCommandsResolver(), *nvsSettings,
            env.random, env.assertion, env.mathUtilities,
            env.timeUtilities);
        auto statesRenderer =
            std::make_unique<M27::Renderer::StatesRenderer>(
                *states, env.assertion, env.containerUtilities);
        auto renderer = std::make_unique<M27::Renderer::Renderer>(
            *statesRenderer, env.assertion, env.stringUtilities, *states);
        auto menuApplication = std::make_unique<M27::MenuApplication>(
            []() { return false; }, *send, *renderer, *states, env.random,
            env.stringUtilities);
        auto applicationsManager =
            std::make_unique<M20::ApplicationsManager>(
                *send, *nvsSettings, *menuApplication, env.random,
                env.assertion, env.stringUtilities);
        auto task = std::make_unique<M20::ApplicationsTask>(
            *applicationsManager, *i2cInputQueue, *i2cOutputQueue,
            *ledStripsQueue, *passiveBuzzerQueue,
            *sevenSegmentsDisplaysQueue, *spiInputQueue, *spiOutputQueue,
            env.nvs, env.watchDog, env.assertion, env.log,
            env.stringUtilities, env.timeUtilities);

        M20::Queues::I2cOutputQueueWriter* i2cOutputQueueWriterPtr =
            i2cOutputQueueWriter.get();
        M20::Queues::LedStripsQueueWriter* ledStripsQueueWriterPtr =
            ledStripsQueueWriter.get();
        M20::Queues::SevenSegmentsDisplaysQueueWriter*
            sevenSegmentsDisplaysQueueWriterPtr =
                sevenSegmentsDisplaysQueueWriter.get();
        M20::Applications::Send* sendPtr = send.get();
        M20::Nvs::NvsSettings* nvsSettingsPtr = nvsSettings.get();
        M27::States::States* statesPtr = states.get();
        M27::Renderer::StatesRenderer* statesRendererPtr =
            statesRenderer.get();
        M27::Renderer::Renderer* rendererPtr = renderer.get();
        M27::MenuApplication* menuApplicationPtr = menuApplication.get();
        M20::ApplicationsManager* applicationsManagerPtr =
            applicationsManager.get();
        M20::ApplicationsTask* taskPtr = task.get();

        context.SetTask(std::move(task));
        context.SetI2cOutputQueueWriter(std::move(i2cOutputQueueWriter));
        context.SetLedStripsQueueWriter(std::move(ledStripsQueueWriter));
        context.SetSevenSegmentsDisplaysQueueWriter(
            std::move(sevenSegmentsDisplaysQueueWriter));
        context.SetSend(std::move(send));
        context.SetNvsSettings(std::move(nvsSettings));
        context.SetStates(std::move(states));
        context.SetStatesRenderer(std::move(statesRenderer));
        context.SetRenderer(std::move(renderer));
        context.SetMenuApplication(std::move(menuApplication));
        context.SetApplicationsManager(std::move(applicationsManager));

        EXPECT_EQ(&context.GetTask(), taskPtr);
        EXPECT_EQ(
            &context.GetI2cOutputQueueWriter(), i2cOutputQueueWriterPtr);
        EXPECT_EQ(
            &context.GetLedStripsQueueWriter(), ledStripsQueueWriterPtr);
        EXPECT_EQ(
            &context.GetSevenSegmentsDisplaysQueueWriter(),
            sevenSegmentsDisplaysQueueWriterPtr);
        EXPECT_EQ(&context.GetSend(), sendPtr);
        EXPECT_EQ(&context.GetNvsSettings(), nvsSettingsPtr);
        EXPECT_EQ(&context.GetStates(), statesPtr);
        EXPECT_EQ(&context.GetStatesRenderer(), statesRendererPtr);
        EXPECT_EQ(&context.GetRenderer(), rendererPtr);
        EXPECT_EQ(&context.GetMenuApplication(), menuApplicationPtr);
        EXPECT_EQ(
            &context.GetApplicationsManager(), applicationsManagerPtr);

        M20::IApplicationCommands& commands =
            context.MakeApplicationCommandsResolver()();
        EXPECT_EQ(
            &commands,
            static_cast<M20::IApplicationCommands*>(
                applicationsManagerPtr));
    }
}

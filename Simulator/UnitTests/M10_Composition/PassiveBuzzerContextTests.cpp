// @file PassiveBuzzerContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/PassiveBuzzer/PassiveBuzzerContext.hpp"
#include "../../../main/M00_System/DeviceSettings.hpp"
#include "../../../main/M00_System/Tasks/PassiveBuzzerTask.hpp"
#include "../../../main/M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../../main/M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.hpp"
#include "../../../main/M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReader.hpp"
#include "../../../main/M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../../main/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.hpp"
#include "../../../main/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include "../../../main/M80_Services/PwmService/HostPwmService.hpp"
#include "M10TestDoubles.hpp"
#include <memory>
#include <utility>

namespace M10::CompositionTests
{
    TEST(PassiveBuzzerContextTest, SettersStoreInstances)
    {
        M10::UnitTests::TestEnvironment env;

        auto queue =
            std::make_unique<M30::PassiveBuzzer::PassiveBuzzerQueue>(
                env.rtosQueue);
        auto deviceModel =
            std::make_unique<M50::PassiveBuzzer::PassiveBuzzerDeviceModel>(
                env.assertion, env.log, env.stringUtilities);
        auto model =
            std::make_unique<M40::PassiveBuzzer::PassiveBuzzerDomainModel>(
                *deviceModel, *deviceModel, env.assertion, env.log);
        M80::PwmService::HostPwmService pwm{ env.assertion };
        auto deviceDriver = std::make_unique<
            M60::PassiveBuzzer::PassiveBuzzerDeviceDriver>(
            M00::DeviceSettings::PIN_PASSIVE_BUZZER, pwm, *deviceModel,
            *deviceModel, env.assertion, env.stringUtilities);
        auto queueReader = std::make_unique<
            M40::PassiveBuzzer::PassiveBuzzerQueueReader>(
            *queue, *model, env.assertion, env.log, env.stringUtilities);
        auto delegate = std::make_unique<
            M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate>(
            env.assertion, env.log, *model, *deviceModel, *deviceDriver);
        auto task = std::make_unique<M00::Tasks::PassiveBuzzerTask>(
            *queueReader, *delegate, env.watchDog, env.assertion, env.log);

        M30::PassiveBuzzer::PassiveBuzzerQueue* queuePtr = queue.get();
        M50::PassiveBuzzer::PassiveBuzzerDeviceModel* deviceModelPtr =
            deviceModel.get();
        M40::PassiveBuzzer::PassiveBuzzerDomainModel* modelPtr = model.get();
        M60::PassiveBuzzer::PassiveBuzzerDeviceDriver* deviceDriverPtr =
            deviceDriver.get();
        M40::PassiveBuzzer::PassiveBuzzerQueueReader* queueReaderPtr =
            queueReader.get();
        M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate*
            delegatePtr = delegate.get();
        M00::Tasks::PassiveBuzzerTask* taskPtr = task.get();

        M10::PassiveBuzzer::PassiveBuzzerContext context;
        context.SetQueue(std::move(queue));
        context.SetRtosQueue(
            std::make_unique<M81::RtosQueue::HostRtosQueue>(
                env.assertion, 2, sizeof(uint32_t)));
        context.SetDeviceModel(std::move(deviceModel));
        context.SetModel(std::move(model));
        context.SetDeviceDriver(std::move(deviceDriver));
        context.SetQueueReader(std::move(queueReader));
        context.SetTaskDeviceDriversDelegate(std::move(delegate));
        context.SetTask(std::move(task));

        EXPECT_EQ(&context.GetQueue(), queuePtr);
        EXPECT_EQ(
            &context.GetDeviceModel(),
            static_cast<M50::IDeviceModel*>(deviceModelPtr));
        EXPECT_EQ(
            &context.GetPassiveBuzzerDeviceModel(),
            static_cast<M50::PassiveBuzzer::IPassiveBuzzerDeviceModel*>(
                deviceModelPtr));
        EXPECT_EQ(&context.GetModel(), modelPtr);
        EXPECT_EQ(&context.GetDeviceDriver(), deviceDriverPtr);
        EXPECT_EQ(&context.GetQueueReader(), queueReaderPtr);
        EXPECT_EQ(&context.GetTaskDeviceDriversDelegate(), delegatePtr);
        EXPECT_EQ(&context.GetTask(), taskPtr);
    }

    TEST(PassiveBuzzerContextTest, InitializeKeepsTask)
    {
        M10::UnitTests::TestEnvironment env;

        auto queue =
            std::make_unique<M30::PassiveBuzzer::PassiveBuzzerQueue>(
                env.rtosQueue);
        auto deviceModel =
            std::make_unique<M50::PassiveBuzzer::PassiveBuzzerDeviceModel>(
                env.assertion, env.log, env.stringUtilities);
        auto model =
            std::make_unique<M40::PassiveBuzzer::PassiveBuzzerDomainModel>(
                *deviceModel, *deviceModel, env.assertion, env.log);
        M80::PwmService::HostPwmService pwm{ env.assertion };
        M10::PassiveBuzzer::PassiveBuzzerContext context;
        auto deviceDriver = std::make_unique<
            M60::PassiveBuzzer::PassiveBuzzerDeviceDriver>(
            M00::DeviceSettings::PIN_PASSIVE_BUZZER, pwm, *deviceModel,
            *deviceModel, env.assertion, env.stringUtilities);
        auto queueReader = std::make_unique<
            M40::PassiveBuzzer::PassiveBuzzerQueueReader>(
            *queue, *model, env.assertion, env.log, env.stringUtilities);
        auto delegate = std::make_unique<
            M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate>(
            env.assertion, env.log, *model, *deviceModel, *deviceDriver);
        auto task = std::make_unique<M00::Tasks::PassiveBuzzerTask>(
            *queueReader, *delegate, env.watchDog, env.assertion, env.log);
        M00::Tasks::PassiveBuzzerTask* taskPtr = task.get();

        // Declared after the dependencies so the context is destroyed first.
        M10::PassiveBuzzer::PassiveBuzzerContext context;
        context.SetQueue(std::move(queue));
        context.SetDeviceModel(std::move(deviceModel));
        context.SetModel(std::move(model));
        context.SetDeviceDriver(std::move(deviceDriver));
        context.SetQueueReader(std::move(queueReader));
        context.SetTaskDeviceDriversDelegate(std::move(delegate));
        context.SetTask(std::move(task));

        context.Initialize();

        EXPECT_EQ(&context.GetTask(), taskPtr);
        EXPECT_TRUE(context.GetDeviceDriver().IsInitialized());
    }
}

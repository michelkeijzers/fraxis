// @file SevenSegmentsDisplaysContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/SevenSegmentsDisplays/SevenSegmentsDisplaysContext.hpp"
#include "../../../main/M00_System/Tasks/SevenSegmentsDisplaysTask.hpp"
#include "../../../main/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../../main/M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.hpp"
#include "../../../main/M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.hpp"
#include "../../../main/M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../../main/M60_DeviceDrivers/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskDeviceDriversDelegate.hpp"
#include "../../../main/M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.hpp"
#include "M10TestDoubles.hpp"
#include <array>
#include <memory>
#include <utility>

namespace M10::CompositionTests
{
    TEST(SevenSegmentsDisplaysContextTest, SettersStoreInstancesForAllIds)
    {
        M10::UnitTests::TestEnvironment env;
        M10::SevenSegmentsDisplays::SevenSegmentsDisplaysContext context;

        auto queue = std::make_unique<
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue>(
            env.rtosQueue);
        context.SetQueue(std::move(queue));
        context.SetRtosQueue(
            std::make_unique<M81::RtosQueue::WindowsRtosQueue>(
                env.assertion, 2, sizeof(uint32_t)));

        constexpr std::size_t numberOfIds =
            static_cast<std::size_t>(M30::Types::ETm1637Id::Last);
        std::array<
            M50::SevenSegmentsDisplays::Tm1637DeviceModel*, numberOfIds>
            deviceModelPtrs{};
        std::array<
            M40::SevenSegmentsDisplays::Tm1637DomainModel*, numberOfIds>
            modelPtrs{};
        std::array<
            M60::SevenSegmentsDisplays::Tm1637DeviceDriver*, numberOfIds>
            driverPtrs{};

        for (uint8_t index = 0; index < numberOfIds; ++index)
        {
            const auto tm1637Id =
                static_cast<M30::Types::ETm1637Id>(index);

            auto deviceModel = std::make_unique<
                M50::SevenSegmentsDisplays::Tm1637DeviceModel>(
                8, env.assertion, env.log, env.stringUtilities);
            deviceModelPtrs[index] = deviceModel.get();
            context.SetDeviceModel(tm1637Id, std::move(deviceModel));

            auto model = std::make_unique<
                M40::SevenSegmentsDisplays::Tm1637DomainModel>(
                context.GetTm1637DeviceModel(tm1637Id),
                context.GetDeviceModel(tm1637Id), env.assertion, env.log);
            modelPtrs[index] = model.get();
            context.SetModel(tm1637Id, std::move(model));

            auto deviceDriver = std::make_unique<
                M60::SevenSegmentsDisplays::Tm1637DeviceDriver>(
                context.GetDeviceModel(tm1637Id),
                context.GetTm1637DeviceModel(tm1637Id), 1, 2, env.gpio,
                env.assertion, env.stringUtilities);
            driverPtrs[index] = deviceDriver.get();
            context.SetDeviceDriver(tm1637Id, std::move(deviceDriver));
        }

        for (uint8_t index = 0; index < numberOfIds; ++index)
        {
            const auto tm1637Id =
                static_cast<M30::Types::ETm1637Id>(index);

            EXPECT_EQ(
                &context.GetDeviceModel(tm1637Id),
                static_cast<M50::IDeviceModel*>(deviceModelPtrs[index]));
            EXPECT_EQ(
                &context.GetTm1637DeviceModel(tm1637Id),
                static_cast<
                    M50::SevenSegmentsDisplays::ITm1637DeviceModel*>(
                    deviceModelPtrs[index]));
            EXPECT_EQ(&context.GetModel(tm1637Id), modelPtrs[index]);
            EXPECT_EQ(
                &context.GetDeviceDriver(tm1637Id),
                static_cast<
                    M60::SevenSegmentsDisplays::ITm1637DeviceDriver*>(
                    driverPtrs[index]));
            EXPECT_EQ(
                context.GetModels()[index].get(), modelPtrs[index]);
            EXPECT_EQ(
                context.GetTm1637DeviceModels()[index].get(),
                deviceModelPtrs[index]);
            EXPECT_EQ(
                context.GetDeviceDrivers()[index].get(),
                driverPtrs[index]);
        }

        auto queueReader = std::make_unique<
            M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader>(
            context.GetQueue(), context.GetModels(), env.assertion, env.log,
            env.stringUtilities);
        M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader*
            queueReaderPtr = queueReader.get();
        context.SetQueueReader(std::move(queueReader));

        auto delegate = std::make_unique<
            M60::SevenSegmentsDisplays::
                SevenSegmentsDisplaysTaskDeviceDriversDelegate>(
            context.GetDeviceDrivers(), env.assertion, env.log,
            env.timeUtilities);
        M60::SevenSegmentsDisplays::
            SevenSegmentsDisplaysTaskDeviceDriversDelegate* delegatePtr =
                delegate.get();
        context.SetTaskDeviceDriversDelegate(std::move(delegate));

        auto task = std::make_unique<M00::Tasks::SevenSegmentsDisplaysTask>(
            context.GetQueueReader(), context.GetTaskDeviceDriversDelegate(),
            env.watchDog, env.assertion, env.log);
        M00::Tasks::SevenSegmentsDisplaysTask* taskPtr = task.get();
        context.SetTask(std::move(task));

        EXPECT_EQ(&context.GetQueueReader(), queueReaderPtr);
        EXPECT_EQ(&context.GetTaskDeviceDriversDelegate(), delegatePtr);
        EXPECT_EQ(&context.GetTask(), taskPtr);
    }
}

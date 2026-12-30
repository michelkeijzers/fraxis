// @file LedStripsContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/LedStrips/LedStripsContext.hpp"
#include "../../../main/M00_System/DeviceSettings.hpp"
#include "../../../main/M00_System/Tasks/LedStripsTask.hpp"
#include "../../../main/M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../../main/M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../../../main/M40_DomainModels/LedStrips/LedStripsQueueReader.hpp"
#include "../../../main/M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "../../../main/M60_DeviceDrivers/Ws28xx/Ws2812Rmt.hpp"
#include "../../../main/M60_DeviceDrivers/Ws28xx/Ws28xxDeviceDriver.hpp"
#include "../../../main/M60_DeviceDrivers/Ws28xx/Ws28xxTaskDeviceDriversDelegate.hpp"
#include "M10TestDoubles.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

namespace M10::CompositionTests
{
    TEST(LedStripsContextTest, SettersStoreInstancesForAllPanels)
    {
        M10::UnitTests::TestEnvironment env;
        M10::LedStrips::LedStripsContext context;

        constexpr uint8_t numberOfPanels =
            M00::DeviceSettings::NUMBER_OF_LED_PANELS;
        std::array<M50::Ws28xx::Ws28xxDeviceModel*, numberOfPanels>
            deviceModelPtrs{};
        std::array<M60::Ws28xx::Ws2812Rmt*, numberOfPanels> rmtPtrs{};
        std::array<M60::Ws28xx::Ws28xxDeviceDriver*, numberOfPanels>
            driverPtrs{};

        for (uint8_t panelIndex = 0; panelIndex < numberOfPanels;
             ++panelIndex)
        {
            const M00::DeviceSettings::LedPanelSettings& panel =
                M00::DeviceSettings::LED_PANELS[panelIndex];

            auto deviceModel =
                std::make_unique<M50::Ws28xx::Ws28xxDeviceModel>(
                    panel.numberOfLeds, panel.maxCurrentConsumptionInMa,
                    env.assertion, env.log, env.stringUtilities);
            deviceModelPtrs[panelIndex] = deviceModel.get();
            context.SetDeviceModel(panelIndex, std::move(deviceModel));

            auto ws2812Rmt = std::make_unique<M60::Ws28xx::Ws2812Rmt>(
                env.assertion, panel.dataPin, panel.rmtChannel,
                panel.numberOfLeds, env.rmt);
            rmtPtrs[panelIndex] = ws2812Rmt.get();
            context.SetWs2812Rmt(panelIndex, std::move(ws2812Rmt));

            auto deviceDriver =
                std::make_unique<M60::Ws28xx::Ws28xxDeviceDriver>(
                    context.GetDeviceModel(panelIndex),
                    context.GetWs28xxDeviceModel(panelIndex),
                    panel.numberOfLeds, context.GetWs2812Rmt(panelIndex),
                    env.assertion, env.stringUtilities);
            driverPtrs[panelIndex] = deviceDriver.get();
            context.SetDeviceDriver(panelIndex, std::move(deviceDriver));
        }

        for (uint8_t panelIndex = 0; panelIndex < numberOfPanels;
             ++panelIndex)
        {
            EXPECT_EQ(
                &context.GetDeviceModel(panelIndex),
                static_cast<M50::IDeviceModel*>(
                    deviceModelPtrs[panelIndex]));
            EXPECT_EQ(
                &context.GetWs28xxDeviceModel(panelIndex),
                static_cast<M50::Ws28xx::IWs28xxDeviceModel*>(
                    deviceModelPtrs[panelIndex]));
            EXPECT_EQ(
                &context.GetWs2812Rmt(panelIndex),
                rmtPtrs[panelIndex]);
            EXPECT_EQ(
                &context.GetDeviceDriver(panelIndex),
                static_cast<M60::Ws28xx::IWs28xxDeviceDriver*>(
                    driverPtrs[panelIndex]));
        }

        constexpr uint8_t stripsPanel =
            M00::DeviceSettings::LED_PANEL_STRIPS_5X72;
        EXPECT_EQ(
            &context.GetDeviceModel(),
            static_cast<M50::IDeviceModel*>(
                deviceModelPtrs[stripsPanel]));
        EXPECT_EQ(
            &context.GetWs28xxDeviceModel(),
            static_cast<M50::Ws28xx::IWs28xxDeviceModel*>(
                deviceModelPtrs[stripsPanel]));
        EXPECT_EQ(&context.GetWs2812Rmt(), rmtPtrs[stripsPanel]);
        EXPECT_EQ(
            &context.GetDeviceDriver(),
            static_cast<M60::Ws28xx::IWs28xxDeviceDriver*>(
                driverPtrs[stripsPanel]));

        auto queue = std::make_unique<M30::LedStrips::LedStripsQueue>(
            env.rtosQueue);
        M30::LedStrips::LedStripsQueue* queuePtr = queue.get();
        context.SetQueue(std::move(queue));
        context.SetRtosQueue(
            std::make_unique<M81::RtosQueue::WindowsRtosQueue>(
                env.assertion, 2, sizeof(uint32_t)));

        std::array<M50::Ws28xx::IWs28xxDeviceModel*, numberOfPanels>
            ws28xxModels{};
        for (uint8_t panelIndex = 0; panelIndex < numberOfPanels;
             ++panelIndex)
        {
            ws28xxModels[panelIndex] =
                &context.GetWs28xxDeviceModel(panelIndex);
        }

        auto model = std::make_unique<
            M40::LedStrips::LedStripsDomainModel>(
            ws28xxModels, context.GetDeviceModel(stripsPanel),
            env.assertion, env.log, env.algorithm);
        M40::LedStrips::LedStripsDomainModel* modelPtr = model.get();
        context.SetModel(std::move(model));

        auto queueReader = std::make_unique<
            M40::LedStrips::LedStripsQueueReader>(
            context.GetQueue(), context.GetModel(), env.assertion, env.log,
            env.stringUtilities);
        M40::LedStrips::LedStripsQueueReader* queueReaderPtr =
            queueReader.get();
        context.SetQueueReader(std::move(queueReader));

        std::vector<M60::Ws28xx::IWs28xxDeviceDriver*> deviceDrivers;
        deviceDrivers.reserve(numberOfPanels);
        for (uint8_t panelIndex = 0; panelIndex < numberOfPanels;
             ++panelIndex)
        {
            deviceDrivers.push_back(&context.GetDeviceDriver(panelIndex));
        }

        auto delegate = std::make_unique<
            M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate>(
            std::move(deviceDrivers), env.assertion, env.log);
        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate* delegatePtr =
            delegate.get();
        context.SetTaskDeviceDriversDelegate(std::move(delegate));

        auto task = std::make_unique<M00::Tasks::LedStripsTask>(
            context.GetQueueReader(), context.GetTaskDeviceDriversDelegate(),
            env.watchDog, env.assertion, env.log);
        M00::Tasks::LedStripsTask* taskPtr = task.get();
        context.SetTask(std::move(task));

        EXPECT_EQ(&context.GetQueue(), queuePtr);
        EXPECT_EQ(&context.GetQueueReader(), queueReaderPtr);
        EXPECT_EQ(&context.GetModel(), modelPtr);
        EXPECT_EQ(&context.GetTaskDeviceDriversDelegate(), delegatePtr);
        EXPECT_EQ(&context.GetTask(), taskPtr);
    }
}

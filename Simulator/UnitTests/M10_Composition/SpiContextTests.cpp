// @file SpiContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/Spi/SpiContext.hpp"
#include "../../../main/M00_System/DeviceSettings.hpp"
#include "../../../main/M00_System/Tasks/SpiTask.hpp"
#include "../../../main/M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../../main/M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../../main/M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../../main/M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../../main/M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../../main/M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.hpp"
#include "../../../main/M60_DeviceDrivers/Spi/SpiDeviceDriver.hpp"
#include "../../../main/M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.hpp"
#include "M10TestDoubles.hpp"
#include <memory>
#include <utility>

namespace M10::CompositionTests
{
    TEST(SpiContextTest, SettersStoreInstances)
    {
        M10::UnitTests::TestEnvironment env;

        auto inputQueue = std::make_unique<M30::Spi::SpiInputQueue>(
            env.rtosQueue);
        auto outputQueue = std::make_unique<M30::Spi::SpiOutputQueue>(
            env.rtosQueue);
        auto spiDeviceDriver = std::make_unique<
            M60::SpiService::SpiDeviceDriver>(
            M00::DeviceSettings::SPI_PORT, M00::DeviceSettings::SPI_MOSI_PIN,
            M00::DeviceSettings::SPI_MISO_PIN,
            M00::DeviceSettings::SPI_SCLK_PIN,
            M00::DeviceSettings::SPI_CS_PIN,
            M00::DeviceSettings::SPI_FREQUENCY, env.spi, env.assertion);
        auto deviceModel = std::make_unique<
            M50::SpiService::MicroSdCardDeviceModel>(
            env.assertion, env.log, env.stringUtilities);
        deviceModel->SetSpiPort(M00::DeviceSettings::SPI_PORT);
        deviceModel->SetCsPin(M00::DeviceSettings::SPI_CS_PIN);
        auto deviceDriver = std::make_unique<
            M60::SpiService::MicroSdCardDeviceDriver>(
            *deviceModel, *deviceModel, *spiDeviceDriver, env.assertion,
            env.stringUtilities);
        auto model = std::make_unique<
            M40::SpiService::MicroSdCardDomainModel>(
            *deviceModel, *deviceModel, env.assertion, env.log);
        auto inputQueueWriter = std::make_unique<
            M40::SpiService::SpiInputQueueWriter>(
            *inputQueue, env.assertion, env.log,
            env.stringUtilities);
        auto outputQueueReader = std::make_unique<
            M40::SpiService::SpiOutputQueueReader>(
            *outputQueue, *model, env.assertion, env.log,
            env.stringUtilities);
        auto delegate = std::make_unique<
            M60::SpiService::SpiTaskDeviceDriversDelegate>(
            *outputQueueReader, *inputQueueWriter, env.assertion, env.log);
        auto task = std::make_unique<M00::Tasks::SpiTask>(
            *outputQueueReader, *delegate, env.watchDog, env.assertion,
            env.log);

        M30::Spi::SpiInputQueue* inputQueuePtr = inputQueue.get();
        M30::Spi::SpiOutputQueue* outputQueuePtr = outputQueue.get();
        M60::SpiService::SpiDeviceDriver* spiDeviceDriverPtr =
            spiDeviceDriver.get();
        M50::SpiService::MicroSdCardDeviceModel* deviceModelPtr =
            deviceModel.get();
        M60::SpiService::MicroSdCardDeviceDriver* deviceDriverPtr =
            deviceDriver.get();
        M40::SpiService::MicroSdCardDomainModel* modelPtr = model.get();
        M40::SpiService::SpiInputQueueWriter* inputQueueWriterPtr =
            inputQueueWriter.get();
        M40::SpiService::SpiOutputQueueReader* outputQueueReaderPtr =
            outputQueueReader.get();
        M60::SpiService::SpiTaskDeviceDriversDelegate* delegatePtr =
            delegate.get();
        M00::Tasks::SpiTask* taskPtr = task.get();

        M10::Spi::SpiContext context;
        context.SetInputQueue(std::move(inputQueue));
        context.SetRtosInputQueue(
            std::make_unique<M81::RtosQueue::WindowsRtosQueue>(
                env.assertion, 2, sizeof(uint32_t)));
        context.SetOutputQueue(std::move(outputQueue));
        context.SetRtosOutputQueue(
            std::make_unique<M81::RtosQueue::WindowsRtosQueue>(
                env.assertion, 2, sizeof(uint32_t)));
        context.SetSpiDeviceDriver(std::move(spiDeviceDriver));
        context.SetDeviceModel(std::move(deviceModel));
        context.SetDeviceDriver(std::move(deviceDriver));
        context.SetModel(std::move(model));
        context.SetInputQueueWriter(std::move(inputQueueWriter));
        context.SetOutputQueueReader(std::move(outputQueueReader));
        context.SetTaskDeviceDriversDelegate(std::move(delegate));
        context.SetTask(std::move(task));

        EXPECT_EQ(&context.GetInputQueue(), inputQueuePtr);
        EXPECT_EQ(&context.GetOutputQueue(), outputQueuePtr);
        EXPECT_EQ(
            &context.GetSpiDeviceDriver(),
            static_cast<M60::SpiService::ISpiDeviceDriver*>(
                spiDeviceDriverPtr));
        EXPECT_EQ(
            &context.GetDeviceModel(),
            static_cast<M50::IDeviceModel*>(deviceModelPtr));
        EXPECT_EQ(
            &context.GetMicroSdCardDeviceModel(),
            static_cast<M50::SpiService::IMicroSdCardDeviceModel*>(
                deviceModelPtr));
        EXPECT_EQ(&context.GetDeviceDriver(), deviceDriverPtr);
        EXPECT_EQ(&context.GetModel(), modelPtr);
        EXPECT_EQ(&context.GetInputQueueWriter(), inputQueueWriterPtr);
        EXPECT_EQ(&context.GetOutputQueueReader(), outputQueueReaderPtr);
        EXPECT_EQ(&context.GetTaskDeviceDriversDelegate(), delegatePtr);
        EXPECT_EQ(&context.GetTask(), taskPtr);
    }
}

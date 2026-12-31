// @file SpiTaskBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiTaskBuilder.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M00_System/Tasks/SpiTask.hpp"
#include "../../M00_System/WatchDog.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../M50_DeviceModels/DeviceModel.hpp"
#include "../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Spi/SpiDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.hpp"
#include "../../M80_Services/SpiService/SpiService.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M81_RtosServices/RtosService/IRtosService.hpp"
#include "SpiContext.hpp"
#include <memory>
#include <utility>

namespace M10::Spi
{
    void SpiTaskBuilder::Build(
        M81::RtosService::IRtosService& rtosService,
        SpiContext& context,
        WatchDog& watchDog,
        M80::SpiService::ISpiService& spiService,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
{
        std::unique_ptr<M81::RtosQueue::RtosQueue> rtosInputQueue =
            rtosService.CreateQueue(
                M30::Spi::SpiInputQueue::MESSAGE_QUEUE_LENGTH,
                M30::Spi::SpiInputQueue::MESSAGE_QUEUE_ITEM_SIZE);
        context.SetInputQueue(
            std::make_unique<M30::Spi::SpiInputQueue>(*rtosInputQueue));
        context.SetRtosInputQueue(std::move(rtosInputQueue));

        std::unique_ptr<M81::RtosQueue::RtosQueue> rtosOutputQueue =
            rtosService.CreateQueue(
                M30::Spi::SpiOutputQueue::MESSAGE_QUEUE_LENGTH,
                M30::Spi::SpiOutputQueue::MESSAGE_QUEUE_ITEM_SIZE);
        context.SetOutputQueue(
            std::make_unique<M30::Spi::SpiOutputQueue>(*rtosOutputQueue));
        context.SetRtosOutputQueue(std::move(rtosOutputQueue));

        context.SetSpiDeviceDriver(
            std::make_unique<M60::SpiService::SpiDeviceDriver>(
                DeviceSettings::SPI_PORT, DeviceSettings::SPI_MOSI_PIN,
                DeviceSettings::SPI_MISO_PIN, DeviceSettings::SPI_SCLK_PIN,
                DeviceSettings::SPI_CS_PIN, DeviceSettings::SPI_FREQUENCY,
                spiService, assert));

        context.SetDeviceModel(
            std::make_unique<M50::SpiService::MicroSdCardDeviceModel>(
                assert, log, stringUtilities));

        context.GetMicroSdCardDeviceModel().SetSpiPort(
            DeviceSettings::SPI_PORT);
        context.GetMicroSdCardDeviceModel().SetCsPin(
            DeviceSettings::SPI_CS_PIN);
        context.GetMicroSdCardDeviceModel().SetMosiPin(
            DeviceSettings::SPI_MOSI_PIN);
        context.GetMicroSdCardDeviceModel().SetMisoPin(
            DeviceSettings::SPI_MISO_PIN);
        context.GetMicroSdCardDeviceModel().SetSclkPin(
            DeviceSettings::SPI_SCLK_PIN);
        context.GetMicroSdCardDeviceModel().SetFrequency(
            DeviceSettings::SPI_FREQUENCY);

        context.SetDeviceDriver(
            std::make_unique<M60::SpiService::MicroSdCardDeviceDriver>(
                context.GetDeviceModel(), context.GetMicroSdCardDeviceModel(),
                context.GetSpiDeviceDriver(), assert, stringUtilities));

        context.SetModel(
            std::make_unique<M40::SpiService::MicroSdCardDomainModel>(
                context.GetDeviceModel(), context.GetMicroSdCardDeviceModel(),
                assert, log));

        context.SetInputQueueWriter(
            std::make_unique<M40::SpiService::SpiInputQueueWriter>(
                context.GetInputQueue(), assert, log, stringUtilities));

        context.SetOutputQueueReader(
            std::make_unique<M40::SpiService::SpiOutputQueueReader>(
                context.GetOutputQueue(), context.GetModel(), assert, log,
                stringUtilities));

        context.SetTaskDeviceDriversDelegate(
            std::make_unique<M60::SpiService::SpiTaskDeviceDriversDelegate>(
                context.GetOutputQueueReader(), context.GetInputQueueWriter(),
                assert, log));

        CreateTask(context, watchDog, rtosService, assert, log);
    }

    void SpiTaskBuilder::CreateTask(
        SpiContext& context, WatchDog& watchDog,
        M81::RtosService::IRtosService& rtosService,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    {
        constexpr const char *TASK_NAME = "SPI Task";
        constexpr uint16_t TASK_STACK_SIZE = 8192;
        constexpr uint8_t TASK_PRIORITY = 3;
        constexpr uint8_t TASK_CORE = 1;

        context.SetTask(std::make_unique<SpiTask>(
            context.GetOutputQueueReader(),
            context.GetTaskDeviceDriversDelegate(), watchDog, assert, log));

        std::unique_ptr<M81::RtosTask::IRtosTask> rtosTask =
            rtosService.CreateTask(
                SpiTask::TaskEntry, TASK_NAME, TASK_STACK_SIZE, TASK_PRIORITY,
                TASK_CORE, &(context.GetTask()));

        context.GetTask().SetRtosTask(std::move(rtosTask));
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            {
                "SPIO",
                static_cast<uint16_t>(
                    M30::Spi::SpiOutputQueue::MESSAGE_QUEUE_LENGTH)
            }
        };
        watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::SpiTask,
            TASK_PRIORITY, TASK_CORE, TASK_STACK_SIZE, queues);
    }
} // namespace M10::Spi

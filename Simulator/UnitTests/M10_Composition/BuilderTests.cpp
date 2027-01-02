// @file BuilderTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/WindowsBuilder.hpp"
#include "../../../main/M80_Services/GpioService/HostGpioService.hpp"
#include "../../../main/M80_Services/I2cService/HostI2cService.hpp"
#include "../../../main/M80_Services/NvsService/HostNvsService.hpp"
#include "../../../main/M80_Services/PwmService/HostPwmService.hpp"
#include "../../../main/M80_Services/RandomService/HostRandomService.hpp"
#include "../../../main/M80_Services/RmtService/HostRmtService.hpp"
#include "../../../main/M80_Services/SpiService/HostSpiService.hpp"
#include "../../../main/M80_Services/UartService/HostUartService.hpp"
#include "../../../main/M81_RtosServices/RtosService/HostRtosService.hpp"
#include "../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../../main/M00_System/WatchDog.hpp"
#include <map>
#include <string>
#include <vector>

namespace M10::CompositionTests
{
    TEST(WindowsBuilderTest, BuildPopulatesUtilitiesAndServices)
    {
        M10::WindowsBuilder builder;

        builder.Build();

        M10::Context& context = builder.GetContext();
        EXPECT_EQ(&context, &builder.GetContext());

        auto& utilities = context.GetUtilities();
        EXPECT_NE(&utilities.GetAlgorithm(), nullptr);
        EXPECT_NE(&utilities.GetAssert(), nullptr);
        EXPECT_NE(&utilities.GetContainerUtilities(), nullptr);
        EXPECT_NE(&utilities.GetLog(), nullptr);
        EXPECT_NE(&utilities.GetMathUtilities(), nullptr);
        EXPECT_NE(&utilities.GetStringUtilities(), nullptr);
        EXPECT_NE(&utilities.GetTimeUtilities(), nullptr);

        auto& services = context.GetServices();
        EXPECT_NE(
            dynamic_cast<M81::RtosService::HostRtosService*>(
                &services.GetRtos()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::GpioService::HostGpioService*>(
                &services.GetGpio()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::I2cService::HostI2cService*>(
                &services.GetI2c()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::SpiService::HostSpiService*>(
                &services.GetSpi()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::RmtService::HostRmtService*>(
                &services.GetRmt()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::RandomService::HostRandomService*>(
                &services.GetRandom()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::UartService::HostUartService*>(
                &services.GetUart()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::NvsService::HostNvsService*>(
                &services.GetNvs()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::PwmService::HostPwmService*>(
                &services.GetPwm()),
            nullptr);
    }

    TEST(WindowsBuilderTest, BuildRegistersBootInfoForEachTaskAndSendsAll)
    {
        M10::WindowsBuilder builder;

        builder.Build();

        M10::Context& context = builder.GetContext();
        auto& rtosQueue =
            context.GetDiagnosticsContext().GetQueue().GetRtosQueue();
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;
        Message message{};
        int buildInfoCount = 0;
        while (rtosQueue.Receive(&message, 0))
        {
            if (message.type == Message::EType::Info)
            {
                ++buildInfoCount;
            }
        }
        EXPECT_EQ(buildInfoCount, 0);

        context.GetDiagnosticsContext().GetWatchDog().SendRegisteredTaskInfo();

        std::map<int, std::map<std::string, std::vector<std::string>>> facts;
        int infoCount = 0;
        while (rtosQueue.Receive(&message, 0))
        {
            if (message.type != Message::EType::Info)
            {
                continue;
            }
            ++infoCount;
            facts[static_cast<int>(message.info.header.taskId)][
                message.info.key.data()].push_back(message.info.value.data());
        }

        auto expectTask = [&facts](
            M30::Types::ETaskId taskId,
            const std::string& stackTotal,
            const std::vector<std::string>& queues,
            const std::string& priority = "3")
        {
            const auto& task = facts[static_cast<int>(taskId)];
            ASSERT_EQ(task.at("priority"), std::vector<std::string>{ priority });
            ASSERT_EQ(task.at("core"), std::vector<std::string>{ "1" });
            ASSERT_EQ(task.at("stackTotal"),
                std::vector<std::string>{ stackTotal });
            ASSERT_EQ(task.at("queue"), queues);
        };

        expectTask(
            M30::Types::ETaskId::ApplicationsTask, "16384",
            { "I2CI,25", "SPII,4" });
        expectTask(
            M30::Types::ETaskId::DiagnosticsTask, "8192", { "DIAG,64" },
            "4");
        expectTask(
            M30::Types::ETaskId::I2cTask, "8192", { "I2CO,100" });
        expectTask(
            M30::Types::ETaskId::LedStripsTask, "8192", { "LED,1000" });
        expectTask(
            M30::Types::ETaskId::PassiveBuzzerTask, "8192", { "BUZ,10" });
        expectTask(
            M30::Types::ETaskId::SevenSegmentsDisplaysTask, "8192",
            { "SEG,100" });
        expectTask(
            M30::Types::ETaskId::SpiTask, "8192", { "SPIO,4" });
        EXPECT_EQ(infoCount, 29);
        EXPECT_EQ(facts.size(), 7u);
        EXPECT_EQ(
            context.GetDiagnosticsContext().GetQueue().GetDroppedMessageCount(),
            0u);
    }

    TEST(WindowsBuilderTest, BuildPopulatesSubContexts)
    {
        M10::WindowsBuilder builder;

        builder.Build();

        M10::Context& context = builder.GetContext();

        auto& diagnostics = context.GetDiagnosticsContext();
        EXPECT_NE(&diagnostics.GetTask(), nullptr);
        EXPECT_NE(&diagnostics.GetQueue(), nullptr);
        EXPECT_NE(&diagnostics.GetQueueReader(), nullptr);
        EXPECT_NE(&diagnostics.GetQueueWriter(), nullptr);
        EXPECT_NE(&diagnostics.GetDiagnosticsManager(), nullptr);
        EXPECT_NE(&diagnostics.GetWatchDog(), nullptr);

        auto& i2c = context.GetI2cContext();
        EXPECT_NE(&i2c.GetTask(), nullptr);
        EXPECT_NE(&i2c.GetInputQueue(), nullptr);
        EXPECT_NE(&i2c.GetOutputQueue(), nullptr);
        EXPECT_NE(&i2c.GetInputQueueWriter(), nullptr);
        EXPECT_NE(&i2c.GetOutputQueueReader(), nullptr);
        EXPECT_NE(&i2c.GetDateTimeDomainModel(), nullptr);
        EXPECT_NE(&i2c.GetIoPinsDomainModel(), nullptr);
        EXPECT_NE(&i2c.GetLcd2004DomainModel(), nullptr);
        EXPECT_NE(&i2c.GetDs3231DeviceModel(), nullptr);
        EXPECT_NE(&i2c.GetLcd2004DeviceModel(), nullptr);
        EXPECT_NE(&i2c.GetMcp23017DeviceModel(), nullptr);
        EXPECT_NE(&i2c.GetI2cDeviceDriver(), nullptr);
        EXPECT_NE(&i2c.GetDs3231DeviceDriver(), nullptr);
        EXPECT_NE(&i2c.GetLcd2004DeviceDriver(), nullptr);
        EXPECT_NE(&i2c.GetMcp23017DeviceDriver(), nullptr);
        EXPECT_NE(&i2c.GetTaskDeviceDriversDelegate(), nullptr);

        auto& ledStrips = context.GetLedStripsContext();
        EXPECT_NE(&ledStrips.GetTask(), nullptr);
        EXPECT_NE(&ledStrips.GetQueue(), nullptr);
        EXPECT_NE(&ledStrips.GetQueueReader(), nullptr);
        EXPECT_NE(&ledStrips.GetModel(), nullptr);
        EXPECT_NE(&ledStrips.GetTaskDeviceDriversDelegate(), nullptr);

        auto& passiveBuzzer = context.GetPassiveBuzzerContext();
        EXPECT_NE(&passiveBuzzer.GetTask(), nullptr);
        EXPECT_NE(&passiveBuzzer.GetQueue(), nullptr);
        EXPECT_NE(&passiveBuzzer.GetQueueReader(), nullptr);
        EXPECT_NE(&passiveBuzzer.GetModel(), nullptr);
        EXPECT_NE(&passiveBuzzer.GetDeviceModel(), nullptr);
        EXPECT_NE(&passiveBuzzer.GetDeviceDriver(), nullptr);
        EXPECT_NE(&passiveBuzzer.GetTaskDeviceDriversDelegate(), nullptr);

        auto& sevenSegments = context.GetSevenSegmentsDisplaysContext();
        EXPECT_NE(&sevenSegments.GetTask(), nullptr);
        EXPECT_NE(&sevenSegments.GetQueue(), nullptr);
        EXPECT_NE(&sevenSegments.GetQueueReader(), nullptr);
        EXPECT_NE(&sevenSegments.GetTaskDeviceDriversDelegate(), nullptr);

        auto& spi = context.GetSpiContext();
        EXPECT_NE(&spi.GetTask(), nullptr);
        EXPECT_NE(&spi.GetInputQueue(), nullptr);
        EXPECT_NE(&spi.GetOutputQueue(), nullptr);
        EXPECT_NE(&spi.GetInputQueueWriter(), nullptr);
        EXPECT_NE(&spi.GetOutputQueueReader(), nullptr);
        EXPECT_NE(&spi.GetModel(), nullptr);
        EXPECT_NE(&spi.GetDeviceModel(), nullptr);
        EXPECT_NE(&spi.GetSpiDeviceDriver(), nullptr);
        EXPECT_NE(&spi.GetDeviceDriver(), nullptr);
        EXPECT_NE(&spi.GetTaskDeviceDriversDelegate(), nullptr);

        auto& applications = context.GetApplicationsContext();
        EXPECT_NE(&applications.GetTask(), nullptr);
        EXPECT_NE(&applications.GetI2cOutputQueueWriter(), nullptr);
        EXPECT_NE(&applications.GetLedStripsQueueWriter(), nullptr);
        EXPECT_NE(&applications.GetSevenSegmentsDisplaysQueueWriter(), nullptr);
        EXPECT_NE(&applications.GetSend(), nullptr);
        EXPECT_NE(&applications.GetApplicationsManager(), nullptr);
        EXPECT_NE(&applications.GetNvsSettings(), nullptr);
        EXPECT_NE(&applications.GetStates(), nullptr);
        EXPECT_NE(&applications.GetStatesRenderer(), nullptr);
        EXPECT_NE(&applications.GetRenderer(), nullptr);
        EXPECT_NE(&applications.GetMenuApplication(), nullptr);
    }
}

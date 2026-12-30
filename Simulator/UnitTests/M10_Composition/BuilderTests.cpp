// @file BuilderTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/WindowsBuilder.hpp"
#include "../../../main/M80_Services/GpioService/WindowsGpioService.hpp"
#include "../../../main/M80_Services/I2cService/WindowsI2cService.hpp"
#include "../../../main/M80_Services/NvsService/WindowsNvsService.hpp"
#include "../../../main/M80_Services/PwmService/WindowsPwmService.hpp"
#include "../../../main/M80_Services/RandomService/WindowsRandomService.hpp"
#include "../../../main/M80_Services/RmtService/WindowsRmtService.hpp"
#include "../../../main/M80_Services/SpiService/WindowsSpiService.hpp"
#include "../../../main/M80_Services/UartService/WindowsUartService.hpp"
#include "../../../main/M81_RtosServices/RtosService/WindowsRtosService.hpp"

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
            dynamic_cast<M81::RtosService::WindowsRtosService*>(
                &services.GetRtos()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::GpioService::WindowsGpioService*>(
                &services.GetGpio()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::I2cService::WindowsI2cService*>(
                &services.GetI2c()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::SpiService::WindowsSpiService*>(
                &services.GetSpi()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::RmtService::WindowsRmtService*>(
                &services.GetRmt()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::RandomService::WindowsRandomService*>(
                &services.GetRandom()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::UartService::WindowsUartService*>(
                &services.GetUart()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::NvsService::WindowsNvsService*>(
                &services.GetNvs()),
            nullptr);
        EXPECT_NE(
            dynamic_cast<M80::PwmService::WindowsPwmService*>(
                &services.GetPwm()),
            nullptr);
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

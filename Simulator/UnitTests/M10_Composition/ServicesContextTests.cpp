// @file ServicesContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/ServicesContext.hpp"
#include "../../../main/M80_Services/GpioService/WindowsGpioService.hpp"
#include "../../../main/M80_Services/I2cService/WindowsI2cService.hpp"
#include "../../../main/M80_Services/NvsService/WindowsNvsService.hpp"
#include "../../../main/M80_Services/PwmService/WindowsPwmService.hpp"
#include "../../../main/M80_Services/RandomService/WindowsRandomService.hpp"
#include "../../../main/M80_Services/RmtService/WindowsRmtService.hpp"
#include "../../../main/M80_Services/SpiService/WindowsSpiService.hpp"
#include "../../../main/M80_Services/UartService/WindowsUartService.hpp"
#include "../../../main/M81_RtosServices/RtosService/WindowsRtosService.hpp"
#include "../M90_Utilities/TestDoubles.hpp"
#include <memory>
#include <set>
#include <utility>

namespace M10::CompositionTests
{
    TEST(ServicesContextTest, SettersStoreWindowsServices)
    {
        M90::UnitTests::TestAssert assertion;
        M10::ServicesContext context;

        auto rtos =
            std::make_unique<M81::RtosService::WindowsRtosService>(assertion);
        auto gpio =
            std::make_unique<M80::GpioService::WindowsGpioService>(assertion);
        auto i2c =
            std::make_unique<M80::I2cService::WindowsI2cService>(assertion);
        auto spi =
            std::make_unique<M80::SpiService::WindowsSpiService>(assertion);
        auto rmt =
            std::make_unique<M80::RmtService::WindowsRmtService>(assertion);
        auto random =
            std::make_unique<M80::RandomService::WindowsRandomService>(
                assertion);
        auto uart =
            std::make_unique<M80::UartService::WindowsUartService>(assertion);
        auto nvs =
            std::make_unique<M80::NvsService::WindowsNvsService>(assertion);
        auto pwm =
            std::make_unique<M80::PwmService::WindowsPwmService>(assertion);

        M81::RtosService::IRtosService* rtosPtr = rtos.get();
        M80::GpioService::IGpioService* gpioPtr = gpio.get();
        M80::I2cService::II2cService* i2cPtr = i2c.get();
        M80::SpiService::ISpiService* spiPtr = spi.get();
        M80::RmtService::IRmtService* rmtPtr = rmt.get();
        M80::RandomService::IRandomService* randomPtr = random.get();
        M80::UartService::IUartService* uartPtr = uart.get();
        M80::NvsService::INvsService* nvsPtr = nvs.get();
        M80::PwmService::IPwmService* pwmPtr = pwm.get();

        context.SetRtos(std::move(rtos));
        context.SetGpio(std::move(gpio));
        context.SetI2c(std::move(i2c));
        context.SetSpi(std::move(spi));
        context.SetRmt(std::move(rmt));
        context.SetRandom(std::move(random));
        context.SetUart(std::move(uart));
        context.SetNvs(std::move(nvs));
        context.SetPwm(std::move(pwm));

        EXPECT_EQ(&context.GetRtos(), rtosPtr);
        EXPECT_EQ(&context.GetGpio(), gpioPtr);
        EXPECT_EQ(&context.GetI2c(), i2cPtr);
        EXPECT_EQ(&context.GetSpi(), spiPtr);
        EXPECT_EQ(&context.GetRmt(), rmtPtr);
        EXPECT_EQ(&context.GetRandom(), randomPtr);
        EXPECT_EQ(&context.GetUart(), uartPtr);
        EXPECT_EQ(&context.GetNvs(), nvsPtr);
        EXPECT_EQ(&context.GetPwm(), pwmPtr);

        const std::set<const void*> addresses = {
            rtosPtr, gpioPtr, i2cPtr, spiPtr, rmtPtr,
            randomPtr, uartPtr, nvsPtr, pwmPtr
        };
        EXPECT_EQ(addresses.size(), 9u);
    }

    TEST(ServicesContextTest, SettersReplaceExistingInstances)
    {
        M90::UnitTests::TestAssert assertion;
        M10::ServicesContext context;

        auto first =
            std::make_unique<M80::GpioService::WindowsGpioService>(assertion);
        auto second =
            std::make_unique<M80::GpioService::WindowsGpioService>(assertion);
        M80::GpioService::IGpioService* secondPtr = second.get();

        context.SetGpio(std::move(first));
        context.SetGpio(std::move(second));

        EXPECT_EQ(&context.GetGpio(), secondPtr);
    }
}

// @file PassiveBuzzerContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M10_Composition/PassiveBuzzer/PassiveBuzzerContext.hpp"
#include "../../../../main/M00_System/DeviceSettings.hpp"
#include "../../../../main/M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.hpp"
#include "../../../../main/M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../../../main/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include "../../../../main/M80_Services/PwmService/HostPwmService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include "../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"

#include <memory>
#include <utility>

namespace M10::PassiveBuzzerTests
{
    TEST(PassiveBuzzerContextTest, InitializeInitializesDeviceModel)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        auto deviceModel = std::make_unique<M50::PassiveBuzzer::PassiveBuzzerDeviceModel>(
            assertion, log, strings);
        auto model = std::make_unique<
            M40::PassiveBuzzer::PassiveBuzzerDomainModel>(
            *deviceModel, *deviceModel, assertion, log);
        M80::PwmService::HostPwmService pwm{ assertion };
        auto deviceDriver = std::make_unique<
            M60::PassiveBuzzer::PassiveBuzzerDeviceDriver>(
            M00::DeviceSettings::PIN_PASSIVE_BUZZER, pwm, *deviceModel,
            *deviceModel, assertion, strings);
        auto delegate = std::make_unique<
            M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate>(
            assertion, log, *model, *deviceModel, *deviceDriver);

        M10::PassiveBuzzer::PassiveBuzzerContext context;
        context.SetDeviceModel(std::move(deviceModel));
        context.SetModel(std::move(model));
        context.SetDeviceDriver(std::move(deviceDriver));
        context.SetTaskDeviceDriversDelegate(std::move(delegate));

        EXPECT_FALSE(context.GetDeviceModel().IsInitialized());
        EXPECT_FALSE(context.GetDeviceDriver().IsInitialized());
        context.Initialize();
        EXPECT_TRUE(context.GetDeviceModel().IsInitialized());
        EXPECT_TRUE(context.GetDeviceDriver().IsInitialized());
    }
}

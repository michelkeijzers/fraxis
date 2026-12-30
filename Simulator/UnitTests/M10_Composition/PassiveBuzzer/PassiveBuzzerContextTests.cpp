// @file PassiveBuzzerContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M10_Composition/PassiveBuzzer/PassiveBuzzerContext.hpp"
#include "../../../../main/M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include "../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"

#include <memory>

namespace M10::PassiveBuzzerTests
{
    TEST(PassiveBuzzerContextTest, InitializeInitializesDeviceModel)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        auto deviceModel = std::make_unique<M50::PassiveBuzzer::PassiveBuzzerDeviceModel>(
            assertion, log, strings);

        M10::PassiveBuzzer::PassiveBuzzerContext context;
        context.SetDeviceModel(std::move(deviceModel));

        EXPECT_FALSE(context.GetDeviceModel().IsInitialized());
        context.Initialize();
        EXPECT_TRUE(context.GetDeviceModel().IsInitialized());
    }
}

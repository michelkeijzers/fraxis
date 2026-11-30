// @file Ws28xxDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/Ws28xx/Ws28xxDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/IDeviceDriver.hpp"
#include "../../../../main/M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M60::Ws28xxTests
{
    class TestRmt : public M60::Ws28xx::IWs2812Rmt
    {
    public:
        void Initialize() override { ++initializeCalls; }
        void Send(const uint8_t* data) override
        {
            ++sendCalls;
            lastData = data;
        }

        int initializeCalls = 0;
        int sendCalls = 0;
        const uint8_t* lastData = nullptr;
    };

    TEST(Ws28xxDeviceDriverTest, InitializesAndSendsThroughDriverInterfaces)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::Ws28xx::Ws28xxDeviceModel model{ assertion, log, stringUtilities };
        model.SetNumberOfLeds(2);
        model.Initialize();
        model.SetFrameReady();
        TestRmt rmt;
        M60::Ws28xx::Ws28xxDeviceDriver implementation{
            2, rmt, assertion, stringUtilities };
        M60::Ws28xx::IWs28xxDeviceDriver& strip = implementation;
        M60::IDeviceDriver& deviceDriver = implementation;

        strip.SetWs28xxDeviceModel(model);
        deviceDriver.SetDeviceModel(model);
        EXPECT_EQ(&strip.GetWs28xxDeviceModel(), &model);
        deviceDriver.Initialize();
        strip.WriteToLedStrip();

        EXPECT_TRUE(deviceDriver.IsInitialized());
        EXPECT_EQ(rmt.initializeCalls, 1);
        EXPECT_EQ(rmt.sendCalls, 1);
        EXPECT_NE(rmt.lastData, nullptr);
    }
}

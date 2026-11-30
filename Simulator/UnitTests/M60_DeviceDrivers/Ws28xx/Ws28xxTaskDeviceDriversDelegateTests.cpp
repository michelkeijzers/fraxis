// @file Ws28xxTaskDeviceDriversDelegateTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/Ws28xx/Ws28xxTaskDeviceDriversDelegate.hpp"
#include "../../../../main/M60_DeviceDrivers/Ws28xx/IWs28xxDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/ITaskDeviceDriversDelegate.hpp"
#include "../../../../main/M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M60::Ws28xxTests
{
    class TestWs28xxDeviceDriver : public M60::Ws28xx::IWs28xxDeviceDriver
    {
    public:
        void SetWs28xxDeviceModel(M50::Ws28xx::IWs28xxDeviceModel& model) override
        {
            deviceModel = &model;
        }

        M50::Ws28xx::IWs28xxDeviceModel& GetWs28xxDeviceModel() override
        {
            return *deviceModel;
        }

        void WriteToLedStrip() override
        {
            ++writeCalls;
        }

        M50::Ws28xx::IWs28xxDeviceModel* deviceModel = nullptr;
        size_t writeCalls = 0;
    };

    TEST(Ws28xxTaskDeviceDriversDelegateTest, WritesFrameThroughInjectedDriver)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::Ws28xx::Ws28xxDeviceModel model{ assertion, log, stringUtilities };
        TestWs28xxDeviceDriver deviceDriver;
        deviceDriver.SetWs28xxDeviceModel(model);
        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate implementation{
            deviceDriver, assertion, log };
        M60::ITaskDeviceDriversDelegate& delegate = implementation;

        EXPECT_EQ(&delegate.GetAssert(), &assertion);
        EXPECT_EQ(&delegate.GetLog(), &log);
        implementation.Initialize();
        implementation.Run();

        EXPECT_EQ(deviceDriver.writeCalls, 1U);
        EXPECT_EQ(&deviceDriver.GetWs28xxDeviceModel(), &model);
    }
}

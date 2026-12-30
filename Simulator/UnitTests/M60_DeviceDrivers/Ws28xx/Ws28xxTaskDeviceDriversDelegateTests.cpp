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
#include <string>
#include <vector>

namespace M60::Ws28xxTests
{
    class TestWs28xxDeviceDriver : public M60::Ws28xx::IWs28xxDeviceDriver
    {
    public:
        bool WriteToLedStrip() override
        {
            ++writeCalls;
            if (events != nullptr && !name.empty())
            {
                events->push_back("start:" + name);
            }
            return frameReady;
        }

        void WaitForLedStrip() override
        {
            ++waitCalls;
            if (events != nullptr && !name.empty())
            {
                events->push_back("wait:" + name);
            }
        }

        M50::Ws28xx::IWs28xxDeviceModel* deviceModel = nullptr;
        size_t writeCalls = 0;
        size_t waitCalls = 0;
        bool frameReady = true;
        std::string name;
        std::vector<std::string>* events = nullptr;
    };

    TEST(Ws28xxTaskDeviceDriversDelegateTest, WritesFrameThroughInjectedDriver)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::Ws28xx::Ws28xxDeviceModel model{ 1, 60, assertion, log, stringUtilities };
        TestWs28xxDeviceDriver deviceDriver;
        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate implementation{
            { &deviceDriver }, assertion, log };
        M60::ITaskDeviceDriversDelegate& delegate = implementation;

        EXPECT_EQ(&delegate.GetAssert(), &assertion);
        EXPECT_EQ(&delegate.GetLog(), &log);
        implementation.Initialize();
        implementation.Run();

        EXPECT_EQ(deviceDriver.writeCalls, 1U);
        EXPECT_EQ(deviceDriver.waitCalls, 1U);
    }

    TEST(Ws28xxTaskDeviceDriversDelegateTest, WritesEachInjectedDriverAndSkipsNull)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        TestWs28xxDeviceDriver firstDriver;
        TestWs28xxDeviceDriver secondDriver;
        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate implementation{
            { &firstDriver, nullptr, &secondDriver }, assertion, log };

        implementation.Initialize();
        implementation.Run();

        EXPECT_EQ(firstDriver.writeCalls, 1U);
        EXPECT_EQ(secondDriver.writeCalls, 1U);
        EXPECT_EQ(firstDriver.waitCalls, 1U);
        EXPECT_EQ(secondDriver.waitCalls, 1U);
    }

    TEST(Ws28xxTaskDeviceDriversDelegateTest,
        StartsAllDriversBeforeWaitingAndSkipsFramesNotReady)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        std::vector<std::string> events;
        TestWs28xxDeviceDriver firstDriver;
        firstDriver.name = "first";
        firstDriver.events = &events;
        TestWs28xxDeviceDriver secondDriver;
        secondDriver.name = "second";
        secondDriver.frameReady = false;
        secondDriver.events = &events;
        TestWs28xxDeviceDriver thirdDriver;
        thirdDriver.name = "third";
        thirdDriver.events = &events;
        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate implementation{
            { &firstDriver, &secondDriver, nullptr, &thirdDriver },
            assertion, log };

        implementation.Initialize();
        implementation.Run();

        EXPECT_EQ(firstDriver.writeCalls, 1U);
        EXPECT_EQ(secondDriver.writeCalls, 1U);
        EXPECT_EQ(thirdDriver.writeCalls, 1U);
        EXPECT_EQ(firstDriver.waitCalls, 1U);
        EXPECT_EQ(secondDriver.waitCalls, 0U);
        EXPECT_EQ(thirdDriver.waitCalls, 1U);
        EXPECT_EQ(events, (std::vector<std::string>{
            "start:first", "start:second", "start:third",
            "wait:first", "wait:third" }));
    }
}

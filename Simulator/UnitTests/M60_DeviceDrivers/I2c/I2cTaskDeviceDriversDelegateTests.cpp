// @file I2cTaskDeviceDriversDelegateTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/TaskDeviceDriversDelegate.hpp"
#include "../../../../main/M60_DeviceDrivers/ITaskDeviceDriversDelegate.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M60::I2cTests
{
    class TestDelegate : public M60::TaskDeviceDriversDelegate
    {
    public:
        TestDelegate(M90::Assert::IAssert& assertion, M90::Log::ILog& log)
            : M60::TaskDeviceDriversDelegate(assertion, log)
        {}

        void Initialize() { ++initializeCalls; }
        void Run() { ++runCalls; }

        int initializeCalls = 0;
        int runCalls = 0;
    };

    TEST(TaskDeviceDriversDelegateTest, ExposesInjectedDependenciesThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        TestDelegate implementation{ assertion, log };
        M60::ITaskDeviceDriversDelegate& delegate = implementation;

        EXPECT_EQ(&delegate.GetAssert(), &assertion);
        EXPECT_EQ(&delegate.GetLog(), &log);
        implementation.Initialize();
        implementation.Run();
        EXPECT_EQ(implementation.initializeCalls, 1);
        EXPECT_EQ(implementation.runCalls, 1);
    }
}

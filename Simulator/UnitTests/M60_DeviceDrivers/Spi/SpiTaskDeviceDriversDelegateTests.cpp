// @file SpiTaskDeviceDriversDelegateTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.hpp"
#include "../../../../main/M60_DeviceDrivers/ITaskDeviceDriversDelegate.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M60::SpiTests
{
    TEST(SpiTaskDeviceDriversDelegateTest, ExposesInjectedDependenciesAndRuns)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M60::Spi::SpiTaskDeviceDriversDelegate implementation{ assertion, log };
        M60::ITaskDeviceDriversDelegate& delegate = implementation;

        EXPECT_EQ(&delegate.GetAssert(), &assertion);
        EXPECT_EQ(&delegate.GetLog(), &log);
        implementation.Initialize();
        implementation.Run();
    }
}

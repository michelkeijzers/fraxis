// @file DeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M60_DeviceDrivers/DeviceDriver.hpp"
#include "M60_DeviceDrivers/TaskDeviceDriversDelegate.hpp"

namespace
{
    class TestDeviceDriver final : public M60::DeviceDriver
    {
    public:
        using M60::DeviceDriver::DeviceDriver;

        void Initialize() override
        {
            ++initializeCalls;
            MarkInitialized();
        }

        M90::Assert::IAssert& ExposeAssert() const
        {
            return GetAssert();
        }

        M90::String::IStringUtilities& ExposeStringUtilities() const
        {
            return GetStringUtilities();
        }

        int initializeCalls = 0;
    };

    class TestDelegate final : public M60::TaskDeviceDriversDelegate
    {
    public:
        using M60::TaskDeviceDriversDelegate::TaskDeviceDriversDelegate;

        M90::Assert::IAssert& ExposeAssert() const
        {
            return GetAssert();
        }

        M90::Log::ILog& ExposeLog() const
        {
            return GetLog();
        }
    };

    TEST(M60DeviceDriver, GetDeviceModelReturnsConstructorArgument)
    {
        ut::MockDeviceModel deviceModel;
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;

        TestDeviceDriver deviceDriver(deviceModel, assertMock, stringUtilities);

        CHECK(&deviceDriver.GetDeviceModel() == &deviceModel);
    }

    TEST(M60DeviceDriver, ProtectedAccessorsReturnConstructorArguments)
    {
        ut::MockDeviceModel deviceModel;
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;

        TestDeviceDriver deviceDriver(deviceModel, assertMock, stringUtilities);

        CHECK(&deviceDriver.ExposeAssert() == &assertMock);
        CHECK(&deviceDriver.ExposeStringUtilities() == &stringUtilities);
    }

    TEST(M60DeviceDriver, InitializeIsImplementedByDerivedClass)
    {
        ut::MockDeviceModel deviceModel;
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;

        TestDeviceDriver deviceDriver(deviceModel, assertMock, stringUtilities);
        CHECK(!deviceDriver.IsInitialized());
        deviceDriver.Initialize();
        CHECK_EQ(deviceDriver.initializeCalls, 1);
        CHECK(deviceDriver.IsInitialized());
    }

    TEST(M60TaskDeviceDriversDelegate, ProtectedAccessorsReturnConstructorArguments)
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;

        TestDelegate delegate(assertMock, logMock);

        CHECK(&delegate.ExposeAssert() == &assertMock);
        CHECK(&delegate.ExposeLog() == &logMock);
    }
}

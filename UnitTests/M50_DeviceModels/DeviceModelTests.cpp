// @file DeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M50_DeviceModels/DeviceModel.hpp"

namespace
{
    class TestDeviceModel final : public M50::DeviceModel
    {
    public:
        using M50::DeviceModel::DeviceModel;

        void Initialize() override
        {
            ++initializeCalls;
            MarkInitialized();
        }

        int initializeCalls = 0;
    };

    TEST(M50DeviceModel, AccessorsReturnConstructorArguments)
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;

        TestDeviceModel deviceModel(assertMock, logMock, stringUtilities);

        CHECK(&deviceModel.GetAssert() == &assertMock);
        CHECK(&deviceModel.GetLog() == &logMock);
        CHECK(&deviceModel.GetStringUtilities() == &stringUtilities);
    }

    TEST(M50DeviceModel, InheritsDirtyState)
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;

        TestDeviceModel deviceModel(assertMock, logMock, stringUtilities);
        CHECK(!deviceModel.IsDirty());
        deviceModel.MarkDirty();
        CHECK(deviceModel.IsDirty());
        deviceModel.ClearDirty();
        CHECK(!deviceModel.IsDirty());
    }

    TEST(M50DeviceModel, InitializeIsCalledOnDerivedImplementation)
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;

        TestDeviceModel deviceModel(assertMock, logMock, stringUtilities);
        CHECK(!deviceModel.IsInitialized());
        deviceModel.Initialize();
        CHECK_EQ(deviceModel.initializeCalls, 1);
        CHECK(deviceModel.IsInitialized());
    }
}

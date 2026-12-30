// @file DeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M50_DeviceModels/DeviceModel.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M90_Utilities/TestDoubles.hpp"

namespace M50::DeviceModelTests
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

    TEST(DeviceModelTest, AccessorsReturnConstructorArguments)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        TestDeviceModel model{ assertion, log, strings };

        EXPECT_EQ(&model.GetAssert(), &assertion);
        EXPECT_EQ(&model.GetLog(), &log);
        EXPECT_EQ(&model.GetStringUtilities(), &strings);
    }

    TEST(DeviceModelTest, TracksDirtyAndInitializedState)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        TestDeviceModel model{ assertion, log, strings };

        EXPECT_FALSE(model.IsDirty());
        model.MarkDirty();
        EXPECT_TRUE(model.IsDirty());
        model.ClearDirty();
        EXPECT_FALSE(model.IsDirty());

        EXPECT_FALSE(model.IsInitialized());
        model.Initialize();
        EXPECT_EQ(model.initializeCalls, 1);
        EXPECT_TRUE(model.IsInitialized());
    }
}

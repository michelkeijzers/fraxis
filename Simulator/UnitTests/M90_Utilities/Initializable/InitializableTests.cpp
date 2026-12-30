// @file InitializableTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M90_Utilities/Initializable/Initializable.hpp"

namespace M90::InitializableTests
{
    class TestInitializable : public M90::Initializable::Initializable
    {
    public:
        void Initialize() override
        {
            ++initializeCalls;
            MarkInitialized();
        }

        int initializeCalls = 0;
    };

    TEST(InitializableTest, InitializeAndStateAreAccessibleThroughInterface)
    {
        TestInitializable implementation;
        M90::Initializable::IInitializable& initializable = implementation;

        EXPECT_FALSE(initializable.IsInitialized());
        initializable.Initialize();
        EXPECT_TRUE(initializable.IsInitialized());
        EXPECT_EQ(implementation.initializeCalls, 1);
        initializable.MarkInitialized();
        EXPECT_TRUE(initializable.IsInitialized());
        EXPECT_EQ(implementation.initializeCalls, 1);
    }

    TEST(InitializableTest, MarkInitializedMarksWithoutCallingInitialize)
    {
        TestInitializable initializable;

        initializable.MarkInitialized();

        EXPECT_TRUE(initializable.IsInitialized());
        EXPECT_EQ(initializable.initializeCalls, 0);
    }
}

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
            MarkInitialized();
        }
    };

    TEST(InitializableTest, InitializeAndStateAreAccessibleThroughInterface)
    {
        TestInitializable implementation;
        M90::Initializable::IInitializable& initializable = implementation;

        EXPECT_FALSE(initializable.IsInitialized());
        initializable.Initialize();
        EXPECT_TRUE(initializable.IsInitialized());
        initializable.MarkInitialized();
        EXPECT_TRUE(initializable.IsInitialized());
    }
}
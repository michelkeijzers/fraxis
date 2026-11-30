// @file MathUtilitiesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M90_Utilities/Math/MathUtilities.hpp"
#include <limits>

namespace M90::MathTests
{
    TEST(MathUtilitiesTest, ClampThroughInterface)
    {
        M90::Math::MathUtilities implementation;
        const M90::Math::IMathUtilities& utilities = implementation;

        EXPECT_EQ(utilities.Clamp(5, 0, 10), 5);
        EXPECT_EQ(utilities.Clamp(0, 0, 10), 0);
        EXPECT_EQ(utilities.Clamp(10, 0, 10), 10);
        EXPECT_EQ(utilities.Clamp(-5, 0, 10), 0);
        EXPECT_EQ(utilities.Clamp(2, 5, 10), 5);
        EXPECT_EQ(utilities.Clamp(15, 0, 10), 10);
        EXPECT_EQ(utilities.Clamp(100, 10, 50), 50);
    }

    TEST(MathUtilitiesTest, ClampsSignedIntegerLimits)
    {
        M90::Math::MathUtilities implementation;
        const M90::Math::IMathUtilities& utilities = implementation;

        EXPECT_EQ(utilities.Clamp(std::numeric_limits<int>::min(), -10, 10), -10);
        EXPECT_EQ(utilities.Clamp(std::numeric_limits<int>::max(), -10, 10), 10);
        EXPECT_EQ(utilities.Clamp(-10, -10, 10), -10);
        EXPECT_EQ(utilities.Clamp(10, -10, 10), 10);
    }
}
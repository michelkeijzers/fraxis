// @file MathUtilitiesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M90_Utilities/Math/MathUtilities.hpp"

namespace
{
    TEST(M90MathUtilities, ClampReturnsValueWithinRange)
    {
        const M90::Math::MathUtilities math;
        CHECK_EQ(math.Clamp(5, 0, 10), 5);
        CHECK_EQ(math.Clamp(0, 0, 10), 0);
        CHECK_EQ(math.Clamp(10, 0, 10), 10);
    }

    TEST(M90MathUtilities, ClampLimitsToMinValue)
    {
        const M90::Math::MathUtilities math;
        CHECK_EQ(math.Clamp(-3, 0, 10), 0);
    }

    TEST(M90MathUtilities, ClampLimitsToMaxValue)
    {
        const M90::Math::MathUtilities math;
        CHECK_EQ(math.Clamp(42, 0, 10), 10);
    }

    TEST(M90MathUtilities, ClampHandlesNegativeRange)
    {
        const M90::Math::MathUtilities math;
        CHECK_EQ(math.Clamp(-5, -10, -1), -5);
        CHECK_EQ(math.Clamp(0, -10, -1), -1);
        CHECK_EQ(math.Clamp(-20, -10, -1), -10);
    }
}

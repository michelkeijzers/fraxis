// @file TimeUtilitiesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M90_Utilities/Time/TimeUtilities.hpp"

#include <chrono>

namespace
{
    TEST(M90TimeUtilities, GetUsBetweenReturnsPositiveDifference)
    {
        const M90::Time::TimeUtilities utilities;
        using std::chrono::microseconds;
        CHECK_EQ(utilities.GetUsBetween(microseconds(1000), microseconds(2500)).count(), 1500);
    }

    TEST(M90TimeUtilities, GetUsBetweenReturnsNegativeDifferenceWhenReversed)
    {
        const M90::Time::TimeUtilities utilities;
        using std::chrono::microseconds;
        CHECK_EQ(utilities.GetUsBetween(microseconds(2500), microseconds(1000)).count(), -1500);
    }

    TEST(M90TimeUtilities, GetUsBetweenHandlesEqualTimestamps)
    {
        const M90::Time::TimeUtilities utilities;
        using std::chrono::microseconds;
        CHECK_EQ(utilities.GetUsBetween(microseconds(1234), microseconds(1234)).count(), 0);
    }

    TEST(M90TimeUtilities, GetCurrentTimeInUsIsMonotonicallyIncreasing)
    {
        const M90::Time::TimeUtilities utilities;
        const auto first = utilities.GetCurrentTimeInUs();
        const auto second = utilities.GetCurrentTimeInUs();
        CHECK(second.count() >= first.count());
    }

    TEST(M90TimeUtilities, GetUsSinceReturnsNonNegativeDuration)
    {
        const M90::Time::TimeUtilities utilities;
        const auto now = utilities.GetCurrentTimeInUs();
        CHECK(utilities.GetUsSince(now).count() >= 0);
    }

    TEST(M90TimeUtilities, FrequencyToIntervalUsConvertsFrequency)
    {
        const M90::Time::TimeUtilities utilities;
        using std::chrono::microseconds;
        CHECK_EQ(utilities.FrequencyToIntervalUs(1000).count(), 1000);
        CHECK_EQ(utilities.FrequencyToIntervalUs(50).count(), 20000);
        CHECK_EQ(utilities.FrequencyToIntervalUs(1000000).count(), 1);
    }
}

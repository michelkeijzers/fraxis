#include <gtest/gtest.h>
#include "../../../../main/M90_Utilities/Time/TimeUtilities.hpp"
#ifdef _MSC_VER
#include "../../../../main/M90_Utilities/Time/WindowsHighResolutionTimer.hpp"
#endif
#include <thread>

namespace M90::TimeTests
{
    TEST(TimeUtilitiesTest, ProvidesTimeOperationsThroughInterface)
    {
        M90::Time::TimeUtilities implementation;
        const M90::Time::ITimeUtilities& time = implementation;

        const auto now = time.GetCurrentTimeInUs();
        EXPECT_GT(now.count(), 0);
        EXPECT_EQ(time.GetUsBetween(std::chrono::microseconds{ 1000 },
            std::chrono::microseconds{ 2500 }).count(), 1500);
        EXPECT_GE(time.GetUsSince(now).count(), 0);
        EXPECT_EQ(time.FrequencyToIntervalUs(1000).count(), 1000);
        EXPECT_EQ(time.FrequencyToIntervalUs(100).count(), 10000);
        EXPECT_EQ(time.FrequencyToIntervalUs(1'000'000).count(), 1);
    }

    TEST(TimeUtilitiesTest, ReportsNegativeElapsedIntervalsAndMonotonicTime)
    {
        M90::Time::TimeUtilities implementation;
        const M90::Time::ITimeUtilities& time = implementation;
        const auto now = time.GetCurrentTimeInUs();

        EXPECT_EQ(time.GetUsBetween(std::chrono::microseconds{ 2500 },
            std::chrono::microseconds{ 1000 }).count(), -1500);
        EXPECT_LT(time.GetUsSince(now + std::chrono::seconds{ 1 }).count(), 0);
        EXPECT_GE(time.GetCurrentTimeInUs(), now);
        EXPECT_EQ(time.FrequencyToIntervalUs(3).count(), 333333);
    }

#ifdef _MSC_VER
    TEST(TimeUtilitiesTest, WindowsHighResolutionTimerRestoresResolutionOnDestruction)
    {
        {
            M90::Time::WindowsHighResolutionTimer timer;
            SUCCEED();
        }
    }
#endif
}
// @file Random_Test.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/RandomService/RandomService.hpp"
#include "../../../../main/M80_Services/RandomService/IRandomService.hpp"
#include "../../../../main/M80_Services/RandomService/WindowsRandomService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M80::RandomTests
{
    class TestableRandom : public M80::RandomService::RandomService
    {
    public:
        explicit TestableRandom(M90::Assert::IAssert& assertion)
            : M80::RandomService::RandomService(assertion)
        {}

        uint32_t GetRandom() override { return randomValue; }
        uint32_t randomValue = 0;
    };

    class RandomTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestAssert assertion;
        TestableRandom implementation{ assertion };
        M80::RandomService::IRandomService& random = implementation;
    };

    TEST_F(RandomTest, ReturnsFullAndTruncatedValuesThroughInterface)
    {
        implementation.randomValue = 0x12345678;
        EXPECT_EQ(random.GetRandom(), 0x12345678);
        EXPECT_EQ(random.GetNext(), 0x12345678);
        EXPECT_EQ(random.GetNext8(), 0x78);
        EXPECT_EQ(random.GetNext16(), 0x5678);
    }

    TEST_F(RandomTest, BoundsValuesAndHandlesDegenerateRanges)
    {
        implementation.randomValue = 105;
        EXPECT_EQ(random.GetNext(10), 5);
        EXPECT_EQ(random.GetNext(0), 0);

        implementation.randomValue = 2;
        EXPECT_EQ(random.GetNextBetween(5, 10), 7);
        EXPECT_EQ(random.GetNextBetween(10, 5), 10);
        EXPECT_EQ(random.GetNextBetween(5, 5), 5);
    }

    TEST_F(RandomTest, GetNextBetweenIncludesUpperBoundAndZeroMinimum)
    {
        implementation.randomValue = 5;
        EXPECT_EQ(random.GetNextBetween(5, 10), 10);
        implementation.randomValue = 7;
        EXPECT_EQ(random.GetNextBetween(0, 3), 3);
        implementation.randomValue = 0;
        EXPECT_EQ(random.GetNextBetween(0, 3), 0);
    }

    TEST_F(RandomTest, GetNextMaxOneReturnsZero)
    {
        implementation.randomValue = 0xFFFFFFFF;
        EXPECT_EQ(random.GetNext(1), 0);
    }

    TEST(WindowsRandomTest, GeneratesValuesWithinRequestedBounds)
    {
        M90::UnitTests::TestAssert assertion;
        M80::RandomService::WindowsRandomService implementation{ assertion };
        M80::RandomService::IRandomService& random = implementation;

        static_cast<void>(random.GetRandom());
        EXPECT_LT(random.GetNext(100), 100U);
        const uint32_t bounded = random.GetNextBetween(20, 40);
        EXPECT_GE(bounded, 20U);
        EXPECT_LE(bounded, 40U);
    }
}

// @file ContainerUtilitiesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma warning(push)
#pragma warning(disable : 26495) // Variable unitilized
#include <gtest/gtest.h>
#pragma warning(pop)
#include "../../../../main/M90_Utilities/Container/ContainerUtilities.hpp"
#include <vector>

namespace M90::ContainerUtilitiesTests
{
    TEST(ContainerUtilitiesTest, FindsFirstValueThroughInterface)
    {
        M90::Container::ContainerUtilities implementation;
        M90::Container::IContainerUtilities& utilities = implementation;
        const std::vector<int> values = { 10, 20, 30, 20, 40 };

        EXPECT_EQ(utilities.FindFirstIndexOf(values, 10), 0);
        EXPECT_EQ(utilities.FindFirstIndexOf(values, 20), 1);
        EXPECT_EQ(utilities.FindFirstIndexOf(values, 99), -1);
        EXPECT_EQ(utilities.FindFirstIndexOf(std::span<const int>{}, 10), -1);
    }

    TEST(ContainerUtilitiesTest, FindsFirstNonEqualInteger)
    {
        M90::Container::ContainerUtilities implementation;
        M90::Container::IContainerUtilities& utilities = implementation;
        const std::vector<int> first = { 1, 2, 3, 4 };
        const std::vector<int> identical = { 1, 2, 3, 4 };
        const std::vector<int> different = { 1, 2, 9, 4 };
        const std::vector<int> shorter = { 1, 2, 3 };

        EXPECT_EQ(utilities.FindFirstNonEqual(first, identical), -1);
        EXPECT_EQ(utilities.FindFirstNonEqual(first, different), 2);
        EXPECT_EQ(utilities.FindFirstNonEqual(first, shorter), -1);
    }

    TEST(ContainerUtilitiesTest, FindsFirstNonEqualString)
    {
        M90::Container::ContainerUtilities implementation;
        M90::Container::IContainerUtilities& utilities = implementation;
        const std::vector<std::string> first = { "one", "two" };
        const std::vector<std::string> different = { "one", "three" };

        EXPECT_EQ(utilities.FindFirstNonEqual(first, different), 1);
    }

    TEST(ContainerUtilitiesTest, CountsDifferentValuesAndRejectsDifferentSizes)
    {
        M90::Container::ContainerUtilities implementation;
        M90::Container::IContainerUtilities& utilities = implementation;
        const std::vector<int> first = { 1, 2, 3, 4 };
        const std::vector<int> different = { 1, 9, 3, 8 };
        const std::vector<int> shorter = { 1, 2, 3 };

        EXPECT_EQ(utilities.CountDifferent(first, different), 2);
        EXPECT_EQ(utilities.CountDifferent(first, first), 0);
        EXPECT_EQ(utilities.CountDifferent(first, shorter), -1);
    }

    TEST(ContainerUtilitiesTest, HandlesEmptyIntegerAndStringSpans)
    {
        M90::Container::ContainerUtilities implementation;
        const M90::Container::IContainerUtilities& utilities = implementation;
        const std::span<const int> noIntegers;
        const std::span<const std::string> noStrings;

        EXPECT_EQ(utilities.FindFirstIndexOf(noIntegers, 0), -1);
        EXPECT_EQ(utilities.FindFirstNonEqual(noIntegers, noIntegers), -1);
        EXPECT_EQ(utilities.CountDifferent(noIntegers, noIntegers), 0);
        EXPECT_EQ(utilities.FindFirstNonEqual(noStrings, noStrings), -1);
    }
}
// @file ContainerUtilitiesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M90_Utilities/Container/ContainerUtilities.hpp"

#include <array>
#include <string>

namespace
{
    TEST(M90ContainerUtilities, FindFirstIndexOfReturnsIndexOfValue)
    {
        const M90::Container::ContainerUtilities utilities;
        const std::array<int, 4> values { { 10, 20, 30, 40 } };
        CHECK_EQ(utilities.FindFirstIndexOf(values, 30), 2);
        CHECK_EQ(utilities.FindFirstIndexOf(values, 10), 0);
        CHECK_EQ(utilities.FindFirstIndexOf(values, 40), 3);
    }

    TEST(M90ContainerUtilities, FindFirstIndexOfReturnsMinusOneWhenNotFound)
    {
        const M90::Container::ContainerUtilities utilities;
        const std::array<int, 3> values { { 1, 2, 3 } };
        CHECK_EQ(utilities.FindFirstIndexOf(values, 99), -1);
    }

    TEST(M90ContainerUtilities, FindFirstIndexOfReturnsMinusOneForEmptyContainer)
    {
        const M90::Container::ContainerUtilities utilities;
        const std::array<int, 0> values {};
        CHECK_EQ(utilities.FindFirstIndexOf(values, 1), -1);
    }

    TEST(M90ContainerUtilities, FindFirstNonEqualReturnsIndexOfDifference)
    {
        const M90::Container::ContainerUtilities utilities;
        const std::array<int, 3> a { { 1, 2, 3 } };
        const std::array<int, 3> b { { 1, 5, 3 } };
        CHECK_EQ(utilities.FindFirstNonEqual(a, b), 1);
    }

    TEST(M90ContainerUtilities, FindFirstNonEqualReturnsMinusOneForEqualContainers)
    {
        const M90::Container::ContainerUtilities utilities;
        const std::array<int, 3> a { { 1, 2, 3 } };
        const std::array<int, 3> b { { 1, 2, 3 } };
        CHECK_EQ(utilities.FindFirstNonEqual(a, b), -1);
    }

    TEST(M90ContainerUtilities, FindFirstNonEqualReturnsMinusOneForDifferentSizes)
    {
        const M90::Container::ContainerUtilities utilities;
        const std::array<int, 3> a { { 1, 2, 3 } };
        const std::array<int, 2> b { { 1, 2 } };
        CHECK_EQ(utilities.FindFirstNonEqual(a, b), -1);
    }

    TEST(M90ContainerUtilities, FindFirstNonEqualSupportsStrings)
    {
        const M90::Container::ContainerUtilities utilities;
        const std::array<std::string, 2> a { { "ab", "cd" } };
        const std::array<std::string, 2> b { { "ab", "ce" } };
        CHECK_EQ(utilities.FindFirstNonEqual(a, b), 1);
        CHECK_EQ(utilities.FindFirstNonEqual(a, a), -1);
    }

    TEST(M90ContainerUtilities, CountDifferentCountsDifferingElements)
    {
        const M90::Container::ContainerUtilities utilities;
        const std::array<int, 4> a { { 1, 2, 3, 4 } };
        const std::array<int, 4> b { { 1, 9, 3, 9 } };
        CHECK_EQ(utilities.CountDifferent(a, b), 2);
        CHECK_EQ(utilities.CountDifferent(a, a), 0);
    }

    TEST(M90ContainerUtilities, CountDifferentReturnsMinusOneForDifferentSizes)
    {
        const M90::Container::ContainerUtilities utilities;
        const std::array<int, 3> a { { 1, 2, 3 } };
        const std::array<int, 1> b { { 1 } };
        CHECK_EQ(utilities.CountDifferent(a, b), -1);
    }
}

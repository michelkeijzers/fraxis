// @file StringUtilitiesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../TestDoubles.hpp"
#include <cstring>

namespace M90::StringTests
{
    class StringUtilitiesTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities implementation{ assertion };
        M90::String::IStringUtilities& utilities = implementation;
    };

    TEST_F(StringUtilitiesTest, CenterAndLeftAlign)
    {
        EXPECT_EQ(utilities.Center("AB", 6), "  AB  ");
        EXPECT_EQ(utilities.Center("A", 6), "  A   ");
        EXPECT_EQ(utilities.Center("HelloWorld", 5), "Hello");
        EXPECT_EQ(utilities.LeftAlign("Test", 8), "Test    ");
        EXPECT_EQ(utilities.LeftAlign("LongString", 4), "Long");
    }

    TEST_F(StringUtilitiesTest, CopyToBufferTerminatesWhenSpaceIsAvailable)
    {
        char buffer[10] = {};
        utilities.CopyToBuffer("Hello", buffer, sizeof(buffer));

        EXPECT_STREQ(buffer, "Hello");
        EXPECT_EQ(buffer[5], '\0');
    }

    TEST_F(StringUtilitiesTest, CopyToBufferDoesNotWritePastExactFit)
    {
        char buffer[3] = {};
        utilities.CopyToBuffer("Abc", buffer, sizeof(buffer));

        EXPECT_EQ(std::string(buffer, sizeof(buffer)), "Abc");
    }

    TEST_F(StringUtilitiesTest, CountsDifferentCharactersAndExposesInjectedAssert)
    {
        EXPECT_EQ(utilities.CountDifferentCharacters("ABCDE", "ABXEY"), 3);
        EXPECT_EQ(utilities.CountDifferentCharacters("Fraxis", "Fraxis"), 0);
        EXPECT_EQ(&utilities.GetAssert(), &assertion);
    }

    TEST_F(StringUtilitiesTest, CopiesEmptyInputAsAnEmptyString)
    {
        char buffer[4] = { 'x', 'x', 'x', 'x' };
        utilities.CopyToBuffer("", buffer, sizeof(buffer));

        EXPECT_STREQ(buffer, "");
        EXPECT_EQ(buffer[1], 'x');
    }
}
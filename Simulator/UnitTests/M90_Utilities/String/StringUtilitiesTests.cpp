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
        EXPECT_EQ(utilities.Center("A", 4), " A  ");
        EXPECT_EQ(utilities.Center("", 4), "    ");
        EXPECT_EQ(utilities.Center("HelloWorld", 5), "Hello");
        EXPECT_EQ(utilities.Center("AB", 0), "");
        EXPECT_EQ(utilities.LeftAlign("Test", 8), "Test    ");
        EXPECT_EQ(utilities.LeftAlign("", 4), "    ");
        EXPECT_EQ(utilities.LeftAlign("LongString", 4), "Long");
        EXPECT_EQ(utilities.LeftAlign("AB", 0), "");
    }

    TEST_F(StringUtilitiesTest, CopyToBufferTerminatesWhenSpaceIsAvailable)
    {
        char buffer[10] = {};
        utilities.CopyToBuffer("Hello", buffer, sizeof(buffer));

        EXPECT_STREQ(buffer, "Hello");
        EXPECT_EQ(buffer[5], '\0');
        EXPECT_EQ(assertion.isTrueCalls, 1);
        EXPECT_TRUE(assertion.lastIsTrueCondition);
    }

    TEST_F(StringUtilitiesTest, CopyToBufferWritesExactFitWithTerminator)
    {
        char buffer[4] = { 'x', 'x', 'x', 'x' };
        utilities.CopyToBuffer("Abc", buffer, sizeof(buffer));

        EXPECT_STREQ(buffer, "Abc");
        EXPECT_EQ(buffer[3], '\0');
        EXPECT_EQ(assertion.isTrueCalls, 1);
        EXPECT_TRUE(assertion.lastIsTrueCondition);
    }

    TEST_F(StringUtilitiesTest, CopyToBufferRejectsBufferWithoutRoomForTerminator)
    {
        char buffer[3] = { 'x', 'x', 'x' };
        utilities.CopyToBuffer("Abc", buffer, sizeof(buffer));

        EXPECT_EQ(std::string(buffer, sizeof(buffer)), "xxx");
        EXPECT_EQ(assertion.isTrueCalls, 1);
        EXPECT_FALSE(assertion.lastIsTrueCondition);
    }

    TEST_F(StringUtilitiesTest, CopyToBufferRejectsTooSmallBufferWithoutWriting)
    {
        char buffer[2] = { 'x', 'y' };
        utilities.CopyToBuffer("Hello", buffer, sizeof(buffer));

        EXPECT_EQ(std::string(buffer, sizeof(buffer)), "xy");
        EXPECT_EQ(assertion.isTrueCalls, 1);
        EXPECT_FALSE(assertion.lastIsTrueCondition);
    }

    TEST_F(StringUtilitiesTest, CountsDifferentCharactersAndExposesInjectedAssert)
    {
        EXPECT_EQ(utilities.CountDifferentCharacters("ABCDE", "ABXEY"), 3);
        EXPECT_EQ(utilities.CountDifferentCharacters("Fraxis", "Fraxis"), 0);
        EXPECT_EQ(assertion.equalsCalls, 2);
        EXPECT_TRUE(assertion.lastEqualsPassed);
        EXPECT_EQ(&utilities.GetAssert(), &assertion);
    }

    TEST_F(StringUtilitiesTest, CountDifferentCharactersAssertsOnSizeMismatch)
    {
        EXPECT_EQ(utilities.CountDifferentCharacters("ab", "abc"), 0);
        EXPECT_EQ(assertion.equalsCalls, 1);
        EXPECT_FALSE(assertion.lastEqualsPassed);
    }

    TEST_F(StringUtilitiesTest, CopiesEmptyInputAsAnEmptyString)
    {
        char buffer[4] = { 'x', 'x', 'x', 'x' };
        utilities.CopyToBuffer("", buffer, sizeof(buffer));

        EXPECT_STREQ(buffer, "");
        EXPECT_EQ(buffer[1], 'x');
        EXPECT_EQ(assertion.isTrueCalls, 1);
        EXPECT_TRUE(assertion.lastIsTrueCondition);
    }
}

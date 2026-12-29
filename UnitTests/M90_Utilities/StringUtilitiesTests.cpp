// @file StringUtilitiesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M90_Utilities/String/StringUtilities.hpp"

#include <string>

namespace
{
    TEST(M90StringUtilities, CenterPadsTextOnBothSides)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        CHECK(utilities.Center("ab", 5) == std::string(" ab  "));
    }

    TEST(M90StringUtilities, CenterKeepsTextOfExactWidth)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        CHECK(utilities.Center("abc", 3) == std::string("abc"));
    }

    TEST(M90StringUtilities, CenterTruncatesLongerText)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        CHECK(utilities.Center("abcdef", 4) == std::string("abcd"));
    }

    TEST(M90StringUtilities, CenterEvenPaddingIsSymmetric)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        CHECK(utilities.Center("ab", 6) == std::string("  ab  "));
    }

    TEST(M90StringUtilities, LeftAlignPadsTextOnTheRight)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        CHECK(utilities.LeftAlign("ab", 5) == std::string("ab   "));
    }

    TEST(M90StringUtilities, LeftAlignKeepsTextOfExactWidth)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        CHECK(utilities.LeftAlign("abc", 3) == std::string("abc"));
    }

    TEST(M90StringUtilities, LeftAlignTruncatesLongerText)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        CHECK(utilities.LeftAlign("abcdef", 2) == std::string("ab"));
    }

    TEST(M90StringUtilities, CopyToBufferCopiesTextAndTerminates)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        char buffer[16] = {};
        utilities.CopyToBuffer("Hello", buffer, sizeof(buffer));
        CHECK(buffer[0] == 'H');
        CHECK(buffer[4] == 'o');
        CHECK(buffer[5] == '\0');
    }

    TEST(M90StringUtilities, CopyToBufferChecksBufferSize)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        char buffer[5] = {};
        utilities.CopyToBuffer("Too long text", buffer, sizeof(buffer));
        CHECK_EQ(assertMock.isTrueCalls, 1);
        CHECK(!assertMock._lastCondition);
    }

    TEST(M90StringUtilities, CountDifferentCharactersCountsDifferences)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        CHECK_EQ(utilities.CountDifferentCharacters("abc", "abd"), 1);
        CHECK_EQ(utilities.CountDifferentCharacters("abc", "abc"), 0);
        CHECK_EQ(utilities.CountDifferentCharacters("abc", "xyz"), 3);
    }

    TEST(M90StringUtilities, CountDifferentCharactersChecksEqualSizes)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        (void)utilities.CountDifferentCharacters("ab", "abc");
        CHECK_EQ(assertMock.equalsCalls, 1);
        CHECK(!assertMock._lastEqualsPassed);
    }

    TEST(M90StringUtilities, GetAssertReturnsConstructorArgument)
    {
        ut::MockAssert assertMock;
        M90::String::StringUtilities utilities(assertMock);
        CHECK(&utilities.GetAssert() == &assertMock);
    }
}

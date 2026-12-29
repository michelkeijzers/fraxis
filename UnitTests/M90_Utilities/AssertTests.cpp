// @file AssertTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M90_Utilities/Assert/Assert.hpp"

#include <source_location>

namespace
{
    // The concrete Assert class does not repeat the default arguments of the
    // IAssert interface, so the source location is passed explicitly.

    TEST(M90Assert, ToStringConvertsValue)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        CHECK(assertHelper.ToString(42) == std::string("42"));
        CHECK(assertHelper.ToString(0) == std::string("0"));
    }

    TEST(M90Assert, EqualsWithEqualValuesDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        assertHelper.Equals(M30::Types::ETaskId::System, 5u, 5u, "value",
            std::source_location::current());
        assertHelper.Equals(M30::Types::ETaskId::System, 5, 5, "value",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }

    TEST(M90Assert, IsTrueWithTrueConditionDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        assertHelper.IsTrue(M30::Types::ETaskId::System, true, "condition",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }

    TEST(M90Assert, IsFalseWithFalseConditionDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        assertHelper.IsFalse(M30::Types::ETaskId::System, false, "condition",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }

    TEST(M90Assert, NotEqualsWithDifferentValuesDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        assertHelper.NotEquals(M30::Types::ETaskId::System, 3u, 4u, "value",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }

    TEST(M90Assert, IsNot0WithNonZeroValueDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        assertHelper.IsNot0(M30::Types::ETaskId::System, 7u, "value",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }

    TEST(M90Assert, IsBetweenWithValueInsideRangeDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        assertHelper.IsBetween(M30::Types::ETaskId::System, 5u, 0u, 10u, "range",
            std::source_location::current());
        assertHelper.IsBetween(M30::Types::ETaskId::System, 0u, 0u, 10u, "range",
            std::source_location::current());
        assertHelper.IsBetween(M30::Types::ETaskId::System, 9u, 0u, 10u, "range",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }

    TEST(M90Assert, AreUniqueWithUniqueValuesDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        uint8_t values[] = { 1, 2, 3, 200 };
        assertHelper.AreUnique(M30::Types::ETaskId::System, values, "unique",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }

    TEST(M90Assert, AreUniqueWithEmptySpanDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        assertHelper.AreUnique(M30::Types::ETaskId::System, std::span<uint8_t>(), "unique",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }

    TEST(M90Assert, IsEsp32PinWithValidPinDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        assertHelper.IsEsp32Pin(M30::Types::ETaskId::System, 41, "pin",
            std::source_location::current());
        assertHelper.IsEsp32Pin(M30::Types::ETaskId::System, 47, "pin",
            std::source_location::current());
        assertHelper.IsEsp32Pin(M30::Types::ETaskId::System, 5, "pin",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }

    TEST(M90Assert, IsNotNullptrWithValidPointerDoesNotLog)
    {
        ut::MockLog logMock;
        M90::Assert::Assert assertHelper(logMock);
        int value = 0;
        assertHelper.IsNotNullptr(M30::Types::ETaskId::System, &value, "pointer",
            std::source_location::current());
        assertHelper.IsNotNullptr(M30::Types::ETaskId::System,
            static_cast<const void*>(&value), "pointer",
            std::source_location::current());
        CHECK_EQ(logMock.textCalls, 0);
    }
}

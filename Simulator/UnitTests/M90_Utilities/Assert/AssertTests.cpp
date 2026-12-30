// @file AssertTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma warning(push)
#pragma warning(disable : 26495) // Variable unitilized
#include <gtest/gtest.h>
#pragma warning(pop)

#include "../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../TestDoubles.hpp"
#include <array>

namespace M90::AssertTests
{
    class AssertTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestLog log;
        M90::Assert::Assert implementation{ log };
        M90::Assert::IAssert& assertion = implementation;
        const M30::Types::ETaskId taskId = M30::Types::ETaskId::System;
    };

    TEST_F(AssertTest, FailAndConditionalAssertions)
    {
        EXPECT_DEATH(assertion.Fail(taskId, "failure"), ".*");
        EXPECT_NO_FATAL_FAILURE(assertion.IsTrue(taskId, true));
        EXPECT_DEATH(assertion.IsTrue(taskId, false), ".*");
        EXPECT_NO_FATAL_FAILURE(assertion.IsFalse(taskId, false));
        EXPECT_DEATH(assertion.IsFalse(taskId, true), ".*");
    }

    TEST_F(AssertTest, PassingConditionalAssertionsDoNotLog)
    {
        assertion.IsTrue(taskId, true);
        assertion.IsFalse(taskId, false);

        EXPECT_EQ(log.textCalls, 0);
    }

    TEST_F(AssertTest, PointerAndPinAssertions)
    {
        int value = 42;
        void* pointer = &value;
        const void* constPointer = &value;

        EXPECT_NO_FATAL_FAILURE(assertion.IsNotNullptr(taskId, pointer));
        EXPECT_NO_FATAL_FAILURE(assertion.IsNotNullptr(taskId, constPointer));
        EXPECT_EQ(log.textCalls, 0);
        EXPECT_DEATH(assertion.IsNotNullptr(taskId, static_cast<void*>(nullptr)), ".*");
        EXPECT_DEATH(assertion.IsNotNullptr(taskId, static_cast<const void*>(nullptr)), ".*");

        for (uint8_t pin : { 0, 1, 4, 8, 10, 11, 15, 20, 21, 26, 42, 46, 47, 48 })
        {
            EXPECT_NO_FATAL_FAILURE(assertion.IsEsp32Pin(taskId, pin));
        }
        for (uint8_t pin : { 22, 23, 24, 25, 49, 255 })
        {
            EXPECT_DEATH(assertion.IsEsp32Pin(taskId, pin), ".*");
        }
    }

    TEST_F(AssertTest, ValueAssertions)
    {
        EXPECT_EQ(assertion.ToString(1234), "1234");
        EXPECT_EQ(assertion.ToString(0), "0");
        EXPECT_NO_FATAL_FAILURE(assertion.Equals(taskId, uint32_t{ 5 }, uint32_t{ 5 }, "value"));
        EXPECT_NO_FATAL_FAILURE(assertion.Equals(taskId, 5, 5, "value"));
        EXPECT_NO_FATAL_FAILURE(assertion.Equals(taskId, -5, -5, "value"));
        EXPECT_NO_FATAL_FAILURE(assertion.NotEquals(taskId, uint32_t{ 5 }, uint32_t{ 6 }, "value"));
        EXPECT_NO_FATAL_FAILURE(assertion.IsNot0(taskId, 1, "value"));
        EXPECT_NO_FATAL_FAILURE(assertion.IsBetween(taskId, 5, 5, 6));
        EXPECT_NO_FATAL_FAILURE(assertion.IsBetween(taskId, 5, 0, 6));
        std::array<uint8_t, 3> uniqueValues = { 1, 2, 3 };
        EXPECT_NO_FATAL_FAILURE(assertion.AreUnique(taskId, uniqueValues));
        EXPECT_NO_FATAL_FAILURE(assertion.AreUnique(taskId, std::span<uint8_t>{}));
        EXPECT_EQ(log.textCalls, 0);

        EXPECT_DEATH(assertion.Equals(taskId, uint32_t{ 5 }, uint32_t{ 6 }, "value"), ".*");
        EXPECT_DEATH(assertion.Equals(taskId, 5, 6, "value"), ".*");
        EXPECT_DEATH(assertion.NotEquals(taskId, uint32_t{ 5 }, uint32_t{ 5 }, "value"), ".*");
        EXPECT_DEATH(assertion.IsNot0(taskId, 0, "value"), ".*");
        EXPECT_DEATH(assertion.IsBetween(taskId, 6, 5, 6), ".*");
        std::array<uint8_t, 3> duplicateValues = { 1, 2, 1 };
        EXPECT_DEATH(assertion.AreUnique(taskId, duplicateValues), ".*");
    }
}

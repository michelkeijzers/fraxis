// @file DiagnosticsManagerTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <chrono>
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "M00TestDoubles.hpp"

namespace M00::DiagnosticsManagerTests
{
    TEST(DiagnosticsManagerTest, OnLogEntryChecksTextAndCopiesIntoBuffer)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        DiagnosticsManager manager(assertion, strings);
        const char* text = "Diagnostics entry";

        manager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 100 },
            M30::Types::ELogLevel::Error,
            text);

        EXPECT_EQ(assertion.failCalls, 0);
        EXPECT_EQ(assertion.isNotNullptrCalls, 1);
        EXPECT_EQ(assertion.lastPointer, static_cast<const void*>(text));
        EXPECT_EQ(assertion.lastVariableName, "text");
        EXPECT_EQ(strings.copyToBufferCalls, 1);
        ASSERT_EQ(strings.copiedTexts.size(), 1U);
        EXPECT_EQ(strings.copiedTexts[0], "Diagnostics entry");
        ASSERT_EQ(strings.copiedBufferSizes.size(), 1U);
        EXPECT_EQ(strings.copiedBufferSizes[0], 255U);
    }

    TEST(DiagnosticsManagerTest, OnTaskDataDoesNotUseAssertOrStringUtilities)
    {
        UnitTests::RecordingAssert assertion;
        UnitTests::RecordingStringUtilities strings{ assertion };
        DiagnosticsManager manager(assertion, strings);

        manager.OnTaskData(
            M30::Types::ETaskId::I2cTask,
            std::chrono::microseconds{ 200 },
            4096);

        EXPECT_EQ(assertion.failCalls, 0);
        EXPECT_EQ(assertion.isNotNullptrCalls, 0);
        EXPECT_EQ(strings.copyToBufferCalls, 0);
    }
}

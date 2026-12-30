// @file DiagnosticsManagerTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M00_System/DiagnosticsManager.hpp"

#include <chrono>

namespace
{
    TEST(M00DiagnosticsManager, OnLogEntryChecksTextAndCopiesIntoBuffer)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        M00::DiagnosticsManager manager(assertMock, stringUtilities);
        const char* text = "Diagnostics entry";

        manager.OnLogEntry(
            M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds{ 100 },
            M30::Types::ELogLevel::Error,
            text);

        CHECK_EQ(assertMock.failCalls, 0);
        CHECK_EQ(assertMock.isNotNullptrCalls, 1);
        CHECK(assertMock.lastPointer == text);
        CHECK(assertMock.lastVariableName == "text");
        CHECK_EQ(stringUtilities.copyToBufferCalls, 1);
        CHECK_EQ(stringUtilities.copiedTexts.size(), 1u);
        CHECK(stringUtilities.copiedTexts[0] == "Diagnostics entry");
        CHECK_EQ(stringUtilities.copiedBufferSizes.size(), 1u);
        CHECK_EQ(stringUtilities.copiedBufferSizes[0], 255u);
    }

    TEST(M00DiagnosticsManager, OnTaskDataDoesNotUseAssertOrStringUtilities)
    {
        ut::MockAssert assertMock;
        ut::MockStringUtilities stringUtilities;
        M00::DiagnosticsManager manager(assertMock, stringUtilities);

        manager.OnTaskData(
            M30::Types::ETaskId::I2cTask,
            std::chrono::microseconds{ 200 },
            4096);

        CHECK_EQ(assertMock.failCalls, 0);
        CHECK_EQ(assertMock.isNotNullptrCalls, 0);
        CHECK_EQ(stringUtilities.copyToBufferCalls, 0);
    }
}

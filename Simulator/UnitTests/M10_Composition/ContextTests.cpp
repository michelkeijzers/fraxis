// @file ContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/Context.hpp"
#include <set>

namespace M10::CompositionTests
{
    TEST(ContextTest, ReturnsDistinctSubContexts)
    {
        M10::Context context;

        const std::set<const void*> addresses = {
            &context.GetUtilities(),
            &context.GetServices(),
            &context.GetApplicationsContext(),
            &context.GetDiagnosticsContext(),
            &context.GetI2cContext(),
            &context.GetLedStripsContext(),
            &context.GetPassiveBuzzerContext(),
            &context.GetSevenSegmentsDisplaysContext(),
            &context.GetSpiContext()
        };

        EXPECT_EQ(addresses.size(), 9u);
    }

    TEST(ContextTest, GettersReturnSameInstanceOnRepeatedCalls)
    {
        M10::Context context;

        EXPECT_EQ(&context.GetUtilities(), &context.GetUtilities());
        EXPECT_EQ(&context.GetServices(), &context.GetServices());
        EXPECT_EQ(
            &context.GetApplicationsContext(),
            &context.GetApplicationsContext());
        EXPECT_EQ(
            &context.GetDiagnosticsContext(),
            &context.GetDiagnosticsContext());
        EXPECT_EQ(&context.GetI2cContext(), &context.GetI2cContext());
        EXPECT_EQ(
            &context.GetLedStripsContext(),
            &context.GetLedStripsContext());
        EXPECT_EQ(
            &context.GetPassiveBuzzerContext(),
            &context.GetPassiveBuzzerContext());
        EXPECT_EQ(
            &context.GetSevenSegmentsDisplaysContext(),
            &context.GetSevenSegmentsDisplaysContext());
        EXPECT_EQ(&context.GetSpiContext(), &context.GetSpiContext());
    }

    TEST(ContextTest, SeparateInstancesHaveDifferentSubContexts)
    {
        M10::Context first;
        M10::Context second;

        EXPECT_NE(&first.GetUtilities(), &second.GetUtilities());
        EXPECT_NE(&first.GetServices(), &second.GetServices());
        EXPECT_NE(&first.GetI2cContext(), &second.GetI2cContext());
        EXPECT_NE(&first.GetSpiContext(), &second.GetSpiContext());
    }
}

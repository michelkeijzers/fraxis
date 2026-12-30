// @file DirtyTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M90_Utilities/Dirty/Dirty.hpp"

namespace M90::DirtyTests
{
    TEST(DirtyTest, StateTransitionsThroughInterface)
    {
        M90::Dirty::Dirty implementation;
        M90::Dirty::IDirty& dirty = implementation;

        EXPECT_FALSE(dirty.IsDirty());
        dirty.MarkDirty();
        EXPECT_TRUE(dirty.IsDirty());
        dirty.ClearDirty();
        EXPECT_FALSE(dirty.IsDirty());
        dirty.MarkDirty();
        EXPECT_TRUE(dirty.IsDirty());
    }

    TEST(DirtyTest, RepeatedMarkAndClearKeepExpectedState)
    {
        M90::Dirty::Dirty dirty;

        dirty.MarkDirty();
        dirty.MarkDirty();
        EXPECT_TRUE(dirty.IsDirty());
        dirty.ClearDirty();
        dirty.ClearDirty();
        EXPECT_FALSE(dirty.IsDirty());
    }
}

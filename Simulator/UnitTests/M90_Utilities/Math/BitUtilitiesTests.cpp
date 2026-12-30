// @file BitUtilitiesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only


#include <gtest/gtest.h>
#include "../../../../main/M90_Utilities/Math/BitUtilities.hpp"

namespace M90::MathTests
{
    TEST(BitUtilitiesTest, SetsAndReadsBits)
    {
        M90::Math::BitUtilities utilities;

        int value = 0;
        value = utilities.SetBit(value, 3, true);
        EXPECT_EQ(value, 0x08);
        EXPECT_TRUE(utilities.IsBitSet(value, 3));
        EXPECT_FALSE(utilities.IsBitSet(value, 2));

        value = utilities.SetBit(value, 3, false);
        EXPECT_EQ(value, 0);
        EXPECT_FALSE(utilities.IsBitSet(value, 3));
    }

    TEST(BitUtilitiesTest, LeavesOtherBitsUntouched)
    {
        M90::Math::BitUtilities utilities;
        const int value = 0xF0;

        EXPECT_EQ(utilities.SetBit(value, 0, true), 0xF1);
        EXPECT_EQ(utilities.SetBit(value, 4, false), 0xE0);
    }

    TEST(BitUtilitiesTest, HandlesHighBitsAndIdempotentUpdates)
    {
        M90::Math::BitUtilities utilities;
        const int highBit = 1 << 30;

        EXPECT_EQ(utilities.SetBit(0, 30, true), highBit);
        EXPECT_TRUE(utilities.IsBitSet(highBit, 30));
        EXPECT_EQ(utilities.SetBit(highBit, 30, true), highBit);
        EXPECT_EQ(utilities.SetBit(highBit, 30, false), 0);
        EXPECT_FALSE(utilities.IsBitSet(0, 30));
    }

    TEST(BitUtilitiesTest, HandlesBitZeroAndNegativeValues)
    {
        M90::Math::BitUtilities utilities;

        EXPECT_EQ(utilities.SetBit(0, 0, true), 1);
        EXPECT_TRUE(utilities.IsBitSet(1, 0));
        EXPECT_FALSE(utilities.IsBitSet(0, 0));
        EXPECT_EQ(utilities.SetBit(1, 0, false), 0);

        EXPECT_TRUE(utilities.IsBitSet(-1, 31));
        EXPECT_EQ(utilities.SetBit(-1, 0, false), -2);
    }
}

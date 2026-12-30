// @file ColorTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M30_Messages/LedStrips/Color.hpp"

namespace M30::ColorTests
{
    TEST(ColorTest, DefaultConstructorIsBlack)
    {
        const M30::LedStrips::Color color;
        EXPECT_EQ(color.GetRed(), 0);
        EXPECT_EQ(color.GetGreen(), 0);
        EXPECT_EQ(color.GetBlue(), 0);
    }

    TEST(ColorTest, ConstructorStoresComponents)
    {
        const M30::LedStrips::Color color(10, 20, 30);
        EXPECT_EQ(color.GetRed(), 10);
        EXPECT_EQ(color.GetGreen(), 20);
        EXPECT_EQ(color.GetBlue(), 30);
    }

    TEST(ColorTest, GetReturnsComponentsViaOutputParameters)
    {
        const M30::LedStrips::Color color(1, 2, 3);
        uint8_t red = 0;
        uint8_t green = 0;
        uint8_t blue = 0;
        color.Get(red, green, blue);
        EXPECT_EQ(red, 1);
        EXPECT_EQ(green, 2);
        EXPECT_EQ(blue, 3);
    }

    TEST(ColorTest, SetOverwritesAllComponents)
    {
        M30::LedStrips::Color color;
        color.Set(100, 150, 200);
        EXPECT_EQ(color.GetRed(), 100);
        EXPECT_EQ(color.GetGreen(), 150);
        EXPECT_EQ(color.GetBlue(), 200);
    }

    TEST(ColorTest, ComponentSettersOverwriteSingleComponent)
    {
        M30::LedStrips::Color color(1, 2, 3);
        color.SetRed(10);
        color.SetGreen(20);
        color.SetBlue(30);
        EXPECT_EQ(color.GetRed(), 10);
        EXPECT_EQ(color.GetGreen(), 20);
        EXPECT_EQ(color.GetBlue(), 30);
    }

    TEST(ColorTest, GetSumReturnsSumOfComponents)
    {
        const M30::LedStrips::Color color(10, 20, 30);
        EXPECT_EQ(color.GetSum(), 60);
    }

    TEST(ColorTest, GetSumSupportsMaximumComponents)
    {
        const M30::LedStrips::Color color(255, 255, 255);
        EXPECT_EQ(color.GetSum(), 765);
    }

    TEST(ColorTest, AddAssignAddsComponentsAndReturnsSelf)
    {
        M30::LedStrips::Color color(10, 20, 30);
        const M30::LedStrips::Color other(1, 2, 3);
        M30::LedStrips::Color& result = (color += other);
        EXPECT_EQ(&result, &color);
        EXPECT_EQ(color.GetRed(), 11);
        EXPECT_EQ(color.GetGreen(), 22);
        EXPECT_EQ(color.GetBlue(), 33);
    }

    TEST(ColorTest, SubtractAssignSubtractsComponentsAndReturnsSelf)
    {
        M30::LedStrips::Color color(30, 20, 10);
        const M30::LedStrips::Color other(5, 5, 5);
        M30::LedStrips::Color& result = (color -= other);
        EXPECT_EQ(&result, &color);
        EXPECT_EQ(color.GetRed(), 25);
        EXPECT_EQ(color.GetGreen(), 15);
        EXPECT_EQ(color.GetBlue(), 5);
    }

    TEST(ColorTest, AdjustBrightnessScalesComponents)
    {
        M30::LedStrips::Color color(255, 255, 255);
        color.AdjustBrightness(128);
        EXPECT_EQ(color.GetRed(), 128);
        EXPECT_EQ(color.GetGreen(), 128);
        EXPECT_EQ(color.GetBlue(), 128);
    }

    TEST(ColorTest, AdjustBrightnessTruncatesScaledComponents)
    {
        M30::LedStrips::Color color(200, 100, 50);
        color.AdjustBrightness(128);
        EXPECT_EQ(color.GetRed(), 100);
        EXPECT_EQ(color.GetGreen(), 50);
        EXPECT_EQ(color.GetBlue(), 25);
    }

    TEST(ColorTest, AdjustBrightnessWithFullBrightnessKeepsColors)
    {
        M30::LedStrips::Color color(200, 100, 50);
        color.AdjustBrightness(255);
        EXPECT_EQ(color.GetRed(), 200);
        EXPECT_EQ(color.GetGreen(), 100);
        EXPECT_EQ(color.GetBlue(), 50);
    }

    TEST(ColorTest, AdjustBrightnessWithZeroMakesColorBlack)
    {
        M30::LedStrips::Color color(200, 100, 50);
        color.AdjustBrightness(0);
        EXPECT_EQ(color.GetRed(), 0);
        EXPECT_EQ(color.GetGreen(), 0);
        EXPECT_EQ(color.GetBlue(), 0);
    }

    TEST(ColorTest, EqualityOperatorComparesComponents)
    {
        const M30::LedStrips::Color a(1, 2, 3);
        const M30::LedStrips::Color b(1, 2, 3);
        const M30::LedStrips::Color c(1, 2, 4);
        EXPECT_TRUE(a == b);
        EXPECT_FALSE(a == c);
        EXPECT_TRUE(a != c);
        EXPECT_FALSE(a != b);
    }
}

// @file ColorTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M30_Messages/LedStrips/Color.hpp"

namespace
{
    TEST(M30Color, DefaultConstructorIsBlack)
    {
        const M30::LedStrips::Color color;
        CHECK_EQ(color.GetRed(), 0);
        CHECK_EQ(color.GetGreen(), 0);
        CHECK_EQ(color.GetBlue(), 0);
    }

    TEST(M30Color, ConstructorStoresComponents)
    {
        const M30::LedStrips::Color color(10, 20, 30);
        CHECK_EQ(color.GetRed(), 10);
        CHECK_EQ(color.GetGreen(), 20);
        CHECK_EQ(color.GetBlue(), 30);
    }

    TEST(M30Color, GetReturnsComponentsViaOutputParameters)
    {
        const M30::LedStrips::Color color(1, 2, 3);
        uint8_t red = 0;
        uint8_t green = 0;
        uint8_t blue = 0;
        color.Get(red, green, blue);
        CHECK_EQ(red, 1);
        CHECK_EQ(green, 2);
        CHECK_EQ(blue, 3);
    }

    TEST(M30Color, SetOverwritesAllComponents)
    {
        M30::LedStrips::Color color;
        color.Set(100, 150, 200);
        CHECK_EQ(color.GetRed(), 100);
        CHECK_EQ(color.GetGreen(), 150);
        CHECK_EQ(color.GetBlue(), 200);
    }

    TEST(M30Color, ComponentSettersOverwriteSingleComponent)
    {
        M30::LedStrips::Color color(1, 2, 3);
        color.SetRed(10);
        color.SetGreen(20);
        color.SetBlue(30);
        CHECK_EQ(color.GetRed(), 10);
        CHECK_EQ(color.GetGreen(), 20);
        CHECK_EQ(color.GetBlue(), 30);
    }

    TEST(M30Color, GetSumReturnsSumOfComponents)
    {
        const M30::LedStrips::Color color(10, 20, 30);
        CHECK_EQ(color.GetSum(), 60);
    }

    TEST(M30Color, AddAssignAddsComponents)
    {
        M30::LedStrips::Color color(10, 20, 30);
        const M30::LedStrips::Color other(1, 2, 3);
        color += other;
        CHECK_EQ(color.GetRed(), 11);
        CHECK_EQ(color.GetGreen(), 22);
        CHECK_EQ(color.GetBlue(), 33);
    }

    TEST(M30Color, SubtractAssignSubtractsComponents)
    {
        M30::LedStrips::Color color(30, 20, 10);
        const M30::LedStrips::Color other(5, 5, 5);
        color -= other;
        CHECK_EQ(color.GetRed(), 25);
        CHECK_EQ(color.GetGreen(), 15);
        CHECK_EQ(color.GetBlue(), 5);
    }

    TEST(M30Color, AdjustBrightnessScalesComponents)
    {
        M30::LedStrips::Color color(255, 255, 255);
        color.AdjustBrightness(128);
        CHECK_EQ(color.GetRed(), 128);
        CHECK_EQ(color.GetGreen(), 128);
        CHECK_EQ(color.GetBlue(), 128);
    }

    TEST(M30Color, AdjustBrightnessWithFullBrightnessKeepsColors)
    {
        M30::LedStrips::Color color(200, 100, 50);
        color.AdjustBrightness(255);
        CHECK_EQ(color.GetRed(), 200);
        CHECK_EQ(color.GetGreen(), 100);
        CHECK_EQ(color.GetBlue(), 50);
    }

    TEST(M30Color, AdjustBrightnessWithZeroMakesColorBlack)
    {
        M30::LedStrips::Color color(200, 100, 50);
        color.AdjustBrightness(0);
        CHECK_EQ(color.GetRed(), 0);
        CHECK_EQ(color.GetGreen(), 0);
        CHECK_EQ(color.GetBlue(), 0);
    }

    TEST(M30Color, EqualityOperatorComparesComponents)
    {
        const M30::LedStrips::Color a(1, 2, 3);
        const M30::LedStrips::Color b(1, 2, 3);
        const M30::LedStrips::Color c(1, 2, 4);
        CHECK(a == b);
        CHECK(a != c);
    }
}

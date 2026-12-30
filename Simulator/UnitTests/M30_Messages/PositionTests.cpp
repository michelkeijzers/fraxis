// @file PositionTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M30_Messages/LedStrips/Position.hpp"

namespace M30::PositionTests
{
    TEST(PositionTest, DefaultConstructorIsOrigin)
    {
        const M30::LedStrips::Position position;
        EXPECT_EQ(position.GetX(), 0);
        EXPECT_EQ(position.GetY(), 0);
    }

    TEST(PositionTest, ConstructorStoresCoordinates)
    {
        const M30::LedStrips::Position position(12, 34);
        EXPECT_EQ(position.GetX(), 12);
        EXPECT_EQ(position.GetY(), 34);
    }

    TEST(PositionTest, GetReturnsCoordinatesViaOutputParameters)
    {
        const M30::LedStrips::Position position(1, 2);
        uint8_t x = 0;
        uint8_t y = 0;
        position.Get(x, y);
        EXPECT_EQ(x, 1);
        EXPECT_EQ(y, 2);
    }

    TEST(PositionTest, SetOverwritesBothCoordinates)
    {
        M30::LedStrips::Position position;
        position.Set(70, 4);
        EXPECT_EQ(position.GetX(), 70);
        EXPECT_EQ(position.GetY(), 4);
    }

    TEST(PositionTest, CoordinateSettersOverwriteSingleCoordinate)
    {
        M30::LedStrips::Position position(1, 2);
        position.SetX(10);
        position.SetY(20);
        EXPECT_EQ(position.GetX(), 10);
        EXPECT_EQ(position.GetY(), 20);
    }

    TEST(PositionTest, ReferenceGettersAllowMutation)
    {
        M30::LedStrips::Position position;
        position.GetX() = 42;
        position.GetY() = 24;
        EXPECT_EQ(position.GetX(), 42);
        EXPECT_EQ(position.GetY(), 24);
    }

    TEST(PositionTest, ConstReferenceGettersReturnStoredCoordinates)
    {
        const M30::LedStrips::Position position(42, 24);
        const uint8_t& x = position.GetX();
        const uint8_t& y = position.GetY();
        EXPECT_EQ(x, 42);
        EXPECT_EQ(y, 24);
    }

    TEST(PositionTest, SupportsMaximumLedStripCoordinates)
    {
        const M30::LedStrips::Position horizontal(71, 4);
        EXPECT_EQ(horizontal.GetX(), 71);
        EXPECT_EQ(horizontal.GetY(), 4);

        const M30::LedStrips::Position vertical(4, 71);
        EXPECT_EQ(vertical.GetX(), 4);
        EXPECT_EQ(vertical.GetY(), 71);
    }
}

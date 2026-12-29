// @file PositionTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M30_Messages/LedStrips/Position.hpp"

namespace
{
    TEST(M30Position, DefaultConstructorIsOrigin)
    {
        const M30::LedStrips::Position position;
        CHECK_EQ(position.GetX(), 0);
        CHECK_EQ(position.GetY(), 0);
    }

    TEST(M30Position, ConstructorStoresCoordinates)
    {
        const M30::LedStrips::Position position(12, 34);
        CHECK_EQ(position.GetX(), 12);
        CHECK_EQ(position.GetY(), 34);
    }

    TEST(M30Position, GetReturnsCoordinatesViaOutputParameters)
    {
        const M30::LedStrips::Position position(1, 2);
        uint8_t x = 0;
        uint8_t y = 0;
        position.Get(x, y);
        CHECK_EQ(x, 1);
        CHECK_EQ(y, 2);
    }

    TEST(M30Position, SetOverwritesBothCoordinates)
    {
        M30::LedStrips::Position position;
        position.Set(70, 4);
        CHECK_EQ(position.GetX(), 70);
        CHECK_EQ(position.GetY(), 4);
    }

    TEST(M30Position, CoordinateSettersOverwriteSingleCoordinate)
    {
        M30::LedStrips::Position position(1, 2);
        position.SetX(10);
        position.SetY(20);
        CHECK_EQ(position.GetX(), 10);
        CHECK_EQ(position.GetY(), 20);
    }

    TEST(M30Position, ReferenceGettersAllowMutation)
    {
        M30::LedStrips::Position position;
        position.GetX() = 42;
        position.GetY() = 24;
        CHECK_EQ(position.GetX(), 42);
        CHECK_EQ(position.GetY(), 24);
    }

    TEST(M30Position, SupportsMaximumLedStripCoordinates)
    {
        const M30::LedStrips::Position position(71, 4);
        CHECK_EQ(position.GetX(), 71);
        CHECK_EQ(position.GetY(), 4);
    }
}

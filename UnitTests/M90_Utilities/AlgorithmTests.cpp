// @file AlgorithmTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M90_Utilities/Algorithm/Algorithm.hpp"

namespace
{
    TEST(M90Algorithm, SwapSwapsUint8Values)
    {
        M90::Algorithm::Algorithm algorithm;
        uint8_t a = 1;
        uint8_t b = 2;
        algorithm.Swap(a, b);
        CHECK_EQ(a, 2);
        CHECK_EQ(b, 1);
    }

    TEST(M90Algorithm, SwapSwapsUint16Values)
    {
        M90::Algorithm::Algorithm algorithm;
        uint16_t a = 300;
        uint16_t b = 400;
        algorithm.Swap(a, b);
        CHECK_EQ(a, 400);
        CHECK_EQ(b, 300);
    }

    TEST(M90Algorithm, SwapSwapsUint32Values)
    {
        M90::Algorithm::Algorithm algorithm;
        uint32_t a = 70000;
        uint32_t b = 80000;
        algorithm.Swap(a, b);
        CHECK_EQ(a, 80000);
        CHECK_EQ(b, 70000);
    }

    TEST(M90Algorithm, SwapWithEqualValuesKeepsValues)
    {
        M90::Algorithm::Algorithm algorithm;
        uint8_t a = 7;
        uint8_t b = 7;
        algorithm.Swap(a, b);
        CHECK_EQ(a, 7);
        CHECK_EQ(b, 7);
    }

    TEST(M90Algorithm, SwapWorksWithMaxValues)
    {
        M90::Algorithm::Algorithm algorithm;
        uint16_t a = 65535;
        uint16_t b = 0;
        algorithm.Swap(a, b);
        CHECK_EQ(a, 0);
        CHECK_EQ(b, 65535);
    }
}

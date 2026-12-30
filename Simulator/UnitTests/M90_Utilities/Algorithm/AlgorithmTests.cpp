// @file AlgorithmTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma warning(push)
#pragma warning(disable : 26495) // Variable unitilized
#include <gtest/gtest.h>
#pragma warning(pop)

#include "../../../../main/M90_Utilities/Algorithm/Algorithm.hpp"
#include <string>

namespace M90::AlgorithmTests
{
    TEST(AlgorithmTest, SwapsSupportedIntegerTypesThroughInterface)
    {
        M90::Algorithm::Algorithm implementation;
        M90::Algorithm::IAlgorithm& algorithm = implementation;

        uint8_t byteA = 5;
        uint8_t byteB = 10;
        algorithm.Swap(byteA, byteB);
        EXPECT_EQ(byteA, 10);
        EXPECT_EQ(byteB, 5);

        uint16_t wordA = 123;
        uint16_t wordB = 456;
        algorithm.Swap(wordA, wordB);
        EXPECT_EQ(wordA, 456);
        EXPECT_EQ(wordB, 123);

        uint32_t dwordA = 123456;
        uint32_t dwordB = 654321;
        algorithm.Swap(dwordA, dwordB);
        EXPECT_EQ(dwordA, 654321);
        EXPECT_EQ(dwordB, 123456);
    }

    TEST(AlgorithmTest, SwapsBoundaryValuesAndEqualValues)
    {
        M90::Algorithm::Algorithm implementation;
        M90::Algorithm::IAlgorithm& algorithm = implementation;

        uint8_t byteMax = 255;
        uint8_t byteZero = 0;
        algorithm.Swap(byteMax, byteZero);
        EXPECT_EQ(byteMax, 0);
        EXPECT_EQ(byteZero, 255);

        uint16_t wordMax = 65535;
        uint16_t wordOne = 1;
        algorithm.Swap(wordMax, wordOne);
        EXPECT_EQ(wordMax, 1);
        EXPECT_EQ(wordOne, 65535);

        uint32_t dwordValue = 7;
        algorithm.Swap(dwordValue, dwordValue);
        EXPECT_EQ(dwordValue, 7);
    }
}

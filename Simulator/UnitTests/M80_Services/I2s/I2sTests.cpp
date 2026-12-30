// @file I2sTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only
#include <gtest/gtest.h>
#include "../../../../main/M80_Services/I2sService/WindowsI2sService.hpp"
#include "../../../../main/M80_Services/I2sService/II2sService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <array>

namespace M80::I2sTests
{
    TEST(I2sServiceTest, ConfiguresAndReadsSamplesThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M80::I2sService::WindowsI2sService implementation{ assertion };
        M80::I2sService::II2sService& i2s = implementation;

        EXPECT_TRUE(i2s.ParamConfig(0, 1, 2, 3, 4, 16'000, 16, 1));
        EXPECT_TRUE(i2s.DriverInstall(0));
        implementation.SetInputData({ 10, -20, 30 });
        EXPECT_TRUE(i2s.Start(0));

        std::array<int16_t, 2> samples = {};
        EXPECT_EQ(i2s.Read(0, samples.data(), sizeof(samples), 10), sizeof(samples));
        EXPECT_EQ(samples[0], 10);
        EXPECT_EQ(samples[1], -20);

        std::array<int16_t, 2> remaining = {};
        EXPECT_EQ(i2s.Read(0, remaining.data(), sizeof(remaining), 10), sizeof(int16_t));
        EXPECT_EQ(remaining[0], 30);
        EXPECT_EQ(i2s.Write(0, samples.data(), sizeof(samples), 10), sizeof(samples));
        EXPECT_TRUE(i2s.SetClock(0, 48'000));
        EXPECT_TRUE(i2s.Stop(0));
        EXPECT_EQ(i2s.Read(0, samples.data(), sizeof(samples), 10), 0U);
    }

    TEST(I2sServiceTest, EmptyInputZeroLengthAndRestartAreHandled)
    {
        M90::UnitTests::TestAssert assertion;
        M80::I2sService::WindowsI2sService implementation{ assertion };
        M80::I2sService::II2sService& i2s = implementation;
        std::array<int16_t, 2> samples{ 7, 9 };

        EXPECT_EQ(i2s.Read(0, samples.data(), sizeof(samples), 0), 0U);
        implementation.SetInputData({});
        EXPECT_TRUE(i2s.Start(0));
        EXPECT_EQ(i2s.Read(0, samples.data(), sizeof(samples), 0), 0U);

        implementation.SetInputData({ 11, 12 });
        EXPECT_EQ(i2s.Read(0, samples.data(), 0, 0), 0U);
        EXPECT_EQ(i2s.Read(0, samples.data(), sizeof(samples), 0), sizeof(samples));
        EXPECT_EQ(samples[0], 11);
        EXPECT_EQ(samples[1], 12);
        EXPECT_TRUE(i2s.Start(0));
        EXPECT_EQ(i2s.Read(0, samples.data(), sizeof(samples), 0), sizeof(samples));
        EXPECT_EQ(samples[0], 11);
        EXPECT_EQ(samples[1], 12);
    }
}

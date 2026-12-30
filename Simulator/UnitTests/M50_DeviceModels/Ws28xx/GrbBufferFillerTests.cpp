// @file GrbBufferFillerTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M50_DeviceModels/Ws28xx/GrbBufferFiller.hpp"
#include "../../../../main/M50_DeviceModels/Ws28xx/IWs28xxDeviceModel.hpp"
#include <vector>

namespace M50::GrbBufferFillerTests
{
    using RgbStruct = M50::Ws28xx::IWs28xxDeviceModel::RgbStruct;

    TEST(GrbBufferFillerTest, BlackPixelsRemainBlack)
    {
        std::vector<RgbStruct> source(4, RgbStruct{ 0, 0, 0 });
        std::vector<RgbStruct> destination(4, RgbStruct{ 0, 0, 0 });

        M50::Ws28xx::GrbBufferFiller filler(
            source.data(), static_cast<uint16_t>(source.size()),
            destination.data(), 60000);
        filler.Run();

        for (const auto& pixel : destination)
        {
            EXPECT_EQ(pixel.green, 0);
            EXPECT_EQ(pixel.red, 0);
            EXPECT_EQ(pixel.blue, 0);
        }
    }

    TEST(GrbBufferFillerTest, WhitePixelIsGammaCorrectedWithoutLimiting)
    {
        std::vector<RgbStruct> source(1, RgbStruct{ 255, 255, 255 });
        std::vector<RgbStruct> destination(1, RgbStruct{ 0, 0, 0 });

        M50::Ws28xx::GrbBufferFiller filler(
            source.data(), static_cast<uint16_t>(source.size()),
            destination.data(), 60000);
        filler.Run();

        // Gamma lookup of 255 is 255; the final scale step is (255 * 255) >> 8 = 254.
        EXPECT_EQ(destination[0].green, 254);
        EXPECT_EQ(destination[0].red, 254);
        EXPECT_EQ(destination[0].blue, 254);
    }

    TEST(GrbBufferFillerTest, ZeroCurrentLimitTurnsAllPixelsOff)
    {
        std::vector<RgbStruct> source(1, RgbStruct{ 255, 255, 255 });
        std::vector<RgbStruct> destination(1, RgbStruct{ 0, 0, 0 });

        M50::Ws28xx::GrbBufferFiller filler(
            source.data(), static_cast<uint16_t>(source.size()),
            destination.data(), 0);
        filler.Run();

        EXPECT_EQ(destination[0].green, 0);
        EXPECT_EQ(destination[0].red, 0);
        EXPECT_EQ(destination[0].blue, 0);
    }

    TEST(GrbBufferFillerTest, CurrentLimitScalesSingleWhitePixelDown)
    {
        // One white pixel after gamma correction uses a total brightness of 765.
        // With a 1 mA budget the allowed brightness is 12, giving a factor of
        // (12 * 255) / 765 = 4. Each channel becomes (255 * 4) >> 8 = 3.
        std::vector<RgbStruct> source(1, RgbStruct{ 255, 255, 255 });
        std::vector<RgbStruct> destination(1, RgbStruct{ 0, 0, 0 });

        M50::Ws28xx::GrbBufferFiller filler(
            source.data(), static_cast<uint16_t>(source.size()),
            destination.data(), 1);
        filler.Run();

        EXPECT_EQ(destination[0].green, 3);
        EXPECT_EQ(destination[0].red, 3);
        EXPECT_EQ(destination[0].blue, 3);
    }

    TEST(GrbBufferFillerTest, CurrentLimitScalesWithNumberOfPixels)
    {
        // Two white pixels use a total brightness of 1530; the factor becomes
        // (12 * 255) / 1530 = 2 and each channel becomes (255 * 2) >> 8 = 1.
        std::vector<RgbStruct> source(2, RgbStruct{ 255, 255, 255 });
        std::vector<RgbStruct> destination(2, RgbStruct{ 0, 0, 0 });

        M50::Ws28xx::GrbBufferFiller filler(
            source.data(), static_cast<uint16_t>(source.size()),
            destination.data(), 1);
        filler.Run();

        EXPECT_EQ(destination[0].green, 1);
        EXPECT_EQ(destination[1].green, 1);
    }

    TEST(GrbBufferFillerTest, DimPixelIsRoundedToZeroByTheBrightnessScaleStep)
    {
        // Gamma lookup of 1 is 1 (the gamma table intends a minimally visible
        // value), but the final scale step (value * 255) >> 8 rounds 1 back to
        // 0. This documents the current behavior: dim pixels of value 1 are
        // invisible even without current limiting.
        std::vector<RgbStruct> source(1, RgbStruct{ 1, 0, 0 });
        std::vector<RgbStruct> destination(1, RgbStruct{ 0, 0, 0 });

        M50::Ws28xx::GrbBufferFiller filler(
            source.data(), static_cast<uint16_t>(source.size()),
            destination.data(), 60000);
        filler.Run();

        EXPECT_EQ(destination[0].green, 0);
    }

    TEST(GrbBufferFillerTest, SmallPixelValueStaysVisible)
    {
        // Gamma lookup of 25 is 3, and (3 * 255) >> 8 = 2, so slightly brighter
        // dim pixels remain visible.
        std::vector<RgbStruct> source(1, RgbStruct{ 25, 0, 0 });
        std::vector<RgbStruct> destination(1, RgbStruct{ 0, 0, 0 });

        M50::Ws28xx::GrbBufferFiller filler(
            source.data(), static_cast<uint16_t>(source.size()),
            destination.data(), 60000);
        filler.Run();

        EXPECT_EQ(destination[0].green, 2);
    }
}

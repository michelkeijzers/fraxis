// @file WavFileTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <array>
#include <cstdio>
#include <fstream>
#include <string>
#include "../../../../main/M40_DomainModels/I2s/WavFile.hpp"

namespace M40::WavFileTests
{
    TEST(WavFileTest, StartsEmpty)
    {
        M40::I2s::WavFile wav;

        EXPECT_EQ(wav.GetDataLength(), 0U);
        EXPECT_EQ(wav.GetSampleRate(), 0U);
        EXPECT_EQ(wav.GetBitsPerSample(), 0);
        EXPECT_EQ(wav.GetChannels(), 0);
    }

    TEST(WavFileTest, SaveAndLoadRoundTrip)
    {
        const std::string filename = "M40_WavFileTests_roundtrip.wav";
        std::remove(filename.c_str());
        const std::array<int16_t, 4> samples{ 100, -200, 3000, -4000 };
        M40::I2s::WavFile saved;

        ASSERT_TRUE(saved.Save(filename, samples.data(), samples.size(),
            16000, 16, 1));

        M40::I2s::WavFile loaded;
        ASSERT_TRUE(loaded.Load(filename));
        EXPECT_EQ(loaded.GetDataLength(), samples.size());
        EXPECT_EQ(loaded.GetSampleRate(), 16000U);
        EXPECT_EQ(loaded.GetBitsPerSample(), 16);
        EXPECT_EQ(loaded.GetChannels(), 1);
        const int16_t* data = loaded.GetData();
        ASSERT_NE(data, nullptr);
        for (size_t index = 0; index < samples.size(); ++index)
        {
            EXPECT_EQ(data[index], samples[index]);
        }
        std::remove(filename.c_str());
    }

    TEST(WavFileTest, LoadReturnsFalseForMissingFile)
    {
        M40::I2s::WavFile wav;

        EXPECT_FALSE(wav.Load("M40_WavFileTests_missing_file.wav"));
    }

    TEST(WavFileTest, LoadReturnsFalseForNonWavFile)
    {
        const std::string filename = "M40_WavFileTests_invalid.wav";
        {
            std::ofstream file(filename, std::ios::binary);
            file << "this is not a wav file with enough header bytes to read";
        }
        M40::I2s::WavFile wav;

        EXPECT_FALSE(wav.Load(filename));
        std::remove(filename.c_str());
    }

    TEST(WavFileTest, SaveReturnsFalseWhenFileCannotBeOpened)
    {
        const std::array<int16_t, 2> samples{ 1, 2 };
        M40::I2s::WavFile wav;

        EXPECT_FALSE(wav.Save("M40_missing_directory/sound.wav",
            samples.data(), samples.size(), 16000, 16, 1));
    }
}

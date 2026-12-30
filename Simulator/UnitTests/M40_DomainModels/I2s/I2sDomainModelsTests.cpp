// @file I2sDomainModelsTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <array>
#include <cstdint>
#include "../../../../main/M40_DomainModels/I2s/I2s.hpp"
#include "../../../../main/M40_DomainModels/I2s/I2sDac/I2sDac.hpp"
#include "../../../../main/M40_DomainModels/I2s/I2sMicrophone/I2sMicrophone.hpp"
#include "../../../../main/M40_DomainModels/I2s/I2sMixer/I2sMixer.hpp"
#include "../../../../main/M40_DomainModels/I2s/SdCardI2s/SdCardI2s.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::I2sDomainModelTests
{
    TEST(I2sTest, ExposesDeviceModelAndConstants)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M40::UnitTests::TestDeviceModel deviceModel{ assertion, log, strings };
        M40::UnitTests::TestI2sDeviceModel i2sDeviceModel;
        M40::I2s::I2s model{ i2sDeviceModel, deviceModel, assertion, log };

        EXPECT_EQ(M40::I2s::I2s::SAMPLE_RATE, 16000U);
        EXPECT_EQ(M40::I2s::I2s::BITS_PER_SAMPLE, 16);
        EXPECT_EQ(M40::I2s::I2s::CHANNELS, 1);
        EXPECT_EQ(M40::I2s::I2s::BUFFER_SIZE, 1024U);
        EXPECT_EQ(&model.GetI2sDeviceModel(), &i2sDeviceModel);
        EXPECT_EQ(&model.GetDeviceModel(), &deviceModel);
        EXPECT_EQ(&model.GetAssert(), &assertion);
        EXPECT_EQ(&model.GetLog(), &log);
    }

    TEST(I2sDacTest, ExposesDeviceModelAndAcceptsSamples)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M40::UnitTests::TestDeviceModel deviceModel{ assertion, log, strings };
        M40::UnitTests::TestMax53987aDeviceModel dacDeviceModel;
        M40::I2s::I2sDac dac{ dacDeviceModel, deviceModel, assertion, log };
        const std::array<int16_t, 2> samples{ 100, -100 };

        EXPECT_EQ(M40::I2s::I2sDac::SAMPLE_RATE, 16000U);
        EXPECT_EQ(M40::I2s::I2sDac::BITS_PER_SAMPLE, 16);
        EXPECT_EQ(M40::I2s::I2sDac::CHANNELS, 1);
        EXPECT_EQ(M40::I2s::I2sDac::BUFFER_SIZE, 1024U);
        EXPECT_EQ(&dac.GetMax53987aDeviceModel(), &dacDeviceModel);
        dac.WriteSamples(samples.data(), samples.size());
        EXPECT_EQ(&dac.GetDeviceModel(), &deviceModel);
    }

    TEST(I2sMicrophoneTest, TracksRecordingStateAndExposesDeviceModel)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M40::UnitTests::TestDeviceModel deviceModel{ assertion, log, strings };
        M40::UnitTests::TestInmp1441DeviceModel microphoneDeviceModel;
        M40::I2s::I2sMicrophone microphone{
            microphoneDeviceModel, deviceModel, assertion, log };
        std::array<int16_t, 2> samples{};

        EXPECT_EQ(M40::I2s::I2sMicrophone::SAMPLE_RATE, 16000U);
        EXPECT_EQ(M40::I2s::I2sMicrophone::BITS_PER_SAMPLE, 16);
        EXPECT_EQ(M40::I2s::I2sMicrophone::CHANNELS, 1);
        EXPECT_EQ(M40::I2s::I2sMicrophone::BUFFER_SIZE, 1024U);
        EXPECT_FALSE(microphone.IsRecording());

        microphone.StartRecording();
        EXPECT_TRUE(microphone.IsRecording());
        microphone.ReadSamples(samples.data(), samples.size());
        microphone.StopRecording();
        EXPECT_FALSE(microphone.IsRecording());
        EXPECT_EQ(&microphone.GetInmp1441DeviceModel(),
            &microphoneDeviceModel);
    }

    TEST(I2sMixerTest, MixesActiveChannelsAndHonorsBounds)
    {
        EXPECT_EQ(M40::I2s::I2sMixer::MAX_SIMULTANEOUS_SOUNDS, 3);
        EXPECT_EQ(M40::I2s::I2sMixer::SAMPLE_RATE, 16000U);
        EXPECT_EQ(M40::I2s::I2sMixer::BUFFER_SIZE, 512);

        M40::I2s::I2sMixer mixer;
        const std::array<int16_t, 3> first{ 100, 200, 300 };
        const std::array<int16_t, 2> second{ 10, 20 };
        const std::array<int16_t, 2> third{ 1, 2 };
        std::array<int16_t, 4> output{};

        mixer.AddSound(first.data(), first.size(), 0);
        mixer.AddSound(second.data(), second.size(), 1);
        mixer.AddSound(third.data(), third.size(), 3);
        mixer.Mix(output.data(), output.size());

        EXPECT_EQ(output[0], 110);
        EXPECT_EQ(output[1], 220);
        EXPECT_EQ(output[2], 300);
        EXPECT_EQ(output[3], 0);

        mixer.Mix(output.data(), output.size());
        for (const int16_t sample : output)
        {
            EXPECT_EQ(sample, 0);
        }

        mixer.AddSound(first.data(), first.size(), 0);
        mixer.AddSound(third.data(), third.size(), 2);
        mixer.RemoveSound(0);
        mixer.Mix(output.data(), output.size());
        EXPECT_EQ(output[0], 1);
        EXPECT_EQ(output[1], 2);
        EXPECT_EQ(output[2], 0);
        EXPECT_EQ(output[3], 0);
    }

    TEST(I2sMixerTest, SkipsNullSoundDataAndInvalidChannel)
    {
        M40::I2s::I2sMixer mixer;
        std::array<int16_t, 2> output{ 7, 7 };

        mixer.AddSound(nullptr, 10, 0);
        mixer.RemoveSound(3);
        mixer.Mix(output.data(), output.size());

        EXPECT_EQ(output[0], 0);
        EXPECT_EQ(output[1], 0);
        mixer.Process();
    }

    TEST(SdCardAudioTest, ReportsBoundsAndPlaceholderResults)
    {
        M40::I2s::SdCardAudio audio;

        EXPECT_EQ(M40::I2s::SdCardAudio::MAX_SAMPLES, 50);
        EXPECT_EQ(M40::I2s::SdCardAudio::MAX_SAMPLE_SIZE, 1024U * 1024U);
        EXPECT_EQ(audio.GetSample(M40::I2s::SdCardAudio::MAX_SAMPLES), nullptr);
        EXPECT_EQ(audio.GetSampleLength(M40::I2s::SdCardAudio::MAX_SAMPLES), 0U);
        EXPECT_EQ(audio.GetSampleLength(0), 0U);
        EXPECT_FALSE(audio.LoadSample(0, "sound.wav"));
        const std::array<int16_t, 2> samples{ 1, 2 };
        EXPECT_FALSE(audio.SaveSample(0, "sound.wav", samples.data(), samples.size()));
        EXPECT_FALSE(audio.PlaySample(0));
        EXPECT_FALSE(audio.StreamMusic("music.wav"));
    }
}

// @file PassiveBuzzerWaveformTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M72_SharedSimulator/Components/PassiveBuzzerWaveform.hpp"
#include <array>

namespace
{
    using M70::Components::PassiveBuzzerWaveform;

    TEST(M70PassiveBuzzerWaveform, OutputsSilenceWhenFrequencyIsZero)
    {
        PassiveBuzzerWaveform waveform;
        std::array<int16_t, 64> samples{};

        waveform.Fill(samples.data(), samples.size());

        for (const int16_t sample : samples)
        {
            CHECK_EQ(sample, 0);
        }
    }

    TEST(M70PassiveBuzzerWaveform, OutputsSquareWaveAtFiftyPercentDutyCycle)
    {
        PassiveBuzzerWaveform waveform;
        // 441 Hz at 44100 Hz gives exactly 100 samples per period.
        waveform.SetFrequency(441);
        waveform.SetDutyCycle(0.5f);
        std::array<int16_t, 100> samples{};

        waveform.Fill(samples.data(), samples.size());

        for (size_t index = 0; index < 50; ++index)
        {
            CHECK_EQ(samples[index], PassiveBuzzerWaveform::AMPLITUDE);
        }
        for (size_t index = 50; index < 100; ++index)
        {
            CHECK_EQ(samples[index], -PassiveBuzzerWaveform::AMPLITUDE);
        }
    }

    TEST(M70PassiveBuzzerWaveform, OutputsPulseWidthMatchingDutyCycle)
    {
        PassiveBuzzerWaveform waveform;
        waveform.SetFrequency(441);
        waveform.SetDutyCycle(0.25f);
        std::array<int16_t, 100> samples{};

        waveform.Fill(samples.data(), samples.size());

        for (size_t index = 0; index < 25; ++index)
        {
            CHECK_EQ(samples[index], PassiveBuzzerWaveform::AMPLITUDE);
        }
        for (size_t index = 25; index < 100; ++index)
        {
            CHECK_EQ(samples[index], -PassiveBuzzerWaveform::AMPLITUDE);
        }
    }

    TEST(M70PassiveBuzzerWaveform, ContinuesPhaseAcrossBufferBoundaries)
    {
        PassiveBuzzerWaveform single;
        single.SetFrequency(441);
        single.SetDutyCycle(0.5f);
        std::array<int16_t, 100> expected{};
        single.Fill(expected.data(), expected.size());

        PassiveBuzzerWaveform split;
        split.SetFrequency(441);
        split.SetDutyCycle(0.5f);
        std::array<int16_t, 100> actual{};
        split.Fill(actual.data(), 30);
        split.Fill(actual.data() + 30, 70);

        for (size_t index = 0; index < actual.size(); ++index)
        {
            CHECK_EQ(actual[index], expected[index]);
        }
    }

    TEST(M70PassiveBuzzerWaveform, ResetRestartsTheWave)
    {
        PassiveBuzzerWaveform waveform;
        waveform.SetFrequency(441);
        waveform.SetDutyCycle(0.5f);
        std::array<int16_t, 30> samples{};

        waveform.Fill(samples.data(), samples.size());
        waveform.Reset();
        waveform.Fill(samples.data(), samples.size());

        CHECK_EQ(samples[0], PassiveBuzzerWaveform::AMPLITUDE);
        CHECK_EQ(samples[29], PassiveBuzzerWaveform::AMPLITUDE);
    }

    TEST(M70PassiveBuzzerWaveform, ZeroDutyCycleIsSilent)
    {
        PassiveBuzzerWaveform waveform;
        waveform.SetFrequency(880);
        waveform.SetDutyCycle(0.0f);
        std::array<int16_t, 64> samples{};
        samples.fill(123);

        waveform.Fill(samples.data(), samples.size());

        for (const int16_t sample : samples)
        {
            CHECK_EQ(sample, 0);
        }
    }

    TEST(M70PassiveBuzzerWaveform, HigherFrequencyGivesShorterPeriod)
    {
        PassiveBuzzerWaveform waveform;
        // 882 Hz at 44100 Hz gives exactly 50 samples per period.
        waveform.SetFrequency(882);
        waveform.SetDutyCycle(0.5f);
        std::array<int16_t, 100> samples{};

        waveform.Fill(samples.data(), samples.size());

        for (size_t index = 0; index < 100; ++index)
        {
            const size_t positionInPeriod = index % 50;
            const int16_t expected = (positionInPeriod < 25)
                ? PassiveBuzzerWaveform::AMPLITUDE
                : -PassiveBuzzerWaveform::AMPLITUDE;
            CHECK_EQ(samples[index], expected);
        }
    }
}

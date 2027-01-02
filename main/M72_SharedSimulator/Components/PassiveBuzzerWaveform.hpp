// @file PassiveBuzzerWaveform.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstddef>
#include <cstdint>

namespace M70::Components
{
    /// @brief Generates a 16-bit mono square wave for the passive buzzer
    /// simulation.
    /// @details The waveform is a pulse wave with a selectable frequency and
    /// duty cycle. It uses a phase accumulator so blocks can be generated
    /// without a gap or phase jump between them.
    class PassiveBuzzerWaveform
    {
    public:
        static constexpr uint32_t SAMPLE_RATE = 44100;
        static constexpr uint16_t BITS_PER_SAMPLE = 16;
        static constexpr uint16_t CHANNELS = 1;
        static constexpr int16_t AMPLITUDE = 12000;

        PassiveBuzzerWaveform();

        void SetFrequency(
            uint32_t frequency);

        void SetDutyCycle(
            float dutyCycle);

        void Reset();

        void Fill(
            int16_t* samples,
            size_t numberOfSamples);

    private:
        double _phase;

        double _phaseIncrement;

        float _dutyCycle;
    };
}

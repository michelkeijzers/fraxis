// @file PassiveBuzzerWaveform.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerWaveform.hpp"
#include <algorithm>

namespace M70::Components
{
    namespace
    {
        constexpr uint32_t MAX_FREQUENCY =
            PassiveBuzzerWaveform::SAMPLE_RATE / 2;
    }

    PassiveBuzzerWaveform::PassiveBuzzerWaveform()
    :
        _phase(0.0),
        _phaseIncrement(0.0),
        _dutyCycle(0.5f)
    {
    }

    void PassiveBuzzerWaveform::SetFrequency(
        uint32_t frequency)
    {
        const uint32_t limitedFrequency = std::min(frequency, MAX_FREQUENCY);
        _phaseIncrement =
            static_cast<double>(limitedFrequency) /
            static_cast<double>(SAMPLE_RATE);
    }

    void PassiveBuzzerWaveform::SetDutyCycle(
        float dutyCycle)
    {
        _dutyCycle = std::clamp(dutyCycle, 0.0f, 1.0f);
    }

    void PassiveBuzzerWaveform::Reset()
    {
        _phase = 0.0;
    }

    void PassiveBuzzerWaveform::Fill(
        int16_t* samples,
        size_t numberOfSamples)
    {
        if (samples == nullptr)
        {
            return;
        }

        if ((_phaseIncrement <= 0.0) ||
            (_dutyCycle <= 0.0f) || (_dutyCycle >= 1.0f))
        {
            for (size_t index = 0; index < numberOfSamples; ++index)
            {
                samples[index] = 0;
            }
            return;
        }

        const double dutyCycle = static_cast<double>(_dutyCycle);
        for (size_t index = 0; index < numberOfSamples; ++index)
        {
            samples[index] = (_phase < dutyCycle) ? AMPLITUDE : -AMPLITUDE;

            _phase += _phaseIncrement;
            if (_phase >= 1.0)
            {
                _phase -= 1.0;
            }
        }
    }
}

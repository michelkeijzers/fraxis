// @file SimPassiveBuzzer.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimPassiveBuzzer.hpp"
#include "../../M80_Services/PwmService/IPwmService.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace M70::Components
{
    namespace
    {
        constexpr int SIZE = 50;
        constexpr int INNER_MARGIN = 3;
        constexpr int PITCH_MARGIN = 8;
        constexpr int LINE_HALF_LENGTH = 8;

        // Pitch is mapped on a logarithmic scale between these frequencies.
        constexpr float MIN_PITCH_FREQUENCY = 100.0f;
        constexpr float MAX_PITCH_FREQUENCY = 4000.0f;

        // Duty cycle / volume visualization.
        constexpr int MIN_LINE_THICKNESS = 1;
        constexpr int MAX_LINE_THICKNESS = 5;
        constexpr int MIN_BRIGHTNESS = 70;
        constexpr int MAX_BRIGHTNESS = 255;
    }

    SimPassiveBuzzer::SimPassiveBuzzer(
        uint16_t x,
        uint16_t y)
    :
        _x(x),
        _y(y),
        _pwmService(nullptr)
    {
    }

    SimPassiveBuzzer::~SimPassiveBuzzer() = default;

    void SimPassiveBuzzer::SetPwmService(
        M80::PwmService::IPwmService& pwmService)
    {
        _pwmService = &pwmService;
    }

    void SimPassiveBuzzer::Update(
        ISimulatorCanvas& canvas)
    {
        if (_pwmService == nullptr)
        {
            return;
        }

        const M80::PwmService::IPwmService& pwm = *_pwmService;
        const bool playing = pwm.GetStarted() && (pwm.GetFrequency() > 0);

        canvas.FillRect(
            _x,
            _y,
            _x + SIZE,
            _y + SIZE,
            MakeColor(80, 80, 80));

        canvas.FillRect(
            _x + INNER_MARGIN,
            _y + INNER_MARGIN,
            _x + SIZE - INNER_MARGIN,
            _y + SIZE - INNER_MARGIN,
            MakeColor(0, 0, 0));

        const float frequency = static_cast<float>(pwm.GetFrequency());
        const float clampedFrequency = std::clamp(
            frequency, MIN_PITCH_FREQUENCY, MAX_PITCH_FREQUENCY);
        const float pitchRatio = std::log(
                clampedFrequency / MIN_PITCH_FREQUENCY) /
            std::log(MAX_PITCH_FREQUENCY / MIN_PITCH_FREQUENCY);

        // A square wave is loudest at 50% duty cycle. The audible AC amplitude
        // goes to zero at 0% and 100%.
        const float dutyCycle = std::clamp(pwm.GetDutyCycle(), 0.0f, 1.0f);
        const float volume = 1.0f - std::fabs((2.0f * dutyCycle) - 1.0f);
        const float shownVolume = playing ? volume : 0.0f;

        const int brightness = MIN_BRIGHTNESS + static_cast<int>(
            shownVolume * static_cast<float>(MAX_BRIGHTNESS - MIN_BRIGHTNESS));
        const int thickness = MIN_LINE_THICKNESS + static_cast<int>(
            shownVolume * static_cast<float>(MAX_LINE_THICKNESS - MIN_LINE_THICKNESS));

        const int innerTop = _y + INNER_MARGIN + PITCH_MARGIN;
        const int innerBottom = _y + SIZE - INNER_MARGIN - PITCH_MARGIN;
        const int lineCenterX = _x + (SIZE / 2);
        const int lineCenterY = innerBottom - static_cast<int>(
            pitchRatio * static_cast<float>(innerBottom - innerTop));

        const auto brightnessValue = static_cast<uint8_t>(brightness);
        canvas.DrawLine(
            lineCenterX,
            lineCenterY - LINE_HALF_LENGTH,
            lineCenterX,
            lineCenterY + LINE_HALF_LENGTH,
            thickness,
            MakeColor(brightnessValue, brightnessValue, 0));

        const unsigned dutyCyclePercent = static_cast<unsigned>(
            std::lround(dutyCycle * 100.0f));
        char text[32]{};
        const int textLength = std::snprintf(
            text, sizeof(text), "%s %u%%",
            playing ? "ON" : "OFF", dutyCyclePercent);
        if (textLength > 0)
        {
            canvas.DrawText(
                static_cast<int>(_x),
                static_cast<int>(_y) + SIZE + 2,
                std::string_view(text, static_cast<size_t>(textLength)),
                ESimulatorFont::Default,
                MakeColor(220, 220, 220));
        }
    }
}

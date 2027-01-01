// @file GdiPassiveBuzzer.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "GdiPassiveBuzzer.hpp"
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

    GdiPassiveBuzzer::GdiPassiveBuzzer(
        uint16_t x,
        uint16_t y)
    :
        _x(x),
        _y(y),
        _pwmService(nullptr)
    {
        _bezelBrush = CreateSolidBrush(RGB(80, 80, 80));
        _backgroundBrush = CreateSolidBrush(RGB(0, 0, 0));
    }

    GdiPassiveBuzzer::~GdiPassiveBuzzer()
    {
        DeleteObject(_bezelBrush);
        DeleteObject(_backgroundBrush);
    }

    void GdiPassiveBuzzer::SetPwmService(
        M80::PwmService::IPwmService& pwmService)
    {
        _pwmService = &pwmService;
    }

    void GdiPassiveBuzzer::Update(
        HDC* hdc)
    {
        if (_pwmService == nullptr)
        {
            return;
        }

        const M80::PwmService::IPwmService& pwm = *_pwmService;
        const bool playing = pwm.GetStarted() && (pwm.GetFrequency() > 0);

        const RECT outerRect{
            _x, _y, _x + SIZE, _y + SIZE };
        FillRect(*hdc, &outerRect, _bezelBrush);

        const RECT innerRect{
            _x + INNER_MARGIN,
            _y + INNER_MARGIN,
            _x + SIZE - INNER_MARGIN,
            _y + SIZE - INNER_MARGIN };
        FillRect(*hdc, &innerRect, _backgroundBrush);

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

        const HPEN pen = CreatePen(
            PS_SOLID, thickness, RGB(brightness, brightness, 0));
        const auto oldPen = static_cast<HPEN>(SelectObject(*hdc, pen));
        MoveToEx(*hdc, lineCenterX, lineCenterY - LINE_HALF_LENGTH, nullptr);
        LineTo(*hdc, lineCenterX, lineCenterY + LINE_HALF_LENGTH);
        SelectObject(*hdc, oldPen);
        DeleteObject(pen);

        const unsigned dutyCyclePercent = static_cast<unsigned>(
            std::lround(dutyCycle * 100.0f));
        char text[32]{};
        const int textLength = std::snprintf(
            text, sizeof(text), "%s %u%%",
            playing ? "ON" : "OFF", dutyCyclePercent);
        SetBkMode(*hdc, TRANSPARENT);
        SetTextColor(*hdc, RGB(220, 220, 220));
        TextOutA(
            *hdc,
            static_cast<int>(_x),
            static_cast<int>(_y) + SIZE + 2,
            text,
            textLength);
    }
}

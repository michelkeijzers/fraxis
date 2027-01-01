// @file GdiPassiveBuzzerAudio.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "PassiveBuzzerWaveform.hpp"
#include <Windows.h>
#include <mmsystem.h>
#include <array>
#include <cstddef>
#include <cstdint>

namespace M80::PwmService
{
    class IPwmService;
}

namespace M70::Components
{
    /// @brief Plays the passive buzzer tone on the normal Windows audio output.
    /// @details Uses waveOut (WinMM) with a continuous square wave. It does not
    /// use the PC buzzer (Beep/MessageBeep). The tone follows the frequency and
    /// duty cycle of the PWM service.
    class GdiPassiveBuzzerAudio
    {
    public:
        GdiPassiveBuzzerAudio();

        ~GdiPassiveBuzzerAudio();

        GdiPassiveBuzzerAudio(
            const GdiPassiveBuzzerAudio&) = delete;

        GdiPassiveBuzzerAudio& operator=(
            const GdiPassiveBuzzerAudio&) = delete;

        GdiPassiveBuzzerAudio(
            GdiPassiveBuzzerAudio&&) = delete;

        GdiPassiveBuzzerAudio& operator=(
            GdiPassiveBuzzerAudio&&) = delete;

        void SetPwmService(
            M80::PwmService::IPwmService& pwmService);

        void Update();

    private:
        static constexpr size_t BUFFER_COUNT = 3;

        static constexpr size_t BUFFER_SAMPLE_COUNT = 1024;

        bool OpenDevice();

        void CloseDevice();

        void Stop();

        void FeedBuffers();

        [[nodiscard]] bool IsBufferFree(
            size_t index) const;

        M80::PwmService::IPwmService* _pwmService;

        PassiveBuzzerWaveform _waveform;

        HWAVEOUT _waveOut;

        std::array<
            std::array<int16_t, BUFFER_SAMPLE_COUNT>,
            BUFFER_COUNT> _buffers;

        std::array<WAVEHDR, BUFFER_COUNT> _headers;

        std::array<bool, BUFFER_COUNT> _queued;

        bool _playing;
    };
}

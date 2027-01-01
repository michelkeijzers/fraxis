// @file SimBuzzerAudio.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../IAudioOutput.hpp"
#include "PassiveBuzzerWaveform.hpp"
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <thread>

namespace M80::PwmService
{
    class IPwmService;
}

namespace M70::Components
{
    /// @brief Plays the passive buzzer tone on a platform audio output.
    /// @details A worker thread generates a continuous square wave. The tone
    /// follows the frequency and duty cycle of the PWM service.
    class SimBuzzerAudio
    {
    public:
        SimBuzzerAudio();

        ~SimBuzzerAudio();

        SimBuzzerAudio(
            const SimBuzzerAudio&) = delete;

        SimBuzzerAudio& operator=(
            const SimBuzzerAudio&) = delete;

        SimBuzzerAudio(
            SimBuzzerAudio&&) = delete;

        SimBuzzerAudio& operator=(
            SimBuzzerAudio&&) = delete;

        void SetPwmService(
            M80::PwmService::IPwmService& pwmService);

        void SetAudioOutput(
            IAudioOutput& audioOutput);

        void Update();

    private:
        static constexpr size_t BUFFER_SAMPLE_COUNT = 1024;

        void Run();

        M80::PwmService::IPwmService* _pwmService;

        IAudioOutput* _audioOutput;

        PassiveBuzzerWaveform _waveform;

        std::mutex _mutex;

        std::condition_variable _condition;

        uint32_t _frequency;

        float _dutyCycle;

        bool _wantsToPlay;

        bool _stopRequested;

        std::thread _thread;
    };
}

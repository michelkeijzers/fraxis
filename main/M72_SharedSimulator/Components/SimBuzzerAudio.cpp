// @file SimBuzzerAudio.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimBuzzerAudio.hpp"
#include "../../M80_Services/PwmService/IPwmService.hpp"
#include <algorithm>
#include <array>
#include <chrono>

namespace M70::Components
{
    SimBuzzerAudio::SimBuzzerAudio()
    :
        _pwmService(nullptr),
        _audioOutput(nullptr),
        _waveform(),
        _mutex(),
        _condition(),
        _frequency(0),
        _dutyCycle(0.5f),
        _wantsToPlay(false),
        _stopRequested(false),
        _thread()
    {
        _thread = std::thread([this]()
        {
            Run();
        });
    }

    SimBuzzerAudio::~SimBuzzerAudio()
    {
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _stopRequested = true;
            _wantsToPlay = false;
        }
        _condition.notify_all();
        if (_thread.joinable())
        {
            _thread.join();
        }
    }

    void SimBuzzerAudio::SetPwmService(
        M80::PwmService::IPwmService& pwmService)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _pwmService = &pwmService;
    }

    void SimBuzzerAudio::SetAudioOutput(
        IAudioOutput& audioOutput)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _audioOutput = &audioOutput;
    }

    void SimBuzzerAudio::Update()
    {
        if ((_pwmService == nullptr) || (_audioOutput == nullptr))
        {
            return;
        }

        const M80::PwmService::IPwmService& pwm = *_pwmService;
        const uint32_t frequency = pwm.GetFrequency();
        const float dutyCycle =
            std::clamp(pwm.GetDutyCycle(), 0.0f, 1.0f);
        const bool wantsToPlay =
            pwm.GetStarted() && (frequency > 0) && (dutyCycle > 0.0f);

        bool notify = false;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _frequency = frequency;
            _dutyCycle = dutyCycle;
            if (wantsToPlay != _wantsToPlay)
            {
                _wantsToPlay = wantsToPlay;
                notify = true;
            }
        }
        if (notify)
        {
            _condition.notify_one();
        }
    }

    void SimBuzzerAudio::Run()
    {
        std::array<int16_t, BUFFER_SAMPLE_COUNT> buffer{};
        std::unique_lock<std::mutex> lock(_mutex);

        while (true)
        {
            _condition.wait(lock, [this]()
            {
                return _stopRequested || _wantsToPlay;
            });
            if (_stopRequested)
            {
                return;
            }

            uint32_t frequency = _frequency;
            float dutyCycle = _dutyCycle;
            lock.unlock();

            const bool started =
                (_audioOutput != nullptr) &&
                _audioOutput->Start(
                    PassiveBuzzerWaveform::SAMPLE_RATE,
                    PassiveBuzzerWaveform::CHANNELS,
                    PassiveBuzzerWaveform::BITS_PER_SAMPLE);

            bool keepPlaying = started;
            if (started)
            {
                _waveform.Reset();
            }

            while (keepPlaying)
            {
                _waveform.SetFrequency(frequency);
                _waveform.SetDutyCycle(dutyCycle);
                _waveform.Fill(buffer.data(), buffer.size());
                if (!_audioOutput->Write(buffer.data(), buffer.size()))
                {
                    keepPlaying = false;
                    break;
                }

                lock.lock();
                keepPlaying = !_stopRequested && _wantsToPlay;
                frequency = _frequency;
                dutyCycle = _dutyCycle;
                lock.unlock();
            }

            if (started)
            {
                _audioOutput->Stop();
            }

            lock.lock();
            if (_stopRequested)
            {
                return;
            }
            // Update() sets the flag again when the tone must continue. This
            // also prevents a busy loop when the audio device fails to start.
            _wantsToPlay = false;
            if (!started)
            {
                _condition.wait_for(
                    lock,
                    std::chrono::milliseconds(100),
                    [this]()
                    {
                        return _stopRequested;
                    });
            }
        }
    }
}

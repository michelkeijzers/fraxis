// @file GdiPassiveBuzzerAudio.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "GdiPassiveBuzzerAudio.hpp"
#include "../../M80_Services/PwmService/IPwmService.hpp"
#include <algorithm>

#pragma comment(lib, "winmm.lib")

namespace M70::Components
{
    GdiPassiveBuzzerAudio::GdiPassiveBuzzerAudio()
    :
        _pwmService(nullptr),
        _waveform(),
        _waveOut(nullptr),
        _buffers{},
        _headers{},
        _queued{},
        _playing(false)
    {
    }

    GdiPassiveBuzzerAudio::~GdiPassiveBuzzerAudio()
    {
        Stop();
        CloseDevice();
    }

    void GdiPassiveBuzzerAudio::SetPwmService(
        M80::PwmService::IPwmService& pwmService)
    {
        _pwmService = &pwmService;
    }

    void GdiPassiveBuzzerAudio::Update()
    {
        if (_pwmService == nullptr)
        {
            return;
        }

        const M80::PwmService::IPwmService& pwm = *_pwmService;
        const uint32_t frequency = pwm.GetFrequency();
        const float dutyCycle =
            std::clamp(pwm.GetDutyCycle(), 0.0f, 1.0f);
        const bool wantsToPlay =
            pwm.GetStarted() && (frequency > 0) && (dutyCycle > 0.0f);

        if (!wantsToPlay)
        {
            if (_playing)
            {
                Stop();
            }
            return;
        }

        if (!_playing)
        {
            if (!OpenDevice())
            {
                return;
            }
            _waveform.Reset();
            _playing = true;
        }

        _waveform.SetFrequency(frequency);
        _waveform.SetDutyCycle(dutyCycle);
        FeedBuffers();
    }

    bool GdiPassiveBuzzerAudio::OpenDevice()
    {
        if (_waveOut != nullptr)
        {
            return true;
        }

        WAVEFORMATEX format{};
        format.wFormatTag = WAVE_FORMAT_PCM;
        format.nChannels = PassiveBuzzerWaveform::CHANNELS;
        format.nSamplesPerSec = PassiveBuzzerWaveform::SAMPLE_RATE;
        format.wBitsPerSample = PassiveBuzzerWaveform::BITS_PER_SAMPLE;
        format.nBlockAlign = static_cast<WORD>(
            PassiveBuzzerWaveform::CHANNELS *
            (PassiveBuzzerWaveform::BITS_PER_SAMPLE / 8));
        format.nAvgBytesPerSec =
            format.nSamplesPerSec * static_cast<DWORD>(format.nBlockAlign);
        format.cbSize = 0;

        const MMRESULT openResult = waveOutOpen(
            &_waveOut, WAVE_MAPPER, &format, 0, 0, CALLBACK_NULL);
        if ((openResult != MMSYSERR_NOERROR) || (_waveOut == nullptr))
        {
            _waveOut = nullptr;
            return false;
        }

        _queued.fill(false);
        size_t preparedCount = 0;
        for (size_t index = 0; index < BUFFER_COUNT; ++index)
        {
            _headers[index] = {};
            _headers[index].lpData =
                reinterpret_cast<LPSTR>(_buffers[index].data());
            _headers[index].dwBufferLength = static_cast<DWORD>(
                BUFFER_SAMPLE_COUNT * sizeof(int16_t));

            const MMRESULT prepareResult = waveOutPrepareHeader(
                _waveOut, &_headers[index],
                static_cast<UINT>(sizeof(WAVEHDR)));
            if (prepareResult != MMSYSERR_NOERROR)
            {
                for (size_t done = 0; done < preparedCount; ++done)
                {
                    waveOutUnprepareHeader(
                        _waveOut, &_headers[done],
                        static_cast<UINT>(sizeof(WAVEHDR)));
                }
                waveOutClose(_waveOut);
                _waveOut = nullptr;
                return false;
            }
            ++preparedCount;
        }

        return true;
    }

    void GdiPassiveBuzzerAudio::CloseDevice()
    {
        if (_waveOut == nullptr)
        {
            return;
        }

        for (WAVEHDR& header : _headers)
        {
            waveOutUnprepareHeader(
                _waveOut, &header, static_cast<UINT>(sizeof(WAVEHDR)));
        }
        waveOutClose(_waveOut);
        _waveOut = nullptr;
        _queued.fill(false);
    }

    void GdiPassiveBuzzerAudio::Stop()
    {
        if (_waveOut != nullptr)
        {
            waveOutReset(_waveOut);
        }
        _queued.fill(false);
        _playing = false;
    }

    void GdiPassiveBuzzerAudio::FeedBuffers()
    {
        for (size_t index = 0; index < BUFFER_COUNT; ++index)
        {
            if (!IsBufferFree(index))
            {
                continue;
            }

            _waveform.Fill(
                _buffers[index].data(), _buffers[index].size());
            const MMRESULT writeResult = waveOutWrite(
                _waveOut, &_headers[index],
                static_cast<UINT>(sizeof(WAVEHDR)));
            if (writeResult == MMSYSERR_NOERROR)
            {
                _queued[index] = true;
            }
        }
    }

    bool GdiPassiveBuzzerAudio::IsBufferFree(
        size_t index) const
    {
        if (!_queued[index])
        {
            return true;
        }
        return (_headers[index].dwFlags & WHDR_DONE) != 0;
    }
}

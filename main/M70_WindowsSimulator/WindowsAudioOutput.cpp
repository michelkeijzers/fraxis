// @file WindowsAudioOutput.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "WindowsAudioOutput.hpp"
#include <algorithm>

namespace M70
{
    WindowsAudioOutput::~WindowsAudioOutput()
    {
        Stop();
    }

    bool WindowsAudioOutput::Start(
        uint32_t sampleRate,
        uint16_t channels,
        uint16_t bitsPerSample)
    {
        if (_waveOut != nullptr)
        {
            return true;
        }

        WAVEFORMATEX format{};
        format.wFormatTag = WAVE_FORMAT_PCM;
        format.nChannels = channels;
        format.nSamplesPerSec = sampleRate;
        format.wBitsPerSample = bitsPerSample;
        format.nBlockAlign = static_cast<WORD>(
            channels * (bitsPerSample / 8));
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
        _nextBuffer = 0;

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

    void WindowsAudioOutput::Stop()
    {
        CloseDevice();
    }

    void WindowsAudioOutput::CloseDevice()
    {
        if (_waveOut == nullptr)
        {
            return;
        }

        waveOutReset(_waveOut);
        for (WAVEHDR& header : _headers)
        {
            waveOutUnprepareHeader(
                _waveOut, &header, static_cast<UINT>(sizeof(WAVEHDR)));
        }
        waveOutClose(_waveOut);
        _waveOut = nullptr;
        _queued.fill(false);
    }

    bool WindowsAudioOutput::Write(
        const int16_t* samples,
        size_t sampleCount)
    {
        if ((_waveOut == nullptr) || (samples == nullptr))
        {
            return false;
        }

        size_t written = 0;
        while (written < sampleCount)
        {
            const size_t chunkCount = (std::min)(
                sampleCount - written, BUFFER_SAMPLE_COUNT);

            while (!IsBufferFree(_nextBuffer))
            {
                Sleep(1);
            }

            const size_t index = _nextBuffer;
            std::copy_n(
                samples + written,
                chunkCount,
                _buffers[index].begin());

            _headers[index].dwBufferLength = static_cast<DWORD>(
                chunkCount * sizeof(int16_t));
            _headers[index].dwFlags &= ~static_cast<DWORD>(WHDR_DONE);

            const MMRESULT writeResult = waveOutWrite(
                _waveOut, &_headers[index],
                static_cast<UINT>(sizeof(WAVEHDR)));
            if (writeResult != MMSYSERR_NOERROR)
            {
                _queued[index] = false;
                return false;
            }
            _queued[index] = true;
            _nextBuffer = (_nextBuffer + 1) % BUFFER_COUNT;
            written += chunkCount;
        }
        return true;
    }

    bool WindowsAudioOutput::IsBufferFree(
        size_t index) const
    {
        if (!_queued[index])
        {
            return true;
        }
        return (_headers[index].dwFlags & WHDR_DONE) != 0;
    }
}

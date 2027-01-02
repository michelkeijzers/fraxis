// @file AndroidAudioOutput.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "AndroidAudioOutput.hpp"
#include <cstdint>

namespace
{
    constexpr int64_t WRITE_TIMEOUT_NANOSECONDS = 100000000;
}

namespace M70
{
    AndroidAudioOutput::~AndroidAudioOutput()
    {
        Stop();
    }

    bool AndroidAudioOutput::Start(
        uint32_t sampleRate,
        uint16_t channels,
        uint16_t bitsPerSample)
    {
        if (_stream != nullptr)
        {
            return true;
        }
        if ((sampleRate == 0) || (channels == 0) || (bitsPerSample != 16))
        {
            return false;
        }

        AAudioStreamBuilder* builder = nullptr;
        if ((AAudio_createStreamBuilder(&builder) != AAUDIO_OK) ||
            (builder == nullptr))
        {
            return false;
        }

        AAudioStreamBuilder_setDirection(
            builder, AAUDIO_DIRECTION_OUTPUT);
        AAudioStreamBuilder_setSampleRate(
            builder, static_cast<int32_t>(sampleRate));
        AAudioStreamBuilder_setChannelCount(
            builder, static_cast<int32_t>(channels));
        AAudioStreamBuilder_setFormat(builder, AAUDIO_FORMAT_PCM_I16);
        AAudioStreamBuilder_setPerformanceMode(
            builder, AAUDIO_PERFORMANCE_MODE_LOW_LATENCY);

        AAudioStream* stream = nullptr;
        const aaudio_result_t openResult =
            AAudioStreamBuilder_openStream(builder, &stream);
        (void)AAudioStreamBuilder_delete(builder);
        if ((openResult != AAUDIO_OK) || (stream == nullptr))
        {
            return false;
        }

        if (AAudioStream_requestStart(stream) != AAUDIO_OK)
        {
            AAudioStream_close(stream);
            return false;
        }

        _stream = stream;
        return true;
    }

    void AndroidAudioOutput::Stop()
    {
        if (_stream == nullptr)
        {
            return;
        }

        AAudioStream_requestStop(_stream);
        AAudioStream_close(_stream);
        _stream = nullptr;
    }

    bool AndroidAudioOutput::Write(
        const int16_t* samples,
        size_t sampleCount)
    {
        if ((_stream == nullptr) || (samples == nullptr))
        {
            return false;
        }

        size_t written = 0;
        while (written < sampleCount)
        {
            const int32_t frames = AAudioStream_write(
                _stream,
                samples + written,
                static_cast<int32_t>(sampleCount - written),
                WRITE_TIMEOUT_NANOSECONDS);
            if (frames < 0)
            {
                return false;
            }
            written += static_cast<size_t>(frames);
        }
        return true;
    }
}

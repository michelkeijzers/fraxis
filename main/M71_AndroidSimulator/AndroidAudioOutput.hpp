// @file AndroidAudioOutput.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M72_SharedSimulator/IAudioOutput.hpp"
#include <aaudio/AAudio.h>

namespace M70
{
    /// @brief Plays 16-bit PCM through the Android AAudio API.
    class AndroidAudioOutput final : public IAudioOutput
    {
    public:
        AndroidAudioOutput() = default;

        AndroidAudioOutput(
            const AndroidAudioOutput&) = delete;

        AndroidAudioOutput& operator=(
            const AndroidAudioOutput&) = delete;

        AndroidAudioOutput(
            AndroidAudioOutput&&) = delete;

        AndroidAudioOutput& operator=(
            AndroidAudioOutput&&) = delete;

        ~AndroidAudioOutput() override;

        bool Start(
            uint32_t sampleRate,
            uint16_t channels,
            uint16_t bitsPerSample) override;

        void Stop() override;

        bool Write(
            const int16_t* samples,
            size_t sampleCount) override;

    private:
        AAudioStream* _stream = nullptr;
    };
}

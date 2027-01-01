// @file WindowsAudioOutput.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M72_SharedSimulator/IAudioOutput.hpp"
#include <Windows.h>
#include <mmsystem.h>
#include <array>
#include <cstddef>
#include <cstdint>

#pragma comment(lib, "winmm.lib")

namespace M70
{
    /// @brief Plays 16-bit PCM samples with the Windows waveOut API.
    /// @details Uses three rotating buffers so the caller can write continuously
    /// without gaps. Write blocks when all buffers are in use.
    class WindowsAudioOutput : public IAudioOutput
    {
    public:
        WindowsAudioOutput() = default;

        ~WindowsAudioOutput() override;

        WindowsAudioOutput(
            const WindowsAudioOutput&) = delete;

        WindowsAudioOutput& operator=(
            const WindowsAudioOutput&) = delete;

        WindowsAudioOutput(
            WindowsAudioOutput&&) = delete;

        WindowsAudioOutput& operator=(
            WindowsAudioOutput&&) = delete;

        bool Start(
            uint32_t sampleRate,
            uint16_t channels,
            uint16_t bitsPerSample) override;

        void Stop() override;

        bool Write(
            const int16_t* samples,
            size_t sampleCount) override;

    private:
        static constexpr size_t BUFFER_COUNT = 3;

        static constexpr size_t BUFFER_SAMPLE_COUNT = 1024;

        void CloseDevice();

        [[nodiscard]] bool IsBufferFree(
            size_t index) const;

        HWAVEOUT _waveOut = nullptr;

        std::array<
            std::array<int16_t, BUFFER_SAMPLE_COUNT>,
            BUFFER_COUNT> _buffers{};

        std::array<WAVEHDR, BUFFER_COUNT> _headers{};

        std::array<bool, BUFFER_COUNT> _queued{};

        size_t _nextBuffer = 0;
    };
}

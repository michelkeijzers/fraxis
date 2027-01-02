// @file IAudioOutput.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstddef>
#include <cstdint>

namespace M70
{
    /// @brief Platform independent audio output stream.
    class IAudioOutput
    {
    public:
        virtual ~IAudioOutput() = default;

        virtual bool Start(
            uint32_t sampleRate,
            uint16_t channels,
            uint16_t bitsPerSample) = 0;

        virtual void Stop() = 0;

        /// @brief Writes interleaved 16-bit samples to the output.
        /// @details Blocks when the output has no free buffer space.
        virtual bool Write(
            const int16_t* samples,
            size_t sampleCount) = 0;
    };
}

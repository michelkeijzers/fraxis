// @file I2sOutputQueue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Queue.hpp"
#include "../Types.hpp"
#include <cstdint>
// Do not remove cstddef, needed for size_t in ESP build.
#include <cstddef>

class I2sOutputQueue : public M30::Queue
{
public:
    explicit I2sOutputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        M30::Queue(rtosQueue)
    {}


    I2sOutputQueue(
        const I2sOutputQueue&) = delete;

    I2sOutputQueue& operator=(
        const I2sOutputQueue&) = delete;

    I2sOutputQueue(
        I2sOutputQueue&&) = delete;

    I2sOutputQueue& operator=(
        I2sOutputQueue&&) = delete;

    ~I2sOutputQueue() override = default;

    struct Message
    {
        enum class EType : uint8_t
        {
            PlaySamples,
            PlayWavFile
        };

        EType type;

        union
        {
            struct
            {
                const int16_t* buffer;
                size_t length;
                M30::Types::EI2sDeviceId deviceId;
            } playSamples;

            struct
            {
                const char* filename;
                bool stream;
            } playWavFile;
        };
    };

    constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 100;
    constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);
};

// @file I2sMixer.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2sMixer.hpp"

namespace M40::I2s
{
    I2sMixer::I2sMixer()
    :
        _channels{},
        _mixedBuffer{}
    {
        for (auto& channel : _channels)
        {
            channel.data = nullptr;
            channel.length = 0;
            channel.position = 0;
            channel.active = false;
        }
        _mixedBuffer.resize(BUFFER_SIZE);
    }

    void I2sMixer::AddSound(
        const int16_t* data,
        size_t length,
        uint8_t channel)
    {
        if (channel >= MAX_SIMULTANEOUS_SOUNDS)
        {
            return;
        }
        _channels[channel].data = data;
        _channels[channel].length = length;
        _channels[channel].position = 0;
        _channels[channel].active = true;
    }

    void I2sMixer::RemoveSound(
        uint8_t channel)
    {
        if (channel >= MAX_SIMULTANEOUS_SOUNDS)
        {
            return;
        }
        _channels[channel].active = false;
    }

    void I2sMixer::Mix(
        int16_t* outputBuffer,
        size_t length)
    {
        for (size_t i = 0; i < length; i++)
        {
            int32_t mixedSample = 0;
            for (auto& channel : _channels)
            {
                if (channel.active && channel.data && channel.position < channel.length)
                {
                    mixedSample += channel.data[channel.position];
                    channel.position++;
                }
            }
            outputBuffer[i] = static_cast<int16_t>(mixedSample);
        }
    }

    void I2sMixer::Process() const
    {
        // NOSONAR TODO I2S
    }
}

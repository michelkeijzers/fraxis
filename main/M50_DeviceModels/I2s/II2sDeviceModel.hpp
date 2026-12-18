// @file II2sDeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M50::I2s
{
    class II2sDeviceModel
    {
    public:
        virtual ~II2sDeviceModel() = default;

        [[nodiscard]] virtual uint8_t GetBclkPin() const = 0;
        
        virtual void SetBclkPin(
            uint8_t bclkPin) = 0;

        [[nodiscard]] virtual uint8_t GetWsPin() const = 0;
        
        virtual void SetWsPin(
            uint8_t wsPin) = 0;

        [[nodiscard]] virtual uint8_t GetDinPin() const = 0;
        
        virtual void SetDinPin(
            uint8_t dinPin) = 0;

        [[nodiscard]] virtual uint8_t GetDoutPin() const = 0;
        
        virtual void SetDoutPin(
            uint8_t doutPin) = 0;

        [[nodiscard]] virtual uint32_t GetSampleRate() const = 0;
        
        virtual void SetSampleRate(
            uint32_t sampleRate) = 0;

        [[nodiscard]] virtual uint16_t GetBitsPerSample() const = 0;
        
        virtual void SetBitsPerSample(
            uint16_t bitsPerSample) = 0;

        [[nodiscard]] virtual uint8_t GetChannels() const = 0;
        
        virtual void SetChannels(
            uint8_t channels) = 0;

        [[nodiscard]] virtual uint8_t GetPort() const = 0;
        
        virtual void SetPort(
            uint8_t port) = 0;

    private:
        uint8_t _port;

        uint8_t _bclkPin;

        uint8_t _wsPin;

        uint8_t _dinPin;

        uint8_t _doutPin;

        uint32_t _sampleRate;

        uint16_t _bitsPerSample;

        uint8_t _channels;
    };
}

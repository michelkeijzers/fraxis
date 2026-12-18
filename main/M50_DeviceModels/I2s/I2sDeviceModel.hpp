// @file I2sDeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "II2sDeviceModel.hpp"
#include "../../M60_DeviceDrivers/I2s/II2sDeviceDriver.hpp"
#include "../DeviceModel.hpp"
#include <cstdint>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M50::I2s
{
    class I2sDeviceModel : public DeviceModel, public II2sDeviceModel
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        I2sDeviceModel(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        I2sDeviceModel(
            const I2sDeviceModel&) = delete;

        I2sDeviceModel& operator=(
            const I2sDeviceModel&) = delete;

        I2sDeviceModel(
            I2sDeviceModel&&) = delete;

        I2sDeviceModel& operator=(
            I2sDeviceModel&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~I2sDeviceModel() override;

        void Initialize() override;

        [[nodiscard]] uint8_t GetBclkPin() const override;
        
        void SetBclkPin(
            uint8_t bclkPin) override;

        [[nodiscard]] uint8_t GetWsPin() const override;

        void SetWsPin(
            uint8_t wsPin) override;

        [[nodiscard]] uint8_t GetDinPin() const override;

        void SetDinPin(
            uint8_t dinPin) override;

        [[nodiscard]] uint8_t GetDoutPin() const override;

        void SetDoutPin(
            uint8_t doutPin) override;

        [[nodiscard]] uint32_t GetSampleRate() const override;

        void SetSampleRate(
            uint32_t sampleRate) override;

        [[nodiscard]] uint16_t GetBitsPerSample() const override;

        void SetBitsPerSample(
            uint16_t bitsPerSample) override;

        [[nodiscard]] uint8_t GetChannels() const override;
 
        void SetChannels(
            uint8_t channels) override;

        [[nodiscard]] uint8_t GetPort() const override;

        void SetPort(
            uint8_t port) override;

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

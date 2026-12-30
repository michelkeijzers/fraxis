// @file EspI2sService.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspI2sService.hpp"
#include "driver/i2s.h"
#include "freertos/FreeRTOS.h"

namespace
{
    TickType_t ToTicks(uint32_t timeoutInMs)
    {
        constexpr TickType_t MAX_FINITE_TICKS =
            static_cast<TickType_t>(portMAX_DELAY - 1);
        uint64_t ticks = (static_cast<uint64_t>(timeoutInMs) *
            static_cast<uint64_t>(configTICK_RATE_HZ)) / 1000U;
        if (ticks > MAX_FINITE_TICKS)
        {
            ticks = MAX_FINITE_TICKS;
        }
        if ((timeoutInMs > 0U) && (ticks == 0U))
        {
            ticks = 1U;
        }
        return static_cast<TickType_t>(ticks);
    }
}

namespace M80::I2sService
{
    EspI2sService::EspI2sService(
        M90::Assert::IAssert& assert)
    :
        I2sService(assert),
        _config(),
        _pinConfig(),
        _channels(0)
    {}

    EspI2sService::~EspI2sService()
    {}

    bool EspI2sService::ParamConfig(
        uint8_t port,
        uint8_t bclkPin,
        uint8_t wsPin,
        uint8_t dinPin,
        uint8_t doutPin,
        uint32_t sampleRate,
        uint16_t bitsPerSample,
        uint8_t channels)
    {
        _channels = channels;

        _config.mode = static_cast<i2s_mode_t>(I2S_MODE_MASTER | I2S_MODE_TX | I2S_MODE_RX);
        _config.sample_rate = sampleRate;
        _config.bits_per_sample = static_cast<i2s_bits_per_sample_t>(bitsPerSample);
        _config.channel_format = channels == 1 ? I2S_CHANNEL_FMT_ONLY_LEFT : I2S_CHANNEL_FMT_RIGHT_LEFT;
        _config.communication_format = I2S_COMM_FORMAT_STAND_I2S;
        _config.dma_desc_num = 8; // was: dma_buff_count
        _config.dma_frame_num = 1024; // was: dma_buf_len
        _config.use_apll = false;
        _config.tx_desc_auto_clear = true;
        _config.fixed_mclk = 0;
        _pinConfig.bck_io_num = bclkPin;
        _pinConfig.ws_io_num = wsPin;
        _pinConfig.data_out_num = doutPin;
        _pinConfig.data_in_num = dinPin;

        return true;
    }

    bool EspI2sService::DriverInstall(
        uint8_t port)
    {
        i2s_port_t i2sPort = static_cast<i2s_port_t>(port);
        esp_err_t result = i2s_driver_install(i2sPort,& _config, 0, nullptr);
        if (result != ESP_OK)
        {
            return false;
        }
        result = i2s_set_pin(i2sPort,& _pinConfig);
        return result == ESP_OK;
    }

    bool EspI2sService::Start(
        uint8_t port)
    {
        i2s_port_t i2sPort = static_cast<i2s_port_t>(port);
        return i2s_start(i2sPort) == ESP_OK;
    }

    bool EspI2sService::Stop(
        uint8_t port)
    {
        i2s_port_t i2sPort = static_cast<i2s_port_t>(port);
        return i2s_stop(i2sPort) == ESP_OK;
    }

    size_t EspI2sService::Read(
        uint8_t port,
        void* buffer,
        size_t length,
        uint32_t timeoutInMs)
    {
        i2s_port_t i2sPort = static_cast<i2s_port_t>(port);
        size_t bytesRead = 0;

        const TickType_t ticksToWait = ToTicks(timeoutInMs);
        esp_err_t result = i2s_read(i2sPort, buffer, length, &bytesRead, ticksToWait);
        if (result != ESP_OK)
        {
            return 0;
        }
        return bytesRead;
    }

    size_t EspI2sService::Write(
        uint8_t port,
        const void* buffer,
        size_t length,
        uint32_t timeoutInMs)
    {
        i2s_port_t i2sPort = static_cast<i2s_port_t>(port);
        size_t bytesWritten = 0;

        const TickType_t ticksToWait = ToTicks(timeoutInMs);
        esp_err_t result = i2s_write(i2sPort, buffer, length, &bytesWritten, ticksToWait);

        if (result != ESP_OK)
        {
            return 0;
        }
        return bytesWritten;
    }

    bool EspI2sService::SetClock(
        uint8_t port,
        uint32_t sampleRate)
    {
        i2s_port_t i2sPort = static_cast<i2s_port_t>(port);

        i2s_channel_t channelType =
            (_channels == 1)
            ? I2S_CHANNEL_MONO
            : I2S_CHANNEL_STEREO;

        return i2s_set_clk(
            i2sPort,
            sampleRate,
            _config.bits_per_sample,
            channelType) == ESP_OK;
    }
}

#endif // ESP_PLATFORM

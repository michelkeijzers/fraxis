// @file EspRmtService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspRmtService.hpp"
#include "freertos/FreeRTOS.h"
#include "soc/soc_caps.h"
#include <limits>

namespace M80::RmtService
{
    namespace
    {
        bool IsValidChannel(uint8_t channel)
        {
            return channel < IRmtService::NUMBER_OF_CHANNELS;
        }
    }

    EspRmtService::EspRmtService(
        M90::Assert::IAssert& assert)
    :
        RmtService(assert),
        _channels{},
        _encoders{}
    {
        // No functionality required.
    }

    EspRmtService::~EspRmtService()
    {}

    esp_err_t EspRmtService::DelEncoder(uint8_t channel)
    {
        if (!IsValidChannel(channel))
        {
            return ESP_ERR_INVALID_ARG;
        }

        if (_encoders[channel] == nullptr)
        {
            return ESP_OK;
        }

        rmt_encoder_handle_t encoder = _encoders[channel];
        _encoders[channel] = nullptr;
        return rmt_del_encoder(encoder);
    }

    esp_err_t EspRmtService::DelChannel(uint8_t channel)
    {
        if (!IsValidChannel(channel))
        {
            return ESP_ERR_INVALID_ARG;
        }

        if (_channels[channel] == nullptr)
        {
            return ESP_OK;
        }

        rmt_channel_handle_t rmtChannel = _channels[channel];
        _channels[channel] = nullptr;
        return rmt_del_channel(rmtChannel);
    }

    esp_err_t EspRmtService::NewTxChannel(
        uint8_t channel,
        uint8_t pin)
    {
        if (!IsValidChannel(channel))
        {
            return ESP_ERR_INVALID_ARG;
        }

        rmt_tx_channel_config_t tx_config = {};
        tx_config.gpio_num = static_cast<gpio_num_t>(pin);
        tx_config.clk_src = RMT_CLK_SRC_DEFAULT;
        // One hardware memory block per channel. On ESP32-S3 a block has 48
        // symbols; 64 would reserve two blocks and block the third channel.
        tx_config.mem_block_symbols = SOC_RMT_MEM_WORDS_PER_CHANNEL;
        tx_config.resolution_hz = 10'000'000;   // 10 MHz
        tx_config.trans_queue_depth = 4;

        return rmt_new_tx_channel(&tx_config, &_channels[channel]);
    }

    esp_err_t EspRmtService::Enable(uint8_t channel)
    {
        if (!IsValidChannel(channel) || _channels[channel] == nullptr)
        {
            return ESP_ERR_INVALID_ARG;
        }
        return rmt_enable(_channels[channel]);
    }

    esp_err_t EspRmtService::NewBytesEncoder(uint8_t channel,
                                             const BytesEncoderConfig &config)
    {
        if (!IsValidChannel(channel) || _channels[channel] == nullptr)
        {
            return ESP_ERR_INVALID_ARG;
        }
        rmt_bytes_encoder_config_t encoder_config = {};
        encoder_config.bit0.duration0 =
            static_cast<uint16_t>(config.bit0HighTicks & 0x7FFFU);
        encoder_config.bit0.level0 = 1;
        encoder_config.bit0.duration1 =
            static_cast<uint16_t>(config.bit0LowTicks & 0x7FFFU);
        encoder_config.bit0.level1 = 0;
        encoder_config.bit1.duration0 =
            static_cast<uint16_t>(config.bit1HighTicks & 0x7FFFU);
        encoder_config.bit1.level0 = 1;
        encoder_config.bit1.duration1 =
            static_cast<uint16_t>(config.bit1LowTicks & 0x7FFFU);
        encoder_config.bit1.level1 = 0;
        encoder_config.flags.msb_first = 1;
        return rmt_new_bytes_encoder(&encoder_config, &_encoders[channel]);
    }

    esp_err_t EspRmtService::Transmit(
        uint8_t channel,
        const void* payload,
        size_t payload_bytes)
    {
        if (!IsValidChannel(channel) || _channels[channel] == nullptr ||
            _encoders[channel] == nullptr)
        {
            return ESP_ERR_INVALID_ARG;
        }
        rmt_transmit_config_t transmit_config = {};
        transmit_config.loop_count = 0;

        return rmt_transmit(
            _channels[channel], _encoders[channel], payload, payload_bytes,
            &transmit_config);
    }

    esp_err_t EspRmtService::TxWaitAllDone(
        uint8_t channel,
        uint32_t timeoutInMs)
    {
        if (!IsValidChannel(channel) || _channels[channel] == nullptr)
        {
            return ESP_ERR_INVALID_ARG;
        }
        const int timeoutMs = (timeoutInMs >
            static_cast<uint32_t>(std::numeric_limits<int>::max()))
            ? std::numeric_limits<int>::max()
            : static_cast<int>(timeoutInMs);
        return rmt_tx_wait_all_done(_channels[channel], timeoutMs);
    }
}

#endif // ESP_PLATFORM

// @file EspRmtService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspRmtService.hpp"
#include "freertos/FreeRTOS.h"

namespace M80::RmtService
{
    namespace
    {
        bool IsValidChannel(uint8_t channel)
        {
            return channel < IRmtService::MAX_CHANNELS;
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

    esp_err_t EspRmtService::DelEncoder()
    {
        return DelEncoder(uint8_t{0});
    }

    esp_err_t EspRmtService::DelChannel()
    {
        return DelChannel(uint8_t{0});
    }

    esp_err_t EspRmtService::NewTxChannel(
        uint8_t pin)
    {
        return NewTxChannel(pin, uint8_t{0});
    }

    esp_err_t EspRmtService::Enable()
    {
        return Enable(uint8_t{0});
    }

    esp_err_t EspRmtService::NewSimpleEncoder()
    {
        return NewSimpleEncoder(uint8_t{0});
    }

    esp_err_t EspRmtService::Transmit(
        const void* payload,
        size_t payload_bytes)
    {
        return Transmit(uint8_t{0}, payload, payload_bytes);
    }

    esp_err_t EspRmtService::TxWaitAllDone()
    {
        return TxWaitAllDone(uint8_t{0});
    }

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
        uint8_t pin,
        uint8_t channel)
    {
        if (!IsValidChannel(channel))
        {
            return ESP_ERR_INVALID_ARG;
        }

        rmt_tx_channel_config_t tx_config = {};
        tx_config.gpio_num = static_cast<gpio_num_t>(pin);
        tx_config.clk_src = RMT_CLK_SRC_DEFAULT;
        tx_config.mem_block_symbols = 64;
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

    esp_err_t EspRmtService::NewSimpleEncoder(uint8_t channel)
    {
        if (!IsValidChannel(channel))
        {
            return ESP_ERR_INVALID_ARG;
        }

        rmt_simple_encoder_config_t enc_cfg = {};
        return rmt_new_simple_encoder(&enc_cfg, &_encoders[channel]);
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

    esp_err_t EspRmtService::TxWaitAllDone(uint8_t channel)
    {
        if (!IsValidChannel(channel) || _channels[channel] == nullptr)
        {
            return ESP_ERR_INVALID_ARG;
        }

        constexpr int infiniteWait = -1;
        return rmt_tx_wait_all_done(_channels[channel], infiniteWait);
    }
}

#endif // ESP_PLATFORM

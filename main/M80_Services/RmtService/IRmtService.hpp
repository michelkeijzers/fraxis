// @file IRmtService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#ifdef ESP_PLATFORM
#include "esp_err.h"
#else
#include  "../WindowsEspErr.hpp"
#endif

#include "../../M80_Services/IService.hpp"
#include <cstdint>
#include <stddef.h>
#include <vector>

namespace M80::RmtService
{
    class IRmtService : public IService
    {
    public:
        static constexpr uint8_t MAX_CHANNELS = 3;

        virtual ~IRmtService() = default;

        virtual esp_err_t DelEncoder() = 0;

        virtual esp_err_t DelChannel() = 0;

        virtual esp_err_t NewTxChannel(
            uint8_t pin) = 0;

        virtual esp_err_t Enable() = 0;

        virtual esp_err_t NewSimpleEncoder() = 0;

        virtual esp_err_t Transmit(
            const void* payload, // NOSONAR S5008: TODO: void* to more useful
            size_t payload_bytes) = 0;

        virtual esp_err_t TxWaitAllDone() = 0;

        // Channel-aware operations. The default implementations forward channel 0
        // to the single-channel methods for existing test doubles.
        virtual esp_err_t DelEncoder(uint8_t channel)
        {
            return channel == 0 ? DelEncoder() : ESP_FAIL;
        }

        virtual esp_err_t DelChannel(uint8_t channel)
        {
            return channel == 0 ? DelChannel() : ESP_FAIL;
        }

        virtual esp_err_t NewTxChannel(uint8_t pin, uint8_t channel)
        {
            return channel == 0 ? NewTxChannel(pin) : ESP_FAIL;
        }

        virtual esp_err_t Enable(uint8_t channel)
        {
            return channel == 0 ? Enable() : ESP_FAIL;
        }

        virtual esp_err_t NewSimpleEncoder(uint8_t channel)
        {
            return channel == 0 ? NewSimpleEncoder() : ESP_FAIL;
        }

        virtual esp_err_t Transmit(
            uint8_t channel,
            const void* payload,
            size_t payload_bytes)
        {
            return channel == 0 ? Transmit(payload, payload_bytes) : ESP_FAIL;
        }

        virtual esp_err_t TxWaitAllDone(uint8_t channel)
        {
            return channel == 0 ? TxWaitAllDone() : ESP_FAIL;
        }
    };
}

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
struct BytesEncoderConfig
{
    uint16_t bit0HighTicks;
    uint16_t bit0LowTicks;
    uint16_t bit1HighTicks;
    uint16_t bit1LowTicks;
};

    class IRmtService : public IService
    {
    public:
        /// @brief Maximum number of RMT TX channels (ESP32-S3 has 4 TX channels).
        static constexpr uint8_t NUMBER_OF_CHANNELS = 4;

        virtual ~IRmtService() = default;

        virtual esp_err_t DelEncoder(uint8_t channel) = 0;

        virtual esp_err_t DelChannel(uint8_t channel) = 0;

        virtual esp_err_t NewTxChannel(
            uint8_t channel,
            uint8_t pin) = 0;

        virtual esp_err_t Enable(uint8_t channel) = 0;

        virtual esp_err_t NewBytesEncoder(uint8_t channel,
                                          const BytesEncoderConfig &config) = 0;

        virtual esp_err_t Transmit(
            uint8_t channel,
            const void* payload, // NOSONAR S5008: TODO: void* to more useful
            size_t payload_bytes) = 0;

        virtual esp_err_t TxWaitAllDone(
            uint8_t channel,
            uint32_t timeoutInMs) = 0;
    };
}

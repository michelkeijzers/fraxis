// @file EspRmtService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#pragma once

#include "RmtService.hpp"
#include "driver/rmt_tx.h"

namespace M90::Assert
{
    class IAssert;
}

namespace M80::RmtService
{
    class EspRmtService : public RmtService
    {
    public:
        explicit EspRmtService(
            M90::Assert::IAssert& assert);

        EspRmtService(
            const EspRmtService&) = delete;

        EspRmtService& operator=(
            const EspRmtService&) = delete;

        EspRmtService(
            EspRmtService&&) = delete;

        EspRmtService& operator=(
            EspRmtService&&) = delete;

        ~EspRmtService() override;

    private:
        esp_err_t DelEncoder() override;

        esp_err_t DelChannel() override;

        esp_err_t NewTxChannel(
            uint8_t pin) override;

        esp_err_t Enable() override;

        esp_err_t NewSimpleEncoder() override;

        esp_err_t Transmit(
            const void* payload,
            size_t payload_bytes) override;

        esp_err_t TxWaitAllDone() override;

        rmt_channel_handle_t _channel;
        rmt_encoder_handle_t _encoder;
    };
}

#endif

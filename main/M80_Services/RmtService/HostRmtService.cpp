// @file HostRmtService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "HostRmtService.hpp"

namespace M80::RmtService
{
    HostRmtService::HostRmtService(
        M90::Assert::IAssert& assert)
    :
        RmtService(assert)
    {
        // No functionality required.
    }

    esp_err_t HostRmtService::DelEncoder(uint8_t /* channel */)
    {
        return ESP_OK;
    }

    esp_err_t HostRmtService::DelChannel(uint8_t /* channel */)
    {
        return ESP_OK;
    }

    esp_err_t HostRmtService::NewTxChannel(
        uint8_t /* channel */,
        uint8_t /* pin */)
    {
        return ESP_OK;
    }

    esp_err_t HostRmtService::Enable(uint8_t /* channel */)
    {
        return ESP_OK;
    }

    esp_err_t
    HostRmtService::NewBytesEncoder(uint8_t /* channel */,
                                    const BytesEncoderConfig & /* config */)
    {
        return ESP_OK;
    }

    esp_err_t HostRmtService::Transmit(
        uint8_t /* channel */,
        const void* /* payload */,  // NOSONAR: S5008: void * TODO: Change type
        size_t /* payload_bytes */)
    {
        // This is the location where an update notification would be in place.
        // However, this overfloods the simulator, so it is handled inside the simulator loop.
        return ESP_OK;
    }

    esp_err_t HostRmtService::TxWaitAllDone(
        uint8_t /* channel */,
        uint32_t /* timeoutInMs */)
    {
        return ESP_OK;
    }
}

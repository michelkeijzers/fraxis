// @file WindowsRmtService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "WindowsRmtService.hpp"
#include "../../M70_WindowsGdi/GdiSimulator.hpp"
#include "Windows.h"

namespace M80::RmtService
{
    WindowsRmtService::WindowsRmtService(
        M90::Assert::IAssert& assert)
    :
        RmtService(assert)
    {
        // No functionality required.
    }

    esp_err_t WindowsRmtService::DelEncoder()
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::DelChannel()
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::NewTxChannel(
        uint8_t /* pin */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::Enable()
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::NewSimpleEncoder()
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::Transmit(
        const void* /* payload */,  // NOSONAR: S5008: void * TODO: Change type
        size_t /* payload_bytes */)
    {
        // This is the location where a WM Post message to Windows would be in place.
        // However, this overfloods the GDI, so it is handled inside GdiSimulator.
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::TxWaitAllDone()
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::DelEncoder(uint8_t /* channel */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::DelChannel(uint8_t /* channel */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::NewTxChannel(
        uint8_t /* pin */,
        uint8_t /* channel */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::Enable(uint8_t /* channel */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::NewSimpleEncoder(uint8_t /* channel */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::Transmit(
        uint8_t /* channel */,
        const void* /* payload */,  // NOSONAR: S5008: void * TODO: Change type
        size_t /* payload_bytes */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsRmtService::TxWaitAllDone(uint8_t /* channel */)
    {
        return ESP_OK;
    }
}

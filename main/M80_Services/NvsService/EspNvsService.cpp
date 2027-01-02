// @file EspNvsService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspNvsService.hpp"
#include "nvs_flash.h"
#include "nvs.h"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include <string.h>
#include <vector>

namespace M80::NvsService
{
    EspNvsService::EspNvsService(
        M90::Assert::IAssert& assert)
    :
        NvsService(assert),
        _handle(0)
    {
        SetPartition("nvs");
        SetReadWriteMode(EReadWriteMode::ReadOnly);
    }

    esp_err_t EspNvsService::FlashInit()
    {
        return nvs_flash_init();
    }

    esp_err_t EspNvsService::FlashErase()
    {
        return nvs_flash_erase();
    }

    bool EspNvsService::GetStats(NvsStats &stats)
    {
        nvs_stats_t nvsStats{};
        if (nvs_get_stats(GetPartition().data(), &nvsStats) != ESP_OK)
        {
            return false;
        }
        stats.usedEntries = static_cast<uint32_t>(nvsStats.used_entries);
        stats.freeEntries = static_cast<uint32_t>(nvsStats.free_entries);
        stats.totalEntries = static_cast<uint32_t>(nvsStats.total_entries);
        return true;
    }

    esp_err_t EspNvsService::Open(
        EReadWriteMode mode)
    {
        if ((_handle != 0) && (GetReadWriteMode() == mode))
        {
            return ESP_OK;
        }

        if (_handle != 0)
        {
            nvs_close(_handle);
            _handle = 0;
        }

        nvs_handle_t handle = 0;
        const esp_err_t err = nvs_open_from_partition(
            GetPartition().data(),
            GetNamespace().data(),
            ReadWriteModeToNvsReadWriteMode(mode),
            &handle);
        if (err == ESP_OK)
        {
            _handle = handle;
            SetReadWriteMode(mode);
        }
        return err;
    }

    esp_err_t EspNvsService::WriteStringWhileInReadWriteMode(
        std::string_view key,
        std::string_view value)
    {
        return nvs_set_str(_handle, key.data(), value.data());
    }

    esp_err_t EspNvsService::ReadStringWhileInReadOnlyMode(
        std::string_view key,
        std::string& value)
    {
        value.clear();

        size_t length = 0;
        esp_err_t err = nvs_get_str(_handle, key.data(), nullptr, &length);
        if (err != ESP_OK)
        {
            return err;
        }

        if (length == 0)
        {
            return ESP_OK;
        }

        std::string buffer(length, '\0');
        err = nvs_get_str(_handle, key.data(), buffer.data(), &length);
        if (err != ESP_OK)
        {
            return err;
        }

        if ((length > 0) && (buffer[length - 1] == '\0'))
        {
            buffer.resize(length - 1);
        }
        else
        {
            buffer.resize(length);
        }
        value = buffer;
        return ESP_OK;
    }

    esp_err_t EspNvsService::WriteUint8WhileInReadWriteMode(
        std::string_view key,
        uint8_t value)
    {
        return nvs_set_u8(_handle, key.data(), value);
    }

    esp_err_t EspNvsService::ReadUint8WhileInReadOnlyMode(
        std::string_view key,
        uint8_t& value)
    {
        return nvs_get_u8(_handle, key.data(),& value);
    }

    esp_err_t EspNvsService::WriteUint16WhileInReadWriteMode(
        std::string_view key,
        uint16_t value)
    {
        return nvs_set_u16(_handle, key.data(), value);
    }

    esp_err_t EspNvsService::ReadUint16WhileInReadOnlyMode(
        std::string_view key,
        uint16_t& value)
    {
        return nvs_get_u16(_handle, key.data(),& value);
    }

    esp_err_t EspNvsService::WriteUint32WhileInReadWriteMode(
        std::string_view key,
        uint32_t value)
    {
        return nvs_set_u32(_handle, key.data(), value);
    }

    esp_err_t EspNvsService::ReadUint32WhileInReadOnlyMode(
        std::string_view key,
        uint32_t& value)
    {
        return nvs_get_u32(_handle, key.data(),& value);
    }

    esp_err_t EspNvsService::WriteBlobWhileInReadWriteMode(
        std::string_view key,
        const uint8_t* data,
        size_t length)
    {
        return nvs_set_blob(_handle, key.data(), data, length);
    }

    esp_err_t EspNvsService::ReadBlobWhileInReadOnlyMode(
        std::string_view key,
        uint8_t* data,
        size_t& length)
    {
        return nvs_get_blob(_handle, key.data(), data,& length);
    }

    esp_err_t EspNvsService::EraseKey(
        std::string_view key)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadWrite);
        if (err != ESP_OK)
        {
            return err;
        }
        return nvs_erase_key(_handle, key.data());
    }

    esp_err_t EspNvsService::EraseNamespace()
    {
        esp_err_t err = Open(EReadWriteMode::ReadWrite);
        if (err != ESP_OK)
        {
            return err;
        }
        err = nvs_erase_all(_handle);
        if (err == ESP_OK)
        {
            err = CommitAndClose();
        }
        return err;
    }

    esp_err_t EspNvsService::Close()
    {
        if (_handle == 0)
        {
            return ESP_FAIL;
        }

        nvs_close(_handle);
        _handle = 0;
        return ESP_OK;
    }

    esp_err_t EspNvsService::CommitAndClose()
    {
        if (_handle == 0)
        {
            return ESP_FAIL;
        }

        const esp_err_t err = nvs_commit(_handle);
        const esp_err_t closeErr = Close();
        return (err == ESP_OK) ? closeErr : err;
    }

    nvs_open_mode_t EspNvsService::ReadWriteModeToNvsReadWriteMode(
        EReadWriteMode mode)
    {
        switch (mode)
        {
        case EReadWriteMode::ReadOnly:
            return NVS_READONLY;

        case EReadWriteMode::ReadWrite:
            return NVS_READWRITE;

        default:
            return NVS_READONLY;
        }
    }
}

#endif // ESP_PLATFORM

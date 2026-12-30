// @file NvsService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "NvsService.hpp"
#if ESP_PLATFORM
#include "nvs_flash.h"
#endif

namespace M80::NvsService
{
    NvsService::NvsService(
        M90::Assert::IAssert& assert)
    :
        M80::Service(assert),
        _readWriteMode(EReadWriteMode::ReadOnly)
    {
        // No functionality required.
    }

    esp_err_t NvsService::Initialize()
    {
        bool needsFlashErase = false;
        esp_err_t err = FlashInit(needsFlashErase);
        if (needsFlashErase)
        {
            err = FlashErase();
            if (err == ESP_OK)
            {
                err = FlashInit(needsFlashErase);
            }
        }
        return err;
    }

    void NvsService::SetPartition(
        std::string_view partition)
    {
        _partition = partition;
    }

    std::string_view NvsService::GetPartition() const
    {
        return _partition;
    }

    void NvsService::SetNamespace(
        std::string_view namespaceName)
    {
        _namespaceName = namespaceName;
    }

    std::string_view NvsService::GetNamespace() const
    {
        return _namespaceName;
    }

    esp_err_t NvsService::FlashInit(
        bool& needsFlashErase)
    {
        esp_err_t err = FlashInit();
        needsFlashErase = (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND);
        return err;
    }

    NvsService::EReadWriteMode NvsService::GetReadWriteMode() const
    {
        return _readWriteMode;
    }

    void NvsService::SetReadWriteMode(
        EReadWriteMode readWriteMode)
    {
        _readWriteMode = readWriteMode;
    }

    bool NvsService::GoingFromReadOnlyToReadWrite(
        EReadWriteMode mode) const
    {
        return
            ((GetReadWriteMode() == EReadWriteMode::ReadOnly) &&
                (mode == EReadWriteMode::ReadWrite));
    }

    esp_err_t NvsService::ReadString(
        std::string_view key,
        std::string& value)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadOnly);
        if (err != ESP_OK)
        {
            return err;
        }
        return ReadStringWhileInReadOnlyMode(key, value);
    }

    esp_err_t NvsService::WriteString(
        std::string_view key,
        std::string_view value)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadWrite);
        if (err != ESP_OK)
        {
            return err;
        }
        return WriteStringWhileInReadWriteMode(key, value);
    }

    esp_err_t NvsService::ReadUint8(
        std::string_view key,
        uint8_t& value)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadOnly);
        if (err != ESP_OK)
        {
            return err;
        }
        return ReadUint8WhileInReadOnlyMode(key, value);
    }

    esp_err_t NvsService::WriteUint8(
        std::string_view key,
        uint8_t value)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadWrite);
        if (err != ESP_OK)
        {
            return err;
        }
        return WriteUint8WhileInReadWriteMode(key, value);
    }

    esp_err_t NvsService::ReadUint16(
        std::string_view key,
        uint16_t& value)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadOnly);
        if (err != ESP_OK)
        {
            return err;
        }
        return ReadUint16WhileInReadOnlyMode(key, value);
    }

    esp_err_t NvsService::WriteUint16(
        std::string_view key,
        uint16_t value)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadWrite);
        if (err != ESP_OK)
        {
            return err;
        }
        return WriteUint16WhileInReadWriteMode(key, value);
    }

    esp_err_t NvsService::ReadUint32(
        std::string_view key,
        uint32_t& value)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadOnly);
        if (err != ESP_OK)
        {
            return err;
        }
        return ReadUint32WhileInReadOnlyMode(key, value);
    }

    esp_err_t NvsService::WriteUint32(
        std::string_view key,
        uint32_t value)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadWrite);
        if (err != ESP_OK)
        {
            return err;
        }
        return WriteUint32WhileInReadWriteMode(key, value);
    }

    esp_err_t NvsService::ReadBlob(
        std::string_view key,
        uint8_t* data,
        size_t& length)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadOnly);
        if (err != ESP_OK)
        {
            return err;
        }
        return ReadBlobWhileInReadOnlyMode(key, data, length);
    }

    esp_err_t NvsService::WriteBlob(
        std::string_view key,
        const uint8_t* data,
        size_t length)
    {
        const esp_err_t err = Open(EReadWriteMode::ReadWrite);
        if (err != ESP_OK)
        {
            return err;
        }
        return WriteBlobWhileInReadWriteMode(key, data, length);
    }
}

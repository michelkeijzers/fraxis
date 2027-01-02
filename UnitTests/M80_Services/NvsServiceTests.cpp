// @file NvsServiceTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "M80_Services/NvsService/NvsService.hpp"
#include "Mocks.hpp"
#include "TestFramework.hpp"
#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace
{
    class FakeNvs final : public M80::NvsService::NvsService
    {
    public:
        explicit FakeNvs(M90::Assert::IAssert& assert)
        :
            NvsService(assert)
        {
        }

        bool GetStats(M80::NvsService::NvsStats &stats) override
        {
            (void)stats;
            return false;
        }

        esp_err_t FlashInit() override
        {
            ++flashInitCalls;
            return (flashInitCalls == 1) ? flashInitResult : ESP_OK;
        }

        esp_err_t FlashErase() override
        {
            ++flashEraseCalls;
            return flashEraseResult;
        }

        esp_err_t Open(EReadWriteMode mode) override
        {
            lastMode = mode;
            return openResult;
        }

        esp_err_t EraseKey(std::string_view) override
        {
            ++eraseKeyCalls;
            return ESP_OK;
        }

        esp_err_t EraseNamespace() override
        {
            ++eraseNamespaceCalls;
            return ESP_OK;
        }

        esp_err_t Close() override
        {
            ++closeCalls;
            return ESP_OK;
        }

        esp_err_t CommitAndClose() override
        {
            ++commitAndCloseCalls;
            return ESP_OK;
        }

        esp_err_t ReadStringWhileInReadOnlyMode(
            std::string_view,
            std::string&) override
        {
            ++readStringCalls;
            return readResult;
        }

        esp_err_t WriteStringWhileInReadWriteMode(
            std::string_view,
            std::string_view) override
        {
            ++writeStringCalls;
            return writeResult;
        }

        esp_err_t ReadUint8WhileInReadOnlyMode(
            std::string_view,
            uint8_t&) override
        {
            ++readUint8Calls;
            return readResult;
        }

        esp_err_t WriteUint8WhileInReadWriteMode(
            std::string_view,
            uint8_t) override
        {
            ++writeUint8Calls;
            return writeResult;
        }

        esp_err_t ReadUint16WhileInReadOnlyMode(
            std::string_view,
            uint16_t&) override
        {
            ++readUint16Calls;
            return readResult;
        }

        esp_err_t WriteUint16WhileInReadWriteMode(
            std::string_view,
            uint16_t) override
        {
            ++writeUint16Calls;
            return writeResult;
        }

        esp_err_t ReadUint32WhileInReadOnlyMode(
            std::string_view,
            uint32_t&) override
        {
            ++readUint32Calls;
            return readResult;
        }

        esp_err_t WriteUint32WhileInReadWriteMode(
            std::string_view,
            uint32_t) override
        {
            ++writeUint32Calls;
            return writeResult;
        }

        esp_err_t ReadBlobWhileInReadOnlyMode(
            std::string_view,
            uint8_t*,
            size_t&) override
        {
            ++readBlobCalls;
            return readResult;
        }

        esp_err_t WriteBlobWhileInReadWriteMode(
            std::string_view,
            const uint8_t*,
            size_t) override
        {
            ++writeBlobCalls;
            return writeResult;
        }

        esp_err_t openResult = ESP_OK;
        esp_err_t readResult = ESP_OK;
        esp_err_t writeResult = ESP_OK;
        esp_err_t flashInitResult = ESP_OK;
        esp_err_t flashEraseResult = ESP_OK;
        int flashInitCalls = 0;
        int flashEraseCalls = 0;
        EReadWriteMode lastMode = EReadWriteMode::ReadOnly;
        int readStringCalls = 0;
        int writeStringCalls = 0;
        int readUint8Calls = 0;
        int writeUint8Calls = 0;
        int readUint16Calls = 0;
        int writeUint16Calls = 0;
        int readUint32Calls = 0;
        int writeUint32Calls = 0;
        int readBlobCalls = 0;
        int writeBlobCalls = 0;
        int eraseKeyCalls = 0;
        int eraseNamespaceCalls = 0;
        int closeCalls = 0;
        int commitAndCloseCalls = 0;
    };

    TEST(NvsService, WrappersReturnOpenErrorWithoutReadingOrWriting)
    {
        ut::MockAssert assertMock;
        FakeNvs nvs(assertMock);
        nvs.openResult = ESP_FAIL;

        std::string stringValue;
        uint8_t uint8Value = 0;
        uint16_t uint16Value = 0;
        uint32_t uint32Value = 0;
        uint8_t blob[4] = {};
        size_t blobLength = sizeof(blob);

        CHECK_EQ(nvs.ReadString("key", stringValue), ESP_FAIL);
        CHECK_EQ(nvs.WriteString("key", "value"), ESP_FAIL);
        CHECK_EQ(nvs.ReadUint8("key", uint8Value), ESP_FAIL);
        CHECK_EQ(nvs.WriteUint8("key", 1), ESP_FAIL);
        CHECK_EQ(nvs.ReadUint16("key", uint16Value), ESP_FAIL);
        CHECK_EQ(nvs.WriteUint16("key", 1), ESP_FAIL);
        CHECK_EQ(nvs.ReadUint32("key", uint32Value), ESP_FAIL);
        CHECK_EQ(nvs.WriteUint32("key", 1), ESP_FAIL);
        CHECK_EQ(nvs.ReadBlob("key", blob, blobLength), ESP_FAIL);
        CHECK_EQ(nvs.WriteBlob("key", blob, sizeof(blob)), ESP_FAIL);

        CHECK_EQ(nvs.readStringCalls, 0);
        CHECK_EQ(nvs.writeStringCalls, 0);
        CHECK_EQ(nvs.readUint8Calls, 0);
        CHECK_EQ(nvs.writeUint8Calls, 0);
        CHECK_EQ(nvs.readUint16Calls, 0);
        CHECK_EQ(nvs.writeUint16Calls, 0);
        CHECK_EQ(nvs.readUint32Calls, 0);
        CHECK_EQ(nvs.writeUint32Calls, 0);
        CHECK_EQ(nvs.readBlobCalls, 0);
        CHECK_EQ(nvs.writeBlobCalls, 0);
    }

    TEST(NvsService, InitializeErasesFlashAndRetriesAfterRecoverableError)
    {
        ut::MockAssert assertMock;
        FakeNvs nvs(assertMock);
        nvs.flashInitResult = ESP_ERR_NVS_NO_FREE_PAGES;
        nvs.flashEraseResult = ESP_OK;

        CHECK_EQ(nvs.Initialize(), ESP_OK);
        CHECK_EQ(nvs.flashInitCalls, 2);
        CHECK_EQ(nvs.flashEraseCalls, 1);
    }

    TEST(NvsService, StringWrappersReturnReadAndWriteErrors)
    {
        ut::MockAssert assertMock;
        FakeNvs nvs(assertMock);
        nvs.readResult = ESP_FAIL;
        nvs.writeResult = ESP_FAIL;
        std::string stringValue;

        CHECK_EQ(nvs.ReadString("key", stringValue), ESP_FAIL);
        CHECK_EQ(nvs.WriteString("key", "value"), ESP_FAIL);
        CHECK_EQ(nvs.readStringCalls, 1);
        CHECK_EQ(nvs.writeStringCalls, 1);
    }

    TEST(NvsService, Uint8WrappersReturnReadAndWriteErrors)
    {
        ut::MockAssert assertMock;
        FakeNvs nvs(assertMock);
        nvs.readResult = ESP_FAIL;
        nvs.writeResult = ESP_FAIL;
        uint8_t uint8Value = 0;

        CHECK_EQ(nvs.ReadUint8("key", uint8Value), ESP_FAIL);
        CHECK_EQ(nvs.WriteUint8("key", 1), ESP_FAIL);
        CHECK_EQ(nvs.readUint8Calls, 1);
        CHECK_EQ(nvs.writeUint8Calls, 1);
    }

    TEST(NvsService, Uint16WrappersReturnReadAndWriteErrors)
    {
        ut::MockAssert assertMock;
        FakeNvs nvs(assertMock);
        nvs.readResult = ESP_FAIL;
        nvs.writeResult = ESP_FAIL;
        uint16_t uint16Value = 0;

        CHECK_EQ(nvs.ReadUint16("key", uint16Value), ESP_FAIL);
        CHECK_EQ(nvs.WriteUint16("key", 1), ESP_FAIL);
        CHECK_EQ(nvs.readUint16Calls, 1);
        CHECK_EQ(nvs.writeUint16Calls, 1);
    }

    TEST(NvsService, Uint32WrappersReturnReadAndWriteErrors)
    {
        ut::MockAssert assertMock;
        FakeNvs nvs(assertMock);
        nvs.readResult = ESP_FAIL;
        nvs.writeResult = ESP_FAIL;
        uint32_t uint32Value = 0;

        CHECK_EQ(nvs.ReadUint32("key", uint32Value), ESP_FAIL);
        CHECK_EQ(nvs.WriteUint32("key", 1), ESP_FAIL);
        CHECK_EQ(nvs.readUint32Calls, 1);
        CHECK_EQ(nvs.writeUint32Calls, 1);
    }

    TEST(NvsService, BlobWrappersReturnReadAndWriteErrors)
    {
        ut::MockAssert assertMock;
        FakeNvs nvs(assertMock);
        nvs.readResult = ESP_FAIL;
        nvs.writeResult = ESP_FAIL;
        std::array<uint8_t, 4> blob{};
        size_t blobLength = blob.size();

        CHECK_EQ(nvs.ReadBlob("key", blob.data(), blobLength), ESP_FAIL);
        CHECK_EQ(nvs.WriteBlob("key", blob.data(), blob.size()), ESP_FAIL);
        CHECK_EQ(nvs.readBlobCalls, 1);
        CHECK_EQ(nvs.writeBlobCalls, 1);
    }
}

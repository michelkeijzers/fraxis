// @file Nvs_Test.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/NvsService/NvsService.hpp"
#include "../../../../main/M80_Services/NvsService/INvsService.hpp"
#include "../../../../main/M80_Services/NvsService/HostNvsService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <filesystem>
#include <vector>

namespace M80::NvsTests
{
    class TestableNvs : public M80::NvsService::NvsService {
    public:
        explicit TestableNvs(M90::Assert::IAssert& assertion)
            : M80::NvsService::NvsService(assertion)
        {}

        bool GetStats(M80::NvsService::NvsStats &) override { return false; }

        // Expose the protected enum for unit testing
        using ReadWriteMode = M80::NvsService::NvsService::EReadWriteMode;

        // Expose protected methods for unit testing
        using M80::NvsService::NvsService::GetReadWriteMode;
        using M80::NvsService::NvsService::SetReadWriteMode;
        using M80::NvsService::NvsService::SetPartition;
        using M80::NvsService::NvsService::SetNamespace;
        using M80::NvsService::NvsService::GetPartition;
        using M80::NvsService::NvsService::GetNamespace;
        using M80::NvsService::NvsService::GoingFromReadOnlyToReadWrite;

        // Implement pure virtual methods from NvsService (stubs for testing)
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
            SetReadWriteMode(mode);
            return ESP_OK;
        }

        esp_err_t EraseKey(std::string_view) override
        {
            value.clear();
            return ESP_OK;
        }

        esp_err_t EraseNamespace() override
        {
            return ESP_OK;
        }

        esp_err_t Close() override
        {
            return ESP_OK;
        }

        esp_err_t CommitAndClose() override { return ESP_OK; }

        // Add stubs for any other pure virtual methods your NvsService class defines:
        // Read/Write worker stubs...
        esp_err_t ReadStringWhileInReadOnlyMode(std::string_view, std::string& result) override
        {
            result = value;
            return ESP_OK;
        }

        esp_err_t WriteStringWhileInReadWriteMode(std::string_view, std::string_view newValue) override
        {
            value = newValue;
            return ESP_OK;
        }

        esp_err_t ReadUint8WhileInReadOnlyMode(std::string_view, uint8_t& result) override
        {
            result = uint8Value;
            return ESP_OK;
        }

        esp_err_t WriteUint8WhileInReadWriteMode(std::string_view, uint8_t newValue) override
        {
            uint8Value = newValue;
            return ESP_OK;
        }

        esp_err_t ReadUint16WhileInReadOnlyMode(std::string_view, uint16_t& result) override
        {
            result = uint16Value;
            return ESP_OK;
        }

        esp_err_t WriteUint16WhileInReadWriteMode(std::string_view, uint16_t newValue) override
        {
            uint16Value = newValue;
            return ESP_OK;
        }

        esp_err_t ReadUint32WhileInReadOnlyMode(std::string_view, uint32_t& result) override
        {
            result = uint32Value;
            return ESP_OK;
        }

        esp_err_t WriteUint32WhileInReadWriteMode(std::string_view, uint32_t newValue) override
        {
            uint32Value = newValue;
            return ESP_OK;
        }

        esp_err_t ReadBlobWhileInReadOnlyMode(std::string_view, uint8_t* result, size_t& length) override
        {
            if (length < blob.size())
            {
                length = blob.size();
                return ESP_ERR_NVS_INVALID_LENGTH;
            }
            std::copy(blob.begin(), blob.end(), result);
            length = blob.size();
            return ESP_OK;
        }

        esp_err_t WriteBlobWhileInReadWriteMode(std::string_view, const uint8_t* data, size_t length) override
        {
            blob.assign(data, data + length);
            return ESP_OK;
        }

        EReadWriteMode lastMode = EReadWriteMode::ReadOnly;
        esp_err_t flashInitResult = ESP_OK;
        esp_err_t flashEraseResult = ESP_OK;
        size_t flashInitCalls = 0;
        size_t flashEraseCalls = 0;
        uint8_t uint8Value = 0;
        uint16_t uint16Value = 0;
        uint32_t uint32Value = 0;
        std::vector<uint8_t> blob;
        std::string value;
    };

    class NvsTest : public ::testing::Test {
    protected:
        M90::UnitTests::TestAssert assertion;
        TestableNvs nvs{ assertion };
        M80::NvsService::INvsService& service = nvs;
    };

    class TestHostNvs : public M80::NvsService::HostNvsService
    {
    public:
        using M80::NvsService::HostNvsService::HostNvsService;
        using M80::NvsService::HostNvsService::FlashErase;
    };

    // Test initial default state
    TEST_F(NvsTest, InitialState) {
        EXPECT_EQ(nvs.GetReadWriteMode(), TestableNvs::ReadWriteMode::ReadOnly);
        EXPECT_TRUE(nvs.GetPartition().empty());
        EXPECT_TRUE(nvs.GetNamespace().empty());
    }

    // Test partition getters and setters
    TEST_F(NvsTest, SetAndGetPartition) {
        std::string_view testPartition = "storage_partition";
        nvs.SetPartition(testPartition);
        EXPECT_EQ(nvs.GetPartition(), testPartition);
    }

    // Test namespace getters and setters
    TEST_F(NvsTest, SetAndGetNamespace) {
        std::string_view testNamespace = "settings";
        nvs.SetNamespace(testNamespace);
        EXPECT_EQ(nvs.GetNamespace(), testNamespace);
    }

    // Test read/write mode getters and setters
    TEST_F(NvsTest, SetAndGetReadWriteMode) {
        nvs.SetReadWriteMode(TestableNvs::ReadWriteMode::ReadWrite);
        EXPECT_EQ(nvs.GetReadWriteMode(), TestableNvs::ReadWriteMode::ReadWrite);

        nvs.SetReadWriteMode(TestableNvs::ReadWriteMode::ReadOnly);
        EXPECT_EQ(nvs.GetReadWriteMode(), TestableNvs::ReadWriteMode::ReadOnly);
    }

    // Test transition check: GoingFromReadOnlyToReadWrite
    TEST_F(NvsTest, GoingFromReadOnlyToReadWriteTransition) {
        EXPECT_EQ(nvs.GetReadWriteMode(), TestableNvs::ReadWriteMode::ReadOnly);
        EXPECT_TRUE(nvs.GoingFromReadOnlyToReadWrite(TestableNvs::ReadWriteMode::ReadWrite));
        EXPECT_FALSE(nvs.GoingFromReadOnlyToReadWrite(TestableNvs::ReadWriteMode::ReadOnly));

        nvs.SetReadWriteMode(TestableNvs::ReadWriteMode::ReadWrite);
        EXPECT_FALSE(nvs.GoingFromReadOnlyToReadWrite(TestableNvs::ReadWriteMode::ReadWrite));
        EXPECT_FALSE(nvs.GoingFromReadOnlyToReadWrite(TestableNvs::ReadWriteMode::ReadOnly));
    }

    TEST_F(NvsTest, ReadsAndWritesThroughInterface)
    {
        service.SetPartition("partition");
        service.SetNamespace("settings");
        EXPECT_EQ(service.WriteString("key", "value"), ESP_OK);
        EXPECT_EQ(nvs.lastMode, TestableNvs::ReadWriteMode::ReadWrite);

        std::string result;
        EXPECT_EQ(service.ReadString("key", result), ESP_OK);
        EXPECT_EQ(result, "value");
        EXPECT_EQ(nvs.lastMode, TestableNvs::ReadWriteMode::ReadOnly);
    }

    TEST_F(NvsTest, ErasesFlashAfterRecoverableInitializationErrors)
    {
        nvs.flashInitResult = ESP_ERR_NVS_NO_FREE_PAGES;
        EXPECT_EQ(service.Initialize(), ESP_OK);
        EXPECT_EQ(nvs.flashEraseCalls, 1U);
        EXPECT_EQ(nvs.flashInitCalls, 2U);
    }

    TEST_F(NvsTest, ErasesFlashAfterNewVersionError)
    {
        nvs.flashInitResult = ESP_ERR_NVS_NEW_VERSION_FOUND;
        EXPECT_EQ(service.Initialize(), ESP_OK);
        EXPECT_EQ(nvs.flashEraseCalls, 1U);
        EXPECT_EQ(nvs.flashInitCalls, 2U);
    }

    TEST_F(NvsTest, DoesNotEraseFlashForOtherInitializationErrors)
    {
        nvs.flashInitResult = ESP_FAIL;
        EXPECT_EQ(service.Initialize(), ESP_FAIL);
        EXPECT_EQ(nvs.flashEraseCalls, 0U);
        EXPECT_EQ(nvs.flashInitCalls, 1U);
    }

    TEST_F(NvsTest, PropagatesFlashEraseFailureWithoutSecondInit)
    {
        nvs.flashInitResult = ESP_ERR_NVS_NO_FREE_PAGES;
        nvs.flashEraseResult = ESP_FAIL;
        EXPECT_EQ(service.Initialize(), ESP_FAIL);
        EXPECT_EQ(nvs.flashEraseCalls, 1U);
        EXPECT_EQ(nvs.flashInitCalls, 1U);
    }

    TEST_F(NvsTest, InitializesWithoutEraseWhenFlashIsValid)
    {
        EXPECT_EQ(service.Initialize(), ESP_OK);
        EXPECT_EQ(nvs.flashEraseCalls, 0U);
        EXPECT_EQ(nvs.flashInitCalls, 1U);
    }

    TEST_F(NvsTest, ReadsAndWritesEveryNumericAndBlobTypeThroughInterface)
    {
        EXPECT_EQ(service.WriteUint8("u8", 0xA5), ESP_OK);
        EXPECT_EQ(nvs.lastMode, TestableNvs::ReadWriteMode::ReadWrite);
        EXPECT_EQ(service.WriteUint16("u16", 0x1234), ESP_OK);
        EXPECT_EQ(service.WriteUint32("u32", 0x12345678), ESP_OK);

        uint8_t value8 = 0;
        uint16_t value16 = 0;
        uint32_t value32 = 0;
        EXPECT_EQ(service.ReadUint8("u8", value8), ESP_OK);
        EXPECT_EQ(value8, 0xA5);
        EXPECT_EQ(service.ReadUint16("u16", value16), ESP_OK);
        EXPECT_EQ(value16, 0x1234);
        EXPECT_EQ(service.ReadUint32("u32", value32), ESP_OK);
        EXPECT_EQ(value32, 0x12345678U);
        EXPECT_EQ(nvs.lastMode, TestableNvs::ReadWriteMode::ReadOnly);

        const std::array<uint8_t, 3> written{ 1, 2, 3 };
        EXPECT_EQ(service.WriteBlob("blob", written.data(), written.size()), ESP_OK);
        std::array<uint8_t, 3> read{};
        size_t length = read.size();
        EXPECT_EQ(service.ReadBlob("blob", read.data(), length), ESP_OK);
        EXPECT_EQ(read, written);
        EXPECT_EQ(length, written.size());
        EXPECT_EQ(nvs.lastMode, TestableNvs::ReadWriteMode::ReadOnly);
    }

    TEST_F(NvsTest, BlobReadReportsInvalidLengthAndUpdatesRequiredLength)
    {
        const std::array<uint8_t, 4> written{ 1, 2, 3, 4 };
        EXPECT_EQ(service.WriteBlob("blob", written.data(), written.size()), ESP_OK);

        std::array<uint8_t, 2> small{};
        size_t length = small.size();
        EXPECT_EQ(service.ReadBlob("blob", small.data(), length), ESP_ERR_NVS_INVALID_LENGTH);
        EXPECT_EQ(length, written.size());
        EXPECT_EQ(nvs.lastMode, TestableNvs::ReadWriteMode::ReadOnly);

        std::array<uint8_t, 4> full{};
        length = full.size();
        EXPECT_EQ(service.ReadBlob("blob", full.data(), length), ESP_OK);
        EXPECT_EQ(full, written);
        EXPECT_EQ(length, written.size());
        EXPECT_EQ(nvs.lastMode, TestableNvs::ReadWriteMode::ReadOnly);
    }

    TEST_F(NvsTest, EraseAndLifecycleOperationsSucceedThroughInterface)
    {
        EXPECT_EQ(service.WriteString("key", "value"), ESP_OK);
        EXPECT_EQ(service.EraseKey("key"), ESP_OK);
        EXPECT_TRUE(nvs.value.empty());
        EXPECT_EQ(service.EraseNamespace(), ESP_OK);
        EXPECT_EQ(service.Close(), ESP_OK);
        EXPECT_EQ(service.CommitAndClose(), ESP_OK);
    }

    TEST(HostNvsTest, PersistsTypedValuesAndReportsBlobLengthErrors)
    {
        M90::UnitTests::TestAssert assertion;
        TestHostNvs implementation{ assertion };
        M80::NvsService::INvsService& nvs = implementation;
        const std::string partition = "UnitTests";
        const std::string nameSpace = "case_" + std::to_string(
            std::chrono::steady_clock::now().time_since_epoch().count());
        nvs.SetPartition(partition);
        nvs.SetNamespace(nameSpace);

        ASSERT_EQ(nvs.Initialize(), ESP_OK);
        ASSERT_EQ(nvs.WriteString("text", "value"), ESP_OK);
        ASSERT_EQ(nvs.WriteUint8("u8", 0xA5), ESP_OK);
        ASSERT_EQ(nvs.WriteUint16("u16", 0x1234), ESP_OK);
        ASSERT_EQ(nvs.WriteUint32("u32", 0x12345678), ESP_OK);
        const std::array<uint8_t, 4> expectedBlob{ 1, 2, 0x80, 0xFF };
        ASSERT_EQ(nvs.WriteBlob("blob", expectedBlob.data(), expectedBlob.size()), ESP_OK);

        std::string text;
        uint8_t value8 = 0;
        uint16_t value16 = 0;
        uint32_t value32 = 0;
        EXPECT_EQ(nvs.ReadString("text", text), ESP_OK);
        EXPECT_EQ(text, "value");
        ASSERT_EQ(nvs.WriteString("text", "overwritten"), ESP_OK);
        EXPECT_EQ(nvs.ReadString("text", text), ESP_OK);
        EXPECT_EQ(text, "overwritten");
        EXPECT_EQ(nvs.ReadString("missing", text), ESP_ERR_NVS_NOT_FOUND);
        EXPECT_TRUE(text.empty());
        EXPECT_EQ(nvs.ReadUint8("missingNumeric", value8), ESP_ERR_NVS_NOT_FOUND);
        EXPECT_EQ(nvs.ReadUint16("missingNumeric", value16), ESP_ERR_NVS_NOT_FOUND);
        EXPECT_EQ(nvs.ReadUint32("missingNumeric", value32), ESP_ERR_NVS_NOT_FOUND);
        ASSERT_EQ(nvs.WriteString("empty", ""), ESP_OK);
        EXPECT_EQ(nvs.ReadString("empty", text), ESP_OK);
        EXPECT_TRUE(text.empty());
        EXPECT_EQ(nvs.ReadUint8("u8", value8), ESP_OK);
        EXPECT_EQ(value8, 0xA5);
        EXPECT_EQ(nvs.ReadUint16("u16", value16), ESP_OK);
        EXPECT_EQ(value16, 0x1234);
        EXPECT_EQ(nvs.ReadUint32("u32", value32), ESP_OK);
        EXPECT_EQ(value32, 0x12345678U);

        std::array<uint8_t, 2> tooSmall{};
        size_t length = tooSmall.size();
        EXPECT_EQ(nvs.ReadBlob("blob", tooSmall.data(), length), ESP_ERR_NVS_INVALID_LENGTH);
        EXPECT_EQ(length, expectedBlob.size());
        std::array<uint8_t, 4> readBlob{};
        length = readBlob.size();
        EXPECT_EQ(nvs.ReadBlob("blob", readBlob.data(), length), ESP_OK);
        EXPECT_EQ(readBlob, expectedBlob);
        length = 1;
        EXPECT_EQ(nvs.ReadBlob("missing", readBlob.data(), length), ESP_ERR_NVS_NOT_FOUND);
        EXPECT_EQ(length, 0U);

        ASSERT_EQ(nvs.WriteBlob("short", expectedBlob.data(), 2), ESP_OK);
        EXPECT_EQ(nvs.ReadUint32("short", value32), ESP_FAIL);
        ASSERT_EQ(nvs.WriteBlob("short", expectedBlob.data(), 1), ESP_OK);
        EXPECT_EQ(nvs.ReadUint16("short", value16), ESP_FAIL);
        ASSERT_EQ(nvs.WriteBlob("short", expectedBlob.data(), 0), ESP_OK);
        EXPECT_EQ(nvs.ReadUint8("short", value8), ESP_FAIL);

        const auto blockedPath = std::filesystem::path("Storage") / partition / nameSpace / "blocked";
        ASSERT_TRUE(std::filesystem::create_directory(blockedPath));
        EXPECT_EQ(nvs.WriteBlob("blocked", expectedBlob.data(), expectedBlob.size()), ESP_FAIL);

        EXPECT_EQ(nvs.EraseKey("blob"), ESP_OK);
        EXPECT_EQ(nvs.EraseKey("blob"), ESP_FAIL);
        EXPECT_EQ(nvs.EraseNamespace(), ESP_OK);
        EXPECT_EQ(implementation.FlashErase(), ESP_OK);
        EXPECT_EQ(nvs.Close(), ESP_OK);
        EXPECT_EQ(nvs.CommitAndClose(), ESP_OK);
        std::error_code error;
        std::filesystem::remove(std::filesystem::path("Storage") / partition, error);
    }

    TEST(HostNvsTest, UsesConfiguredBasePath)
    {
        M90::UnitTests::TestAssert assertion;
        TestHostNvs implementation{ assertion };
        M80::NvsService::INvsService& nvs = implementation;
        const std::filesystem::path basePath =
            std::filesystem::temp_directory_path() /
            ("fraxis_host_nvs_" + std::to_string(
                std::chrono::steady_clock::now().time_since_epoch().count()));
        implementation.SetBasePath(basePath);
        nvs.SetPartition("partition");
        nvs.SetNamespace("settings");

        ASSERT_EQ(nvs.Initialize(), ESP_OK);
        ASSERT_EQ(nvs.WriteString("key", "value"), ESP_OK);
        EXPECT_TRUE(std::filesystem::exists(
            basePath / "partition" / "settings" / "key"));
        EXPECT_EQ(nvs.EraseNamespace(), ESP_OK);
        EXPECT_FALSE(std::filesystem::exists(basePath / "partition" / "settings"));
        std::error_code error;
        std::filesystem::remove_all(basePath, error);
    }
}

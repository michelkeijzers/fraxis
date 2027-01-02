// @file EspNvsServiceTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M80_Services/NvsService/EspNvsService.hpp"
#include "nvs.h"
#include "nvs_flash.h"
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace
{
    struct OpenCall
    {
        std::string partition;
        std::string nameSpace;
        nvs_open_mode_t mode;
    };

    struct HandleInfo
    {
        std::string partition;
        std::string nameSpace;
        nvs_open_mode_t mode;
    };

    struct Entry
    {
        std::vector<uint8_t> bytes;
    };

    struct FakeNvsState
    {
        using KeyData = std::map<std::string, Entry>;
        using NamespaceData = std::map<std::string, KeyData>;
        using PartitionData = std::map<std::string, NamespaceData>;

        void Reset()
        {
            *this = FakeNvsState();
        }

        void SetString(
            const std::string& partition,
            const std::string& nameSpace,
            const std::string& key,
            const std::string& value)
        {
            data[partition][nameSpace][key].bytes.assign(
                value.begin(), value.end());
        }

        Entry* Find(
            const HandleInfo& handle,
            const char* key)
        {
            const auto partitionIt = data.find(handle.partition);
            if (partitionIt == data.end())
            {
                return nullptr;
            }
            const auto namespaceIt = partitionIt->second.find(handle.nameSpace);
            if (namespaceIt == partitionIt->second.end())
            {
                return nullptr;
            }
            const auto keyIt = namespaceIt->second.find(key);
            if (keyIt == namespaceIt->second.end())
            {
                return nullptr;
            }
            return &keyIt->second;
        }

        const HandleInfo* GetHandle(
            nvs_handle_t handle) const
        {
            const auto it = handles.find(handle);
            return (it == handles.end()) ? nullptr : &it->second;
        }

        PartitionData data;
        std::map<nvs_handle_t, HandleInfo> handles;
        std::vector<OpenCall> openCalls;
        uint32_t nextHandle = 1;
        esp_err_t nextOpenError = ESP_OK;
        esp_err_t nextCommitError = ESP_OK;
        esp_err_t nextWriteError = ESP_OK;
        esp_err_t nextReadError = ESP_OK;
        esp_err_t nvsStatsError = ESP_OK;
        nvs_stats_t nvsStats{};
        std::string statsPartition;
        int closeCalls = 0;
        int commitCalls = 0;
        int getStrNullBufferCalls = 0;
        int statsCalls = 0;
        int getStrBufferCalls = 0;
        int setStrCalls = 0;
    };

    FakeNvsState& Fake()
    {
        static FakeNvsState state;
        return state;
    }

    esp_err_t WriteBytes(
        nvs_handle_t handle,
        const char* key,
        const void* value,
        size_t length)
    {
        const HandleInfo* info = Fake().GetHandle(handle);
        if (info == nullptr)
        {
            return ESP_ERR_NVS_INVALID_HANDLE;
        }
        if (info->mode != NVS_READWRITE)
        {
            return ESP_ERR_NVS_READ_ONLY;
        }
        if (Fake().nextWriteError != ESP_OK)
        {
            return Fake().nextWriteError;
        }
        const uint8_t* bytes = static_cast<const uint8_t*>(value);
        Fake().data[info->partition][info->nameSpace][key].bytes.assign(
            bytes, bytes + length);
        return ESP_OK;
    }

    esp_err_t ReadBytes(
        nvs_handle_t handle,
        const char* key,
        void* value,
        size_t expectedLength)
    {
        const HandleInfo* info = Fake().GetHandle(handle);
        if (info == nullptr)
        {
            return ESP_ERR_NVS_INVALID_HANDLE;
        }
        if (Fake().nextReadError != ESP_OK)
        {
            return Fake().nextReadError;
        }
        const Entry* entry = Fake().Find(*info, key);
        if (entry == nullptr)
        {
            return ESP_ERR_NVS_NOT_FOUND;
        }
        if (entry->bytes.size() != expectedLength)
        {
            return ESP_ERR_NVS_INVALID_LENGTH;
        }
        std::memcpy(value, entry->bytes.data(), expectedLength);
        return ESP_OK;
    }
}

esp_err_t nvs_flash_init()
{
    return ESP_OK;
}

esp_err_t nvs_flash_erase()
{
    return ESP_OK;
}

esp_err_t nvs_open_from_partition(
    const char* part_name,
    const char* namespace_name,
    nvs_open_mode_t open_mode,
    nvs_handle_t* out_handle)
{
    Fake().openCalls.push_back(
        { part_name, namespace_name, open_mode });
    if (Fake().nextOpenError != ESP_OK)
    {
        return Fake().nextOpenError;
    }
    if (std::strcmp(part_name, "nvs") != 0)
    {
        return ESP_ERR_NVS_PART_NOT_FOUND;
    }
    if (out_handle == nullptr)
    {
        return ESP_ERR_INVALID_ARG;
    }

    const nvs_handle_t handle = Fake().nextHandle++;
    Fake().handles[handle] = { part_name, namespace_name, open_mode };
    *out_handle = handle;
    return ESP_OK;
}

esp_err_t nvs_set_str(
    nvs_handle_t handle,
    const char* key,
    const char* value)
{
    ++Fake().setStrCalls;
    return WriteBytes(handle, key, value, std::strlen(value));
}

esp_err_t nvs_get_str(
    nvs_handle_t handle,
    const char* key,
    char* out_value,
    size_t* length)
{
    const HandleInfo* info = Fake().GetHandle(handle);
    if (info == nullptr)
    {
        return ESP_ERR_NVS_INVALID_HANDLE;
    }
    const Entry* entry = Fake().Find(*info, key);
    if (entry == nullptr)
    {
        return ESP_ERR_NVS_NOT_FOUND;
    }

    const size_t required = entry->bytes.size() + 1;
    if (out_value == nullptr)
    {
        ++Fake().getStrNullBufferCalls;
        if (length != nullptr)
        {
            *length = required;
        }
        return ESP_OK;
    }

    ++Fake().getStrBufferCalls;
    if ((length == nullptr) || (*length < required))
    {
        if (length != nullptr)
        {
            *length = required;
        }
        return ESP_ERR_NVS_INVALID_LENGTH;
    }

    if (!entry->bytes.empty())
    {
        std::memcpy(out_value, entry->bytes.data(), entry->bytes.size());
    }
    out_value[entry->bytes.size()] = '\0';
    *length = required;
    return ESP_OK;
}

esp_err_t nvs_set_u8(nvs_handle_t handle, const char* key, uint8_t value)
{
    return WriteBytes(handle, key, &value, sizeof(value));
}

esp_err_t nvs_get_u8(nvs_handle_t handle, const char* key, uint8_t* out_value)
{
    return ReadBytes(handle, key, out_value, sizeof(*out_value));
}

esp_err_t nvs_set_u16(nvs_handle_t handle, const char* key, uint16_t value)
{
    return WriteBytes(handle, key, &value, sizeof(value));
}

esp_err_t nvs_get_u16(nvs_handle_t handle, const char* key, uint16_t* out_value)
{
    return ReadBytes(handle, key, out_value, sizeof(*out_value));
}

esp_err_t nvs_set_u32(nvs_handle_t handle, const char* key, uint32_t value)
{
    return WriteBytes(handle, key, &value, sizeof(value));
}

esp_err_t nvs_get_u32(nvs_handle_t handle, const char* key, uint32_t* out_value)
{
    return ReadBytes(handle, key, out_value, sizeof(*out_value));
}

esp_err_t nvs_set_blob(
    nvs_handle_t handle,
    const char* key,
    const void* value,
    size_t length)
{
    return WriteBytes(handle, key, value, length);
}

esp_err_t nvs_get_blob(
    nvs_handle_t handle,
    const char* key,
    void* out_value,
    size_t* length)
{
    const HandleInfo* info = Fake().GetHandle(handle);
    if (info == nullptr)
    {
        return ESP_ERR_NVS_INVALID_HANDLE;
    }
    const Entry* entry = Fake().Find(*info, key);
    if (entry == nullptr)
    {
        return ESP_ERR_NVS_NOT_FOUND;
    }
    if ((length == nullptr) || (out_value == nullptr))
    {
        return ESP_ERR_INVALID_ARG;
    }
    if (*length < entry->bytes.size())
    {
        *length = entry->bytes.size();
        return ESP_ERR_NVS_INVALID_LENGTH;
    }
    std::memcpy(out_value, entry->bytes.data(), entry->bytes.size());
    *length = entry->bytes.size();
    return ESP_OK;
}

esp_err_t nvs_erase_key(nvs_handle_t handle, const char* key)
{
    const HandleInfo* info = Fake().GetHandle(handle);
    if (info == nullptr)
    {
        return ESP_ERR_NVS_INVALID_HANDLE;
    }
    if (info->mode != NVS_READWRITE)
    {
        return ESP_ERR_NVS_READ_ONLY;
    }
    Fake().data[info->partition][info->nameSpace].erase(key);
    return ESP_OK;
}

esp_err_t nvs_erase_all(nvs_handle_t handle)
{
    const HandleInfo* info = Fake().GetHandle(handle);
    if (info == nullptr)
    {
        return ESP_ERR_NVS_INVALID_HANDLE;
    }
    if (info->mode != NVS_READWRITE)
    {
        return ESP_ERR_NVS_READ_ONLY;
    }
    Fake().data[info->partition][info->nameSpace].clear();
    return ESP_OK;
}

esp_err_t nvs_commit(nvs_handle_t handle)
{
    if (Fake().GetHandle(handle) == nullptr)
    {
        return ESP_ERR_NVS_INVALID_HANDLE;
    }
    ++Fake().commitCalls;
    return Fake().nextCommitError;
}

void nvs_close(nvs_handle_t handle)
{
    if (Fake().handles.erase(handle) != 0)
    {
        ++Fake().closeCalls;
    }
}

esp_err_t nvs_get_stats(const char *part_name, nvs_stats_t *nvs_stats)
{
    ++Fake().statsCalls;
    Fake().statsPartition = (part_name == nullptr) ? "" : part_name;
    if (Fake().nvsStatsError != ESP_OK)
    {
        return Fake().nvsStatsError;
    }
    if (nvs_stats == nullptr)
    {
        return ESP_FAIL;
    }
    *nvs_stats = Fake().nvsStats;
    return ESP_OK;
}

namespace
{
    using Mode = nvs_open_mode_t;

    constexpr size_t USED_ENTRIES = 12U;
    constexpr size_t FREE_ENTRIES = 34U;
    constexpr size_t TOTAL_ENTRIES = 46U;
    constexpr size_t AVAILABLE_ENTRIES = 46U;
    constexpr size_t NAMESPACE_COUNT = 1U;
    constexpr uint32_t INITIAL_USED_ENTRIES = 1U;
    constexpr uint32_t INITIAL_FREE_ENTRIES = 2U;
    constexpr uint32_t INITIAL_TOTAL_ENTRIES = 3U;

    TEST(EspNvsService, UsesNvsPartitionAndReadOnlyModeForReads)
    {
        Fake().Reset();
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService& api = service;
        api.SetNamespace("settings");

        uint8_t value = 0;
        CHECK_EQ(api.ReadUint8("missing", value), ESP_ERR_NVS_NOT_FOUND);

        CHECK_EQ(Fake().openCalls.size(), 1U);
        CHECK(Fake().openCalls[0].partition == "nvs");
        CHECK(Fake().openCalls[0].nameSpace == "settings");
        CHECK_EQ(Fake().openCalls[0].mode, NVS_READONLY);
        CHECK_EQ(Fake().handles.size(), 1U);
    }

    TEST(EspNvsService, UsesReadWriteModeAndClosesOldHandleOnModeChange)
    {
        Fake().Reset();
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService& api = service;
        api.SetNamespace("settings");

        CHECK_EQ(api.WriteUint8("first", 42), ESP_OK);
        CHECK_EQ(Fake().openCalls.size(), 1U);
        CHECK_EQ(Fake().openCalls[0].mode, NVS_READWRITE);
        CHECK_EQ(Fake().closeCalls, 0);

        // Same mode reuses the open handle.
        CHECK_EQ(api.WriteUint8("second", 43), ESP_OK);
        CHECK_EQ(Fake().openCalls.size(), 1U);
        CHECK_EQ(Fake().closeCalls, 0);

        // A read closes the read/write handle and opens a read-only handle.
        uint8_t value = 0;
        CHECK_EQ(api.ReadUint8("first", value), ESP_OK);
        CHECK_EQ(value, 42);
        CHECK_EQ(Fake().openCalls.size(), 2U);
        CHECK_EQ(Fake().openCalls[1].mode, NVS_READONLY);
        CHECK_EQ(Fake().closeCalls, 1);

        // Same mode reuses the read-only handle.
        CHECK_EQ(api.ReadUint8("first", value), ESP_OK);
        CHECK_EQ(Fake().openCalls.size(), 2U);
        CHECK_EQ(Fake().closeCalls, 1);

        // Writing again closes the read-only handle and opens read/write.
        CHECK_EQ(api.WriteUint8("third", 44), ESP_OK);
        CHECK_EQ(Fake().openCalls.size(), 3U);
        CHECK_EQ(Fake().openCalls[2].mode, NVS_READWRITE);
        CHECK_EQ(Fake().closeCalls, 2);
    }

    TEST(EspNvsService, OpenFailureLeavesNoHandleAndCanBeRetried)
    {
        Fake().Reset();
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService& api = service;
        api.SetNamespace("settings");
        Fake().nextOpenError = ESP_ERR_NVS_PART_NOT_FOUND;

        CHECK_EQ(api.WriteUint8("key", 1), ESP_ERR_NVS_PART_NOT_FOUND);
        CHECK_EQ(Fake().handles.size(), 0U);

        Fake().nextOpenError = ESP_OK;
        CHECK_EQ(api.WriteUint8("key", 1), ESP_OK);
        CHECK_EQ(Fake().handles.size(), 1U);
    }

    TEST(EspNvsService, CommitAndCloseCommitsThenClosesAnOpenHandle)
    {
        Fake().Reset();
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService& api = service;
        api.SetNamespace("settings");

        CHECK_EQ(api.WriteUint8("key", 1), ESP_OK);
        CHECK_EQ(api.CommitAndClose(), ESP_OK);
        CHECK_EQ(Fake().commitCalls, 1);
        CHECK_EQ(Fake().closeCalls, 1);
        CHECK_EQ(Fake().handles.size(), 0U);

        // A closed service must not commit.
        CHECK_EQ(api.CommitAndClose(), ESP_FAIL);
        CHECK_EQ(Fake().commitCalls, 1);
        CHECK_EQ(Fake().closeCalls, 1);
    }

    TEST(EspNvsService, CommitAndCloseClosesHandleWhenCommitFails)
    {
        Fake().Reset();
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService& api = service;
        api.SetNamespace("settings");

        CHECK_EQ(api.WriteUint8("key", 1), ESP_OK);
        Fake().nextCommitError = ESP_FAIL;
        CHECK_EQ(api.CommitAndClose(), ESP_FAIL);
        CHECK_EQ(Fake().commitCalls, 1);
        CHECK_EQ(Fake().closeCalls, 1);
        CHECK_EQ(Fake().handles.size(), 0U);
    }

    TEST(EspNvsService, ReadStringQueriesLengthThenReadsValue)
    {
        Fake().Reset();
        Fake().SetString("nvs", "settings", "greeting", "hello");
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService& api = service;
        api.SetNamespace("settings");

        std::string value = "old";
        CHECK_EQ(api.ReadString("greeting", value), ESP_OK);
        CHECK(value == "hello");
        CHECK_EQ(Fake().getStrNullBufferCalls, 1);
        CHECK_EQ(Fake().getStrBufferCalls, 1);
        CHECK_EQ(Fake().openCalls.size(), 1U);
        CHECK_EQ(Fake().openCalls[0].mode, NVS_READONLY);
    }

    TEST(EspNvsService, ReadStringHandlesEmptyAndMissingValues)
    {
        Fake().Reset();
        Fake().SetString("nvs", "settings", "empty", "");
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService& api = service;
        api.SetNamespace("settings");

        std::string value = "old";
        CHECK_EQ(api.ReadString("empty", value), ESP_OK);
        CHECK(value.empty());
        CHECK_EQ(Fake().getStrNullBufferCalls, 1);
        CHECK_EQ(Fake().getStrBufferCalls, 1);

        value = "old";
        CHECK_EQ(api.ReadString("missing", value), ESP_ERR_NVS_NOT_FOUND);
        CHECK(value.empty());
        CHECK_EQ(Fake().getStrNullBufferCalls, 1);
        CHECK_EQ(Fake().getStrBufferCalls, 1);
    }

    TEST(EspNvsService, WriteThenReadStringClosesWriteHandle)
    {
        Fake().Reset();
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService& api = service;
        api.SetNamespace("settings");

        CHECK_EQ(api.WriteString("name", "fraxis"), ESP_OK);
        CHECK_EQ(Fake().openCalls.size(), 1U);
        CHECK_EQ(Fake().openCalls[0].mode, NVS_READWRITE);

        std::string value;
        CHECK_EQ(api.ReadString("name", value), ESP_OK);
        CHECK(value == "fraxis");
        CHECK_EQ(Fake().openCalls.size(), 2U);
        CHECK_EQ(Fake().openCalls[1].mode, NVS_READONLY);
        CHECK_EQ(Fake().closeCalls, 1);
    }

    TEST(EspNvsService, EraseKeyReturnsOpenError)
    {
        Fake().Reset();
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService& api = service;
        api.SetNamespace("settings");
        Fake().nextOpenError = ESP_ERR_NVS_PART_NOT_FOUND;

        CHECK_EQ(api.EraseKey("key"), ESP_ERR_NVS_PART_NOT_FOUND);
        CHECK_EQ(Fake().handles.size(), 0U);
    }

    TEST(EspNvsService, GetStatsReturnsCountsForPartition)
    {
        Fake().Reset();
        Fake().nvsStats =
            nvs_stats_t{USED_ENTRIES, FREE_ENTRIES, AVAILABLE_ENTRIES,
                        TOTAL_ENTRIES, NAMESPACE_COUNT};
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService &api = service;

        M80::NvsService::NvsStats stats{};
        CHECK(api.GetStats(stats));
        CHECK_EQ(stats.usedEntries, USED_ENTRIES);
        CHECK_EQ(stats.freeEntries, FREE_ENTRIES);
        CHECK_EQ(stats.totalEntries, TOTAL_ENTRIES);
        CHECK_EQ(Fake().statsCalls, 1);
        CHECK(Fake().statsPartition == "nvs");
    }

    TEST(EspNvsService, GetStatsReturnsFalseWhenNvsFails)
    {
        Fake().Reset();
        Fake().nvsStatsError = ESP_FAIL;
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService &api = service;

        M80::NvsService::NvsStats stats{
            INITIAL_USED_ENTRIES, INITIAL_FREE_ENTRIES, INITIAL_TOTAL_ENTRIES};
        CHECK(!api.GetStats(stats));
        CHECK_EQ(stats.usedEntries, INITIAL_USED_ENTRIES);
        CHECK_EQ(stats.freeEntries, INITIAL_FREE_ENTRIES);
        CHECK_EQ(stats.totalEntries, INITIAL_TOTAL_ENTRIES);
    }

    TEST(EspNvsService, WriteAndReadFailuresAreReturned)
    {
        Fake().Reset();
        ut::MockAssert assertMock;
        M80::NvsService::EspNvsService service(assertMock);
        M80::NvsService::INvsService &api = service;
        api.SetNamespace("settings");

        Fake().nextWriteError = ESP_FAIL;
        CHECK_EQ(api.WriteUint8("key", 1), ESP_FAIL);

        Fake().nextWriteError = ESP_OK;
        CHECK_EQ(api.WriteUint8("key", 1), ESP_OK);

        uint8_t value = 0;
        Fake().nextReadError = ESP_FAIL;
        CHECK_EQ(api.ReadUint8("key", value), ESP_FAIL);

        Fake().nextReadError = ESP_OK;
        CHECK_EQ(api.ReadUint8("key", value), ESP_OK);
        CHECK_EQ(value, 1);
    }
}

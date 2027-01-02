// @file nvs.h
// Minimal ESP-IDF NVS API stand-in for host tests.
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "esp_err.h"
#include <cstddef>
#include <cstdint>

using nvs_handle_t = uint32_t;

struct nvs_stats_t
{
    size_t used_entries;
    size_t free_entries;
    size_t available_entries;
    size_t total_entries;
    size_t namespace_count;
};

enum nvs_open_mode_t
{
    NVS_READONLY = 0,
    NVS_READWRITE = 1
};

esp_err_t nvs_open_from_partition(
    const char* part_name,
    const char* namespace_name,
    nvs_open_mode_t open_mode,
    nvs_handle_t* out_handle);

esp_err_t nvs_set_str(
    nvs_handle_t handle,
    const char* key,
    const char* value);

esp_err_t nvs_get_str(
    nvs_handle_t handle,
    const char* key,
    char* out_value,
    size_t* length);

esp_err_t nvs_set_u8(
    nvs_handle_t handle,
    const char* key,
    uint8_t value);

esp_err_t nvs_get_u8(
    nvs_handle_t handle,
    const char* key,
    uint8_t* out_value);

esp_err_t nvs_set_u16(
    nvs_handle_t handle,
    const char* key,
    uint16_t value);

esp_err_t nvs_get_u16(
    nvs_handle_t handle,
    const char* key,
    uint16_t* out_value);

esp_err_t nvs_set_u32(
    nvs_handle_t handle,
    const char* key,
    uint32_t value);

esp_err_t nvs_get_u32(
    nvs_handle_t handle,
    const char* key,
    uint32_t* out_value);

esp_err_t nvs_set_blob(
    nvs_handle_t handle,
    const char* key,
    const void* value,
    size_t length);

esp_err_t nvs_get_blob(
    nvs_handle_t handle,
    const char* key,
    void* out_value,
    size_t* length);

esp_err_t nvs_erase_key(
    nvs_handle_t handle,
    const char* key);

esp_err_t nvs_erase_all(
    nvs_handle_t handle);

esp_err_t nvs_commit(
    nvs_handle_t handle);

esp_err_t nvs_get_stats(const char *part_name, nvs_stats_t *nvs_stats);

void nvs_close(
    nvs_handle_t handle);

// @file esp_err.h
// Minimal ESP-IDF error code stand-in for host tests.
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

using esp_err_t = int;

inline constexpr esp_err_t ESP_OK = 0;
inline constexpr esp_err_t ESP_FAIL = -1;
inline constexpr esp_err_t ESP_ERR_INVALID_ARG = 0x102;
inline constexpr esp_err_t ESP_ERR_NVS_PART_NOT_FOUND = 0x1100;
inline constexpr esp_err_t ESP_ERR_NVS_NOT_FOUND = 0x1102;
inline constexpr esp_err_t ESP_ERR_NVS_INVALID_HANDLE = 0x1103;
inline constexpr esp_err_t ESP_ERR_NVS_READ_ONLY = 0x1104;
inline constexpr esp_err_t ESP_ERR_NVS_INVALID_LENGTH = 0x110C;
inline constexpr esp_err_t ESP_ERR_NVS_NO_FREE_PAGES = 0x110D;
inline constexpr esp_err_t ESP_ERR_NVS_NEW_VERSION_FOUND = 0x1110;

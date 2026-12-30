// @file nvs_flash.h
// Minimal ESP-IDF NVS flash API stand-in for host tests.
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "esp_err.h"

esp_err_t nvs_flash_init();
esp_err_t nvs_flash_erase();

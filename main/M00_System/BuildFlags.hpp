// @file BuildFlags.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

// Build flags to disable optional hardware drivers and retries.
// Use these flags for a bare-board boot test, or to bring up one module at a
// time. All tasks still start and send watchdog heartbeats when a driver is
// disabled.
//
// Set a flag to 1 to disable the item, or to 0 to keep it enabled.
// Each FRAXIS_DISABLE_* flag defaults to FRAXIS_BARE_BOARD_BOOT.
//
// Examples:
//   idf.py -DFRAXIS_BARE_BOARD_BOOT=ON build
//   idf.py -DFRAXIS_BARE_BOARD_BOOT=ON -DFRAXIS_DISABLE_LCD2004=OFF build

#ifndef FRAXIS_BARE_BOARD_BOOT
#define FRAXIS_BARE_BOARD_BOOT 0
#endif

#ifndef FRAXIS_DISABLE_LCD2004
#define FRAXIS_DISABLE_LCD2004 FRAXIS_BARE_BOARD_BOOT
#endif

#ifndef FRAXIS_DISABLE_MCP23017
#define FRAXIS_DISABLE_MCP23017 FRAXIS_BARE_BOARD_BOOT
#endif

#ifndef FRAXIS_DISABLE_DS3231
#define FRAXIS_DISABLE_DS3231 FRAXIS_BARE_BOARD_BOOT
#endif

#ifndef FRAXIS_DISABLE_LED_STRIPS
#define FRAXIS_DISABLE_LED_STRIPS FRAXIS_BARE_BOARD_BOOT
#endif

#ifndef FRAXIS_DISABLE_TM1637
#define FRAXIS_DISABLE_TM1637 FRAXIS_BARE_BOARD_BOOT
#endif

#ifndef FRAXIS_DISABLE_PASSIVE_BUZZER
#define FRAXIS_DISABLE_PASSIVE_BUZZER FRAXIS_BARE_BOARD_BOOT
#endif

#ifndef FRAXIS_DISABLE_MICRO_SD_CARD
#define FRAXIS_DISABLE_MICRO_SD_CARD FRAXIS_BARE_BOARD_BOOT
#endif

#ifndef FRAXIS_DISABLE_HARDWARE_RETRIES
#define FRAXIS_DISABLE_HARDWARE_RETRIES FRAXIS_BARE_BOARD_BOOT
#endif

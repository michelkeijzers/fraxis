// @file DeviceSettings.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "DeviceConstants.hpp"

#ifdef ESP_PLATFORM
#include "hal/spi_types.h"
#endif // ESP_PLATFORM

#include <cstdint>

/// @brief Device settings for ESP S3 Sub System.
/// TO DO LATER: Use good values for pin numbers.
class DeviceSettings
{
public:
    // NVS
    // Enable all log levels by default 
    static constexpr uint32_t LOG_LEVELS_DEFAULT                = 0xFFFFFFFF;

    static constexpr uint8_t  NVS_VERSION                       =   1;
    // TM1637 brightness levels: 0-7
    static constexpr uint8_t  NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT =   7; 
    static constexpr uint8_t  NVS_LED_STRIPS_BRIGHTNESS_DEFAULT = 100; // Percentage (0-100)

    // UART
    static constexpr uint32_t UART_BAUD_RATE       = 921600; // bps
    static constexpr uint16_t UART_RX_BUFFER_SIZE  = 4096;   // bytes
    static constexpr uint16_t UART_TX_BUFFER_SIZE  = 4096;   // bytes

    // Pin numbers
    static constexpr uint8_t  PIN_WS2812_DATA                =  18;
    static constexpr uint8_t  PIN_I2S_BCLK                   =  19;
    static constexpr uint8_t  PIN_I2S_WS                     =  20;
    static constexpr uint8_t  PIN_I2S_DIN                    =  21;
    static constexpr uint8_t  PIN_I2S_DOUT                   =  22;
    static constexpr uint8_t  PIN_PASSIVE_BUZZER             =  23;

    #ifdef ESP_PLATFORM
        static constexpr uint8_t  I2S_PORT              = 0; // I2S_NUM_0;
    #else
        static constexpr uint8_t  I2S_PORT              = 0;
    #endif
    static constexpr uint32_t I2S_SAMPLE_RATE       = 16000;
    static constexpr uint16_t I2S_BITS_PER_SAMPLE   = 16;
    static constexpr uint8_t  I2S_CHANNELS          = 1;

    // LED strips
    static constexpr uint16_t MAX_LED_STRIPS_CURRENT_CONSUMPTION_IN_MA  = 5000; // mA

    // SPI
#ifdef ESP_PLATFORM
    static constexpr uint8_t  SPI_HOST = SPI2_HOST;
#else
    static constexpr uint8_t  SPI_HOST = 1;
#endif

    static constexpr uint8_t SPI_PORT = SPI_HOST;
    static constexpr uint8_t SPI_MOSI_PIN = 11;
    static constexpr uint8_t SPI_MISO_PIN = 13;
    static constexpr uint8_t SPI_SCLK_PIN = 12;
    static constexpr uint32_t SPI_FREQUENCY = DeviceConstants::SPI_DEFAULT_FREQUENCY;
};

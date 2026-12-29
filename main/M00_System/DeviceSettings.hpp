// @file DeviceSettings.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "DeviceConstants.hpp"

#ifdef ESP_PLATFORM
#include "driver/i2c.h"
#include "hal/spi_types.h"
#endif // ESP_PLATFORM

#include <cstdint>

/// @brief Device settings for ESP S3.
/// TO DO LATER: Use good values for pin numbers.
namespace M00
{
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

        static constexpr uint8_t  PIN_I2C_SDA                    =   8;
        static constexpr uint8_t  PIN_I2C_SCL                    =   3;
        static constexpr uint8_t  PIN_MCP23017_INTERRUPT         =  42;
        static constexpr uint8_t  PIN_TM1637_CENTRAL_PANEL_CLOCK =   9;
        static constexpr uint8_t  PIN_TM1637_PLAYER_1_CLOCK      =  17;
        static constexpr uint8_t  PIN_TM1637_PLAYER_2_CLOCK      =  46;
        static constexpr uint8_t  PIN_TM1637_CENTRAL_PANEL_DATA  =  15;
        static constexpr uint8_t  PIN_TM1637_PLAYER_1_DATA       =   6;
        static constexpr uint8_t  PIN_TM1637_PLAYER_2_DATA       =   7;
        static constexpr uint8_t  PIN_WS2812_DATA_CENTRAL_PANEL  =  38;
        static constexpr uint8_t  PIN_WS2812_DATA_PLAYER_1       =  21;
        static constexpr uint8_t  PIN_WS2812_DATA_PLAYER_2       =  14;
        static constexpr uint8_t  PIN_PASSIVE_BUZZER             =   4;

        // I2C

        #ifdef ESP_PLATFORM
            static constexpr uint8_t  I2C_PORT             = I2C_NUM_0;
        #else
            static constexpr uint8_t  I2C_PORT             = 0;
        #endif

        static constexpr uint32_t I2C_FREQUENCY        = 
            DeviceConstants::I2C_FREQUENCY_STANDARD_MODE;
        static constexpr uint8_t  I2C_ADDRESS_MCP23017 = 0x20;
        static constexpr uint8_t  I2C_ADDRESS_DS3231   = 0x68;
        static constexpr uint8_t  I2C_ADDRESS_LCD2004  = 0x27;

        // TM1637 

        static constexpr uint8_t  TM1637_PLAYERS_NUMBER_OF_DIGITS       = 6;
        static constexpr uint8_t  TM1637_CENTRAL_PANEL_NUMBER_OF_DIGITS = 4;

        // MCP23017 items

        static constexpr uint8_t  MCP23017_NUMBER_OF_JOYSTICKS = 2;
        static constexpr uint8_t  MCP23017_NUMBER_OF_LEDS      = 5;

        // MCP23017 ports and pins

        static constexpr uint8_t  MCP23017_BIT_PLAYER_1_JOYSTICK_UP         =   8;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN       =   9;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT       =  11;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT      =  14;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON     =  10;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_1_LED                 =   4;

        static constexpr uint8_t  MCP23017_BIT_PLAYER_2_JOYSTICK_UP         =  12;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN       =   2;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT       =   1;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT      =   0;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON     =  15;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_2_LED                 =   3;

        static constexpr uint8_t  MCP23017_BIT_SYSTEM_BUTTON                =   7;
        static constexpr uint8_t  MCP23017_BIT_PAUSE_LED                    =   6;
        static constexpr uint8_t  MCP23017_BIT_SELECT_LED                   =   5;
        static constexpr uint8_t  MCP23017_BIT_SETUP_LED                    =  13;

        // LED strips and matrices

        static constexpr uint16_t MAX_LED_STRIPS_CURRENT_CONSUMPTION_IN_MA  = 5000; // mA
        static constexpr uint8_t  LED_MATRIX_SIZE = 16;
        static constexpr uint16_t NUMBER_OF_LEDS_PER_LED_MATRIX =
            LED_MATRIX_SIZE * LED_MATRIX_SIZE;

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
        static constexpr uint8_t SPI_CS_PIN = 10;
        static constexpr uint32_t SPI_FREQUENCY = DeviceConstants::SPI_DEFAULT_FREQUENCY;

        // I2S
        
        static constexpr uint8_t  PIN_I2S_BCLK                   =  16;
        static constexpr uint8_t  PIN_I2S_WS                     =   0;
        static constexpr uint8_t  PIN_I2S_DIN                    =  39;
        static constexpr uint8_t  PIN_I2S_DOUT                   =  18;

        #ifdef ESP_PLATFORM
            static constexpr uint8_t  I2S_PORT              = 0; // I2S_NUM_0;
        #else
            static constexpr uint8_t  I2S_PORT              = 0;
        #endif

        static constexpr uint32_t I2S_SAMPLE_RATE       = 16000;
        static constexpr uint16_t I2S_BITS_PER_SAMPLE   = 16;
        static constexpr uint8_t  I2S_CHANNELS          = 1;
    };
}

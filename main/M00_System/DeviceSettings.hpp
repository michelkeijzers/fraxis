// @file DeviceSettings.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "DeviceConstants.hpp"
#include "../M30_Messages/Types.hpp"

#ifdef ESP_PLATFORM
#include "driver/i2c.h"
#include "driver/uart.h"
#include "hal/spi_types.h"
#endif // ESP_PLATFORM

#include <array>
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
        static constexpr uint8_t  NVS_BUZZER_VOLUME_DEFAULT = 50; // PWM duty cycle percentage (0-50)
        static constexpr uint8_t  NVS_SOUND_ENABLED_DEFAULT = 1; // 0 = off, 1 = on
        static constexpr uint8_t  NVS_LCD_BACKLIGHT_DEFAULT = 1; // 0 = off, 1 = on

        // UART

        // Only the Sub ESP link uses pins on the core board (edge pads J49/J48).
        // UART0 goes to the dev board USB-UART bridge (PC link).
#ifdef ESP_PLATFORM
        static constexpr uint8_t  UART_PC_PORT  = UART_NUM_0;
        static constexpr uint8_t  UART_SUB_PORT = UART_NUM_1;
#else
        static constexpr uint8_t  UART_PC_PORT  = 0;
        static constexpr uint8_t  UART_SUB_PORT = 1;
#endif

        static constexpr uint8_t  PIN_UART_PC_TX  = 43;
        static constexpr uint8_t  PIN_UART_PC_RX  = 44;
        static constexpr uint8_t  PIN_UART_SUB_TX = 47;
        static constexpr uint8_t  PIN_UART_SUB_RX = 48;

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
        static constexpr uint8_t  PIN_LED_STRIP_DATA_CP          =  38; // 5x72 strips, LED_STRIP_DATA_CP_3V3
        static constexpr uint8_t  PIN_LED_STRIP_DATA_P1          =  21; // 16x16 matrix player 1, LED_STRIP_DATA_P1_3V3
        static constexpr uint8_t  PIN_LED_STRIP_DATA_P2          =  14; // 16x16 matrix player 2, LED_STRIP_DATA_P2_3V3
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

        // Only these pins are safe for inputs. GPA7 (bit 15) and GPB7 (bit 7)
        // are output only on the MCP23017.
        static constexpr uint16_t MCP23017_SAFE_INPUT_MASK = 0x7F7F;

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
        static constexpr uint8_t  MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON     =  13;
        static constexpr uint8_t  MCP23017_BIT_PLAYER_2_LED                 =   3;

        static constexpr uint8_t  MCP23017_BIT_SYSTEM_BUTTON                =   6;
        static constexpr uint8_t  MCP23017_BIT_PAUSE_LED                    =   7;
        static constexpr uint8_t  MCP23017_BIT_SELECT_LED                   =   5;
        static constexpr uint8_t  MCP23017_BIT_SETUP_LED                    =  15;

        // LED strips and matrices

        static constexpr uint8_t  LED_PANEL_STRIPS_5X72 =
            static_cast<uint8_t>(M30::Types::ELedPanelId::Strips5x72);
        static constexpr uint8_t  LED_PANEL_MATRIX_PLAYER_1 =
            static_cast<uint8_t>(M30::Types::ELedPanelId::MatrixPlayer1);
        static constexpr uint8_t  LED_PANEL_MATRIX_PLAYER_2 =
            static_cast<uint8_t>(M30::Types::ELedPanelId::MatrixPlayer2);
        static constexpr uint8_t  NUMBER_OF_LED_PANELS =
            static_cast<uint8_t>(M30::Types::ELedPanelId::Last);

        static constexpr uint8_t  LED_MATRIX_SIZE           = 16;
        static constexpr uint16_t LED_MATRIX_NUMBER_OF_LEDS =
            LED_MATRIX_SIZE * LED_MATRIX_SIZE; // 256
        static constexpr uint16_t LED_STRIPS_5X72_NUMBER_OF_LEDS = 5 * 72; // 360

        struct LedPanelSettings
        {
            uint8_t dataPin;
            uint8_t rmtChannel;
            uint16_t numberOfLeds;
            uint16_t maxCurrentConsumptionInMa;
        };

        /// @brief One entry per LED panel (strips and matrices).
        /// @details The rmtChannel is the logical channel index in the RMT service
        /// (0 .. IRmtService::NUMBER_OF_CHANNELS - 1). The order matches the
        /// LED_PANEL_* constants above.
        static constexpr std::array<LedPanelSettings, NUMBER_OF_LED_PANELS>
            LED_PANELS =
        {{
            { PIN_LED_STRIP_DATA_CP, 0, LED_STRIPS_5X72_NUMBER_OF_LEDS, 2000 },
            { PIN_LED_STRIP_DATA_P1, 1, LED_MATRIX_NUMBER_OF_LEDS,      1500 },
            { PIN_LED_STRIP_DATA_P2, 2, LED_MATRIX_NUMBER_OF_LEDS,      1500 }
        }};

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

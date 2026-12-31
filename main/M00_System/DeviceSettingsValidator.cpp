// @file DeviceSettingsValidator.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

// Keep next line before #ifdef ASSERTS_ENABLED (the definition is defined in the .hpp file).
#include "DeviceSettingsValidator.hpp"

#ifdef ASSERTS_ENABLED

#include "DeviceSettings.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include <cstdint>
#include <vector>
#include <list>

#ifdef ESP_PLATFORM
    #include "driver/i2c.h"
#endif // ESP_PLATFORM

namespace M00
{
    DeviceSettingsValidator::DeviceSettingsValidator(
        M90::Assert::IAssert& assert)
    :
        _assert(assert)
    {
        // No functionality required.
    }

    void DeviceSettingsValidator::Validate()
    {
        ValidatePins();
        ValidateI2c();
        ValidateMcp23017();
    }

    void DeviceSettingsValidator::ValidatePins()
    {
        std::list pins = { // uint8_t
            DeviceSettings::PIN_I2C_SDA,
            DeviceSettings::PIN_I2C_SCL,
            DeviceSettings::PIN_MCP23017_INTERRUPT,
            DeviceSettings::PIN_TM1637_CENTRAL_PANEL_CLOCK,
            DeviceSettings::PIN_TM1637_PLAYER_1_CLOCK,
            DeviceSettings::PIN_TM1637_PLAYER_2_CLOCK,
            DeviceSettings::PIN_TM1637_CENTRAL_PANEL_DATA,
            DeviceSettings::PIN_TM1637_PLAYER_1_DATA,
            DeviceSettings::PIN_TM1637_PLAYER_2_DATA,
            DeviceSettings::PIN_LED_STRIP_DATA_CP,
            DeviceSettings::PIN_LED_STRIP_DATA_P1,
            DeviceSettings::PIN_LED_STRIP_DATA_P2,
            DeviceSettings::PIN_PASSIVE_BUZZER,
            DeviceSettings::SPI_MOSI_PIN,
            DeviceSettings::SPI_MISO_PIN,
            DeviceSettings::SPI_SCLK_PIN,
            DeviceSettings::SPI_CS_PIN,
            DeviceSettings::PIN_I2S_BCLK,
            DeviceSettings::PIN_I2S_WS,
            DeviceSettings::PIN_I2S_DIN,
            DeviceSettings::PIN_I2S_DOUT,
            DeviceSettings::PIN_UART_PC_TX,
            DeviceSettings::PIN_UART_PC_RX,
            DeviceSettings::PIN_UART_SUB_TX,
            DeviceSettings::PIN_UART_SUB_RX
        };

        std::vector<uint8_t> pinsAsVector(pins.begin(), pins.end());
        _assert.AreUnique(
            M30::Types::ETaskId::System, 
            pinsAsVector, 
            "Device settings pins are not unique");

        for (uint8_t pin: pins)
        {
            _assert.IsEsp32Pin(
                M30::Types::ETaskId::System, pin, "Not all device settings pins are ESP32 pins");
        }
    }

    void DeviceSettingsValidator::ValidateI2c()
    {
        #ifdef ESP_PLATFORM
            static_assert(
                (DeviceSettings::I2C_PORT == I2C_NUM_0) || 
                (DeviceSettings::I2C_PORT == I2C_NUM_1), 
                "I2C port is not I2C_NUM_0 or I2C_NUM_1");
        #else
            static_assert(
                (DeviceSettings::I2C_PORT == 0) || 
                (DeviceSettings::I2C_PORT == 1), 
                "I2C port is not 0 or 1");
        #endif // ESP_PLATFORM
    
        static_assert(
            (DeviceSettings::I2C_FREQUENCY == 100'000) || 
            (DeviceSettings::I2C_FREQUENCY == 400'000), 
            "I2C frequency is not 100 or 400 KHz");

        static_assert(
            (DeviceSettings::I2C_ADDRESS_MCP23017 > 0x00) && 
            (DeviceSettings::I2C_ADDRESS_MCP23017 <= 0x7F),
            "MCP23017 I2C address is not between 0x00 and 0x7F");

        static_assert(
            (DeviceSettings::I2C_ADDRESS_LCD2004 > 0x00) && 
            (DeviceSettings::I2C_ADDRESS_LCD2004 <= 0x7F),
            "LCD2004 I2C address is not between 0x00 and 0x7F");

        static_assert(
            (DeviceSettings::I2C_ADDRESS_DS3231 > 0x00) && 
            (DeviceSettings::I2C_ADDRESS_DS3231 <= 0x7F),
            "DS3231 I2C address is not between 0x00 and 0x7F");
    }

    void DeviceSettingsValidator::ValidateMcp23017()
    {
        std::list bits = { // uint8_t
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP,
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN,
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT,
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT,
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON,
            DeviceSettings::MCP23017_BIT_PLAYER_1_LED,

            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP,
            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN,
            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT,
            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT,
            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON,
            DeviceSettings::MCP23017_BIT_PLAYER_2_LED,

            DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON,
            DeviceSettings::MCP23017_BIT_PAUSE_LED,
            DeviceSettings::MCP23017_BIT_SELECT_LED,
            DeviceSettings::MCP23017_BIT_SETUP_LED
        };

        std::list inputBits = { // uint8_t
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP,
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN,
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT,
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT,
            DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON,
            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP,
            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN,
            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT,
            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT,
            DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON,
            DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON
        };

        for (uint8_t bit : inputBits)
        {
            _assert.IsTrue(
                M30::Types::ETaskId::System,
                (DeviceSettings::MCP23017_SAFE_INPUT_MASK & (1u << bit)) != 0u,
                "MCP23017 input bit is not a safe input pin");
        }

        std::vector<uint8_t> bitsAsVector(bits.begin(), bits.end());
        _assert.AreUnique(
            M30::Types::ETaskId::System, 
            bitsAsVector, 
            "MCP23017 Device Settings bits are not unique");

        for (uint8_t bit: bits)
        {
            _assert.IsBetween(
                M30::Types::ETaskId::System, bit, 0, 16, 
                "MCP23017 Device Settings bits are out of range");
        }
    }
}

#endif // ASSERTS_ENABLED

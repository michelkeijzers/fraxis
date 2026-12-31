// @file DeviceSettingsValidatorTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M00_System/DeviceSettings.hpp"
#include "M00_System/DeviceSettingsValidator.hpp"

#include <cstdint>
#include <set>
#include <vector>

namespace
{
    using M00::DeviceSettings;

    std::vector<uint8_t> ExpectedPins()
    {
        return
        {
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
    }

    std::vector<uint8_t> ExpectedMcp23017Bits()
    {
        return
        {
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
    }

    TEST(M00DeviceSettingsValidator, UsesOnlySafeMcp23017InputPins)
    {
        const std::vector<uint8_t> inputBits =
        {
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

        CHECK_EQ(inputBits.size(), 11u);
        for (const uint8_t bit : inputBits)
        {
            CHECK(bit != 7);
            CHECK(bit != 15);
            CHECK(
                (DeviceSettings::MCP23017_SAFE_INPUT_MASK & (1u << bit)) != 0u);
        }

        CHECK_EQ(DeviceSettings::MCP23017_SAFE_INPUT_MASK, 0x7F7Fu);
        CHECK_EQ(DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON, 13u);
        CHECK_EQ(DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON, 6u);
        CHECK_EQ(DeviceSettings::MCP23017_BIT_PAUSE_LED, 7u);
        CHECK_EQ(DeviceSettings::MCP23017_BIT_SETUP_LED, 15u);
    }

    TEST(M00DeviceSettingsValidator, ValidateChecksPinsAndMcp23017Bits)
    {
        ut::MockAssert assertMock;
        M00::DeviceSettingsValidator validator(assertMock);
        const std::vector<uint8_t> expectedPins = ExpectedPins();
        const std::vector<uint8_t> expectedBits = ExpectedMcp23017Bits();

        validator.Validate();

        CHECK_EQ(assertMock.failCalls, 0);
        CHECK_EQ(assertMock.isTrueCalls, 11);
        CHECK_EQ(assertMock.areUniqueCalls, 2);
        CHECK_EQ(assertMock.uniqueSpans.size(), 2u);
        CHECK(assertMock.uniqueSpans[0] == expectedPins);
        CHECK(assertMock.uniqueSpans[1] == expectedBits);
        CHECK_EQ(assertMock.isEsp32PinCalls, 25);
        CHECK(assertMock.pins == expectedPins);
        CHECK_EQ(assertMock.isBetweenCalls, 16);
        CHECK_EQ(assertMock.betweenCalls.size(), 16u);
        for (size_t index = 0; index < expectedBits.size(); ++index)
        {
            CHECK_EQ(assertMock.betweenCalls[index].value, expectedBits[index]);
            CHECK_EQ(assertMock.betweenCalls[index].minValueIncluding, 0u);
            CHECK_EQ(assertMock.betweenCalls[index].maxValueExcluding, 16u);
        }
    }

    TEST(M00DeviceSettingsValidator, DeviceSettingsPinsAndBitsAreUniqueAndInRange)
    {
        const std::vector<uint8_t> pins = ExpectedPins();
        const std::vector<uint8_t> bits = ExpectedMcp23017Bits();

        const std::set<uint8_t> uniquePins(pins.begin(), pins.end());
        const std::set<uint8_t> uniqueBits(bits.begin(), bits.end());

        CHECK_EQ(uniquePins.size(), pins.size());
        CHECK_EQ(uniqueBits.size(), bits.size());
        for (const uint8_t bit : bits)
        {
            CHECK(bit < 16);
        }
    }
}

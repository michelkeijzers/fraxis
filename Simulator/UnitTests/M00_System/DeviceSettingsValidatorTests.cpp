// @file DeviceSettingsValidatorTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <cstdint>
#include <set>
#include <vector>
#include "../../../main/M00_System/DeviceSettings.hpp"
#include "../../../main/M00_System/DeviceSettingsValidator.hpp"
#include "M00TestDoubles.hpp"

namespace M00::DeviceSettingsValidatorTests
{
    namespace
    {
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
    }

    TEST(DeviceSettingsValidatorTest, UsesOnlySafeMcp23017InputPins)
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

        EXPECT_EQ(inputBits.size(), 11U);
        for (const uint8_t bit : inputBits)
        {
            EXPECT_NE(bit, 7);
            EXPECT_NE(bit, 15);
            EXPECT_NE(
                DeviceSettings::MCP23017_SAFE_INPUT_MASK & (1u << bit), 0U);
        }

        EXPECT_EQ(DeviceSettings::MCP23017_SAFE_INPUT_MASK, 0x7F7F);
        EXPECT_EQ(DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON, 13);
        EXPECT_EQ(DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON, 6);
        EXPECT_EQ(DeviceSettings::MCP23017_BIT_PAUSE_LED, 7);
        EXPECT_EQ(DeviceSettings::MCP23017_BIT_SETUP_LED, 15);
    }

    TEST(DeviceSettingsValidatorTest, ValidateChecksPinsAndMcp23017Bits)
    {
        UnitTests::RecordingAssert assertion;
        DeviceSettingsValidator validator(assertion);
        const std::vector<uint8_t> expectedPins = ExpectedPins();
        const std::vector<uint8_t> expectedBits = ExpectedMcp23017Bits();

        validator.Validate();

        EXPECT_EQ(assertion.failCalls, 0);
        EXPECT_EQ(assertion.isTrueCalls, 11);
        EXPECT_EQ(assertion.areUniqueCalls, 2);
        ASSERT_EQ(assertion.uniqueSpans.size(), 2U);
        EXPECT_EQ(assertion.uniqueSpans[0], expectedPins);
        EXPECT_EQ(assertion.uniqueSpans[1], expectedBits);
        EXPECT_EQ(assertion.isEsp32PinCalls, 25);
        EXPECT_EQ(assertion.pins, expectedPins);
        EXPECT_EQ(assertion.isBetweenCalls, 16);
        ASSERT_EQ(assertion.betweenCalls.size(), 16U);
        for (size_t index = 0; index < expectedBits.size(); ++index)
        {
            EXPECT_EQ(assertion.betweenCalls[index].value, expectedBits[index]);
            EXPECT_EQ(assertion.betweenCalls[index].minValueIncluding, 0U);
            EXPECT_EQ(assertion.betweenCalls[index].maxValueExcluding, 16U);
        }
    }

    TEST(DeviceSettingsValidatorTest, PinsAndBitsAreUniqueAndInRange)
    {
        const std::vector<uint8_t> pins = ExpectedPins();
        const std::vector<uint8_t> bits = ExpectedMcp23017Bits();

        const std::set<uint8_t> uniquePins(pins.begin(), pins.end());
        const std::set<uint8_t> uniqueBits(bits.begin(), bits.end());

        EXPECT_EQ(uniquePins.size(), pins.size());
        EXPECT_EQ(uniqueBits.size(), bits.size());
        for (const uint8_t bit : bits)
        {
            EXPECT_LT(bit, 16);
        }
    }
}

// @file I2cTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/I2cService/HostI2cService.hpp"
#include "../../../../main/M80_Services/I2cService/II2cService.hpp"
#include "../../../../main/M00_System/DeviceSettings.hpp"
#include "../../../../main/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017Registers.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M80::I2cTests
{
    TEST(I2cServiceTest, WindowsImplementationIsUsableThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M80::I2cService::HostI2cService implementation{ assertion };
        M80::I2cService::II2cService& i2c = implementation;

        EXPECT_TRUE(i2c.IsValidPort(0));
        EXPECT_TRUE(i2c.IsValidPort(1));
        EXPECT_FALSE(i2c.IsValidPort(2));
        EXPECT_EQ(i2c.ParamConfig(0, 21, 22, 100'000), ESP_OK);
        EXPECT_EQ(i2c.DriverInstall(0), ESP_OK);

        const uint8_t bytes[] = { 0x12, 0x34 };
        EXPECT_EQ(i2c.MasterWriteToDevice(0, 0x55, bytes, sizeof(bytes), 10), ESP_OK);
        EXPECT_EQ(i2c.MasterReadFromDevice(0, 0x55, nullptr, 0, 10), ESP_OK);

        void* command = i2c.CmdLinkCreate();
        ASSERT_NE(command, nullptr);
        EXPECT_EQ(i2c.MasterStart(command), ESP_OK);
        EXPECT_EQ(i2c.MasterWriteDeviceAddress(command, 0x55), ESP_OK);
        EXPECT_EQ(i2c.MasterWriteRegisterAddress(command, M60::I2c::MCP23017_IODIRA), ESP_OK);
        EXPECT_EQ(i2c.MasterWriteByte(command, 0xFF), ESP_OK);
        uint8_t readByte = 0;
        EXPECT_EQ(i2c.MasterReadByte(command, &readByte), ESP_OK);
        EXPECT_EQ(i2c.MasterWrite(command, bytes, sizeof(bytes)), ESP_OK);
        EXPECT_EQ(i2c.MasterRead(command, nullptr, 0), ESP_OK);
        EXPECT_EQ(i2c.MasterStop(command), ESP_OK);
        EXPECT_EQ(i2c.MasterCmdBegin(0, command, 10), ESP_OK);
        i2c.CmdLinkDelete(command);
    }

    TEST(I2cServiceTest, Mcp23017RegistersReturnHighAndLowBytes)
    {
        M90::UnitTests::TestAssert assertion;
        M80::I2cService::HostI2cService implementation{ assertion };
        M80::I2cService::II2cService& i2c = implementation;
        void* command = i2c.CmdLinkCreate();
        ASSERT_NE(command, nullptr);

        implementation.SetMcp23017IntCapReturn(0xA5C3);
        EXPECT_EQ(i2c.MasterStart(command), ESP_OK);
        EXPECT_EQ(i2c.MasterWriteDeviceAddress(
            command, M00::DeviceSettings::I2C_ADDRESS_MCP23017), ESP_OK);

        EXPECT_EQ(i2c.MasterWriteRegisterAddress(
            command, M60::I2c::MCP23017_INTCAPA), ESP_OK);
        uint8_t high = 0;
        EXPECT_EQ(i2c.MasterReadByte(command, &high), ESP_OK);
        EXPECT_EQ(high, 0xA5);

        EXPECT_EQ(i2c.MasterWriteRegisterAddress(
            command, M60::I2c::MCP23017_INTCAPB), ESP_OK);
        uint8_t low = 0;
        EXPECT_EQ(i2c.MasterReadByte(command, &low), ESP_OK);
        EXPECT_EQ(low, 0xC3);

        EXPECT_EQ(i2c.MasterWriteRegisterAddress(
            command, M60::I2c::MCP23017_GPIOA), ESP_OK);
        uint8_t gpioHigh = 0;
        EXPECT_EQ(i2c.MasterReadByte(command, &gpioHigh), ESP_OK);
        EXPECT_EQ(gpioHigh, 0xA5);

        EXPECT_EQ(i2c.MasterWriteRegisterAddress(
            command, M60::I2c::MCP23017_GPIOB), ESP_OK);
        uint8_t gpioLow = 0;
        EXPECT_EQ(i2c.MasterReadByte(command, &gpioLow), ESP_OK);
        EXPECT_EQ(gpioLow, 0xC3);

        EXPECT_EQ(i2c.MasterWriteDeviceAddress(
            command, M00::DeviceSettings::I2C_ADDRESS_DS3231), ESP_OK);
        uint8_t untouched = 0x5A;
        EXPECT_EQ(i2c.MasterReadByte(command, &untouched), ESP_OK);
        EXPECT_EQ(untouched, 0x5A);

        EXPECT_EQ(i2c.MasterStop(command), ESP_OK);
        i2c.CmdLinkDelete(command);
    }

    TEST(I2cServiceTest, WindowsImplementationHandlesLcdAndMcpWriteAddresses)
    {
        M90::UnitTests::TestAssert assertion;
        M80::I2cService::HostI2cService implementation{ assertion };
        M80::I2cService::II2cService& i2c = implementation;

        const uint8_t bytes[] = { 0x01 };
        EXPECT_EQ(i2c.MasterWriteToDevice(
            0, M00::DeviceSettings::I2C_ADDRESS_LCD2004, bytes, sizeof(bytes), 10), ESP_OK);
        EXPECT_EQ(i2c.MasterWriteToDevice(0, 0x55, nullptr, 0, 10), ESP_OK);

        void* command = i2c.CmdLinkCreate();
        ASSERT_NE(command, nullptr);
        EXPECT_EQ(i2c.MasterWriteDeviceAddress(
            command, M00::DeviceSettings::I2C_ADDRESS_MCP23017), ESP_OK);
        EXPECT_EQ(i2c.MasterWriteDeviceAddress(
            command, M00::DeviceSettings::I2C_ADDRESS_LCD2004), ESP_OK);
        EXPECT_EQ(i2c.MasterCmdBegin(0, command, 10), ESP_OK);
        i2c.CmdLinkDelete(command);
    }
}

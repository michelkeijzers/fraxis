// @file I2cTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/I2c/WindowsI2c.hpp"
#include "../../../../main/M80_Services/I2c/II2c.hpp"
#include "../../../../main/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017Registers.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M80::I2cTests
{
    TEST(I2cServiceTest, WindowsImplementationIsUsableThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M80::I2c::WindowsI2c implementation{ assertion };
        M80::I2c::II2c& i2c = implementation;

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
        EXPECT_EQ(i2c.MasterReadByte(command, nullptr), ESP_OK);
        EXPECT_EQ(i2c.MasterWrite(command, bytes, sizeof(bytes)), ESP_OK);
        EXPECT_EQ(i2c.MasterRead(command, nullptr, 0), ESP_OK);
        EXPECT_EQ(i2c.MasterStop(command), ESP_OK);
        EXPECT_EQ(i2c.MasterCmdBegin(0, command, 10), ESP_OK);
        i2c.CmdLinkDelete(command);
    }
}

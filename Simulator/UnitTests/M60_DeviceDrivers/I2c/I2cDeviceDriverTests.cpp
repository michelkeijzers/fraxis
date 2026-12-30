// @file I2cDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "gtest/gtest.h"
#include "../../../../main/M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/I2c/II2cDeviceDriver.hpp"
#include "../../../../main/M80_Services/I2cService/II2cService.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace
{
    class MockI2c : public M80::I2cService::II2cService
    {
    public:
        MockI2c() = default;

        bool IsValidPort(uint8_t port) override
        {
            IsValidPortCallCount++;
            return port == 0 || port == 1;
        }

        esp_err_t ParamConfig(uint8_t port, uint8_t sda_io_num, uint8_t scl_io_num, uint32_t clk_speed) override
        {
            ParamConfigCallCount++;
            LastPort = port;
            LastSda = sda_io_num;
            LastScl = scl_io_num;
            LastFrequency = clk_speed;
            return ParamConfigResult;
        }

        esp_err_t DriverInstall(uint8_t port) override
        {
            DriverInstallCallCount++;
            return DriverInstallResult;
        }

        esp_err_t MasterWriteToDevice(
            uint8_t i2c_num, uint8_t address, const uint8_t* data, size_t size, uint32_t ticks_to_wait) override
        {
            MasterWriteCallCount++;
            return MasterWriteResult;
        }

        esp_err_t MasterReadFromDevice(uint8_t i2c_num, uint8_t address, uint8_t* data, size_t size, uint32_t ticks_to_wait) override
        {
            MasterReadCallCount++;
            return MasterReadResult;
        }

        void* CmdLinkCreate() override
        {
            CmdLinkCreateCallCount++;
            return FakedCmdLink;
        }

        esp_err_t MasterStart(void* cmd_handle) override
        {
            MasterStartCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterWriteDeviceAddress(void* cmd_handle, uint8_t address) override
        {
            MasterWriteDeviceAddressCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterWriteRegisterAddress(void* cmd_handle, uint8_t reg_address) override
        {
            MasterWriteRegisterAddressCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterWriteByte(void* cmd_handle, uint8_t data) override
        {
            MasterWriteByteCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterWrite(void* cmd_handle, const uint8_t* data, size_t data_len) override
        {
            MasterWriteCmdCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterReadByte(void* cmd_handle, uint8_t* data) override
        {
            MasterReadByteCallCount++;
            if (data) {
                *data = 0x55;
            }
            return ESP_OK;
        }

        esp_err_t MasterRead(void* cmd_handle, uint8_t* data, size_t data_len) override
        {
            MasterReadCmdCallCount++;
            if (data && data_len > 0) {
                data[0] = 0xAA;
            }
            return ESP_OK;
        }

        esp_err_t MasterStop(void* cmd_handle) override
        {
            MasterStopCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterCmdBegin(uint8_t i2c_num, void* cmd_handle, uint32_t ticks_to_wait) override
        {
            MasterCmdBeginCallCount++;
            return MasterCmdBeginResult;
        }

        void CmdLinkDelete(void* cmd_handle) override
        {
            CmdLinkDeleteCallCount++;
        }

    public:
        size_t IsValidPortCallCount = 0;
        size_t ParamConfigCallCount = 0;
        size_t DriverInstallCallCount = 0;
        size_t MasterWriteCallCount = 0;
        size_t MasterReadCallCount = 0;
        size_t CmdLinkCreateCallCount = 0;
        size_t MasterStartCallCount = 0;
        size_t MasterWriteDeviceAddressCallCount = 0;
        size_t MasterWriteRegisterAddressCallCount = 0;
        size_t MasterWriteByteCallCount = 0;
        size_t MasterWriteCmdCallCount = 0;
        size_t MasterReadByteCallCount = 0;
        size_t MasterReadCmdCallCount = 0;
        size_t MasterStopCallCount = 0;
        size_t MasterCmdBeginCallCount = 0;
        size_t CmdLinkDeleteCallCount = 0;

        uint8_t LastPort = 0;
        uint8_t LastSda = 0;
        uint8_t LastScl = 0;
        uint32_t LastFrequency = 0;

        esp_err_t ParamConfigResult = ESP_OK;
        esp_err_t DriverInstallResult = ESP_OK;
        esp_err_t MasterWriteResult = ESP_OK;
        esp_err_t MasterReadResult = ESP_OK;
        esp_err_t MasterCmdBeginResult = ESP_OK;
        void* FakedCmdLink = reinterpret_cast<void*>(0x12345678);
    };

    class StandaloneI2cDeviceDriverTest : public ::testing::Test
    {
    protected:
        MockI2c mockI2c;
        M90::UnitTests::TestAssert assertion;
        M60::I2c::I2cDeviceDriver implementation{
            0, 21, 22, 100'000, mockI2c, assertion};
        M60::I2c::II2cDeviceDriver& driver = implementation;
    };
}

namespace M60::I2cTests
{
    TEST_F(StandaloneI2cDeviceDriverTest, InitializesAndDelegatesThroughInterfaces)
    {
        EXPECT_EQ(&driver.GetI2c(), &mockI2c);
        driver.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
        EXPECT_EQ(mockI2c.ParamConfigCallCount, 1U);
        EXPECT_EQ(mockI2c.DriverInstallCallCount, 1U);

        const uint8_t data[] = { 0x01, 0x02 };
        driver.Write(0x38, data, sizeof(data));
        EXPECT_EQ(mockI2c.MasterWriteCallCount, 1U);

        uint8_t buffer[2] = {};
        driver.Read(0x38, buffer, sizeof(buffer));
        EXPECT_EQ(mockI2c.MasterReadCallCount, 1U);

        EXPECT_EQ(driver.ReadRegister(0x38, 0x10), 0x55);
        EXPECT_EQ(mockI2c.CmdLinkCreateCallCount, 1U);
        EXPECT_EQ(mockI2c.CmdLinkDeleteCallCount, 1U);

        driver.WriteRegister(0x38, 0x10, 0xFF);
        EXPECT_EQ(mockI2c.MasterWriteByteCallCount, 1U);
        EXPECT_EQ(mockI2c.CmdLinkDeleteCallCount, 2U);
    }

    TEST_F(StandaloneI2cDeviceDriverTest, ReadsAndWritesMultipleRegisterBytes)
    {
        driver.Initialize();
        uint8_t readBuffer[3] = {};
        driver.ReadRegister(0x20, 0x09, readBuffer, sizeof(readBuffer));
        EXPECT_EQ(readBuffer[0], 0xAA);
        EXPECT_EQ(mockI2c.MasterReadCmdCallCount, 1U);
        EXPECT_EQ(mockI2c.MasterCmdBeginCallCount, 1U);
        EXPECT_EQ(mockI2c.CmdLinkDeleteCallCount, 1U);

        const uint8_t writeBuffer[] = { 0x12, 0x34, 0x56 };
        driver.WriteRegister(0x20, 0x0A, writeBuffer, sizeof(writeBuffer));
        EXPECT_EQ(mockI2c.MasterWriteCmdCallCount, 1U);
        EXPECT_EQ(mockI2c.MasterCmdBeginCallCount, 2U);
        EXPECT_EQ(mockI2c.CmdLinkDeleteCallCount, 2U);
    }

    TEST(I2cDeviceDriverTest, ValidatesPortAndFrequencyThroughAssert)
    {
        M90::UnitTests::TestAssert assertion;
        MockI2c mockI2c;

        M60::I2c::I2cDeviceDriver valid{ 1, 21, 22, 400'000, mockI2c, assertion };
        EXPECT_EQ(mockI2c.IsValidPortCallCount, 1U);
        EXPECT_TRUE(assertion.lastIsTrueCondition);

        M60::I2c::I2cDeviceDriver invalidFrequency{ 1, 21, 22, 200'000, mockI2c, assertion };
        EXPECT_EQ(mockI2c.IsValidPortCallCount, 2U);
        EXPECT_FALSE(assertion.lastIsTrueCondition);
    }
}

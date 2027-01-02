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

        esp_err_t RecoverBus(uint8_t port) override
        {
            RecoverBusCallCount++;
            LastRecoverPort = port;
            return RecoverBusResult;
        }

        esp_err_t MasterWriteToDevice(
            uint8_t i2c_num, uint8_t address, const uint8_t* data, size_t size, uint32_t ticks_to_wait) override
        {
            MasterWriteCallCount++;
            if (MasterWriteFailuresRemaining > 0U)
            {
                --MasterWriteFailuresRemaining;
                return ESP_FAIL;
            }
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
        size_t RecoverBusCallCount = 0;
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
        uint8_t LastRecoverPort = 0;
        uint8_t LastSda = 0;
        uint8_t LastScl = 0;
        uint32_t LastFrequency = 0;

        esp_err_t ParamConfigResult = ESP_OK;
        esp_err_t DriverInstallResult = ESP_OK;
        esp_err_t MasterWriteResult = ESP_OK;
        esp_err_t RecoverBusResult = ESP_OK;
        size_t MasterWriteFailuresRemaining = 0;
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
        EXPECT_TRUE(driver.Initialize());
        EXPECT_TRUE(implementation.IsInitialized());
        EXPECT_EQ(mockI2c.ParamConfigCallCount, 1U);
        EXPECT_EQ(mockI2c.DriverInstallCallCount, 1U);

        const uint8_t data[] = { 0x01, 0x02 };
        EXPECT_TRUE(driver.Write(0x38, data, sizeof(data)));
        EXPECT_EQ(mockI2c.MasterWriteCallCount, 1U);

        uint8_t buffer[2] = {};
        EXPECT_TRUE(driver.Read(0x38, buffer, sizeof(buffer)));
        EXPECT_EQ(mockI2c.MasterReadCallCount, 1U);

        uint8_t registerValue = 0;
        EXPECT_TRUE(driver.ReadRegister(0x38, 0x10, registerValue));
        EXPECT_EQ(registerValue, 0x55);
        EXPECT_EQ(mockI2c.CmdLinkCreateCallCount, 1U);
        EXPECT_EQ(mockI2c.CmdLinkDeleteCallCount, 1U);

        EXPECT_TRUE(driver.WriteRegister(0x38, 0x10, 0xFF));
        EXPECT_EQ(mockI2c.MasterWriteByteCallCount, 1U);
        EXPECT_EQ(mockI2c.CmdLinkDeleteCallCount, 2U);
    }

    TEST_F(StandaloneI2cDeviceDriverTest, ReadsAndWritesMultipleRegisterBytes)
    {
        EXPECT_TRUE(driver.Initialize());
        uint8_t readBuffer[3] = {};
        EXPECT_TRUE(
            driver.ReadRegister(0x20, 0x09, readBuffer, sizeof(readBuffer)));
        EXPECT_EQ(readBuffer[0], 0xAA);
        EXPECT_EQ(mockI2c.MasterReadCmdCallCount, 1U);
        EXPECT_EQ(mockI2c.MasterCmdBeginCallCount, 1U);
        EXPECT_EQ(mockI2c.CmdLinkDeleteCallCount, 1U);

        const uint8_t writeBuffer[] = { 0x12, 0x34, 0x56 };
        EXPECT_TRUE(
            driver.WriteRegister(0x20, 0x0A, writeBuffer, sizeof(writeBuffer)));
        EXPECT_EQ(mockI2c.MasterWriteCmdCallCount, 1U);
        EXPECT_EQ(mockI2c.MasterCmdBeginCallCount, 2U);
        EXPECT_EQ(mockI2c.CmdLinkDeleteCallCount, 2U);
    }

    TEST_F(StandaloneI2cDeviceDriverTest, RetriesThreeTimesThenSucceeds)
    {
        EXPECT_TRUE(driver.Initialize());
        mockI2c.MasterWriteFailuresRemaining = 2;
        const uint8_t data[] = {0x01};

        EXPECT_TRUE(driver.Write(0x38, data, sizeof(data)));
        EXPECT_EQ(mockI2c.MasterWriteCallCount, 3U);
        EXPECT_EQ(mockI2c.RecoverBusCallCount, 0U);
    }

    TEST_F(StandaloneI2cDeviceDriverTest, RecoversBusAfterTimeoutAndLogs)
    {
        M90::UnitTests::TestLog log;
        M60::I2c::I2cDeviceDriver loggedDriver{0,       21,        22,  100'000,
                                               mockI2c, assertion, &log};
        EXPECT_TRUE(loggedDriver.Initialize());
        mockI2c.MasterWriteResult = ESP_ERR_TIMEOUT;
        const uint8_t data[] = {0x01};

        EXPECT_FALSE(loggedDriver.Write(0x38, data, sizeof(data)));
        EXPECT_EQ(mockI2c.MasterWriteCallCount, 3U);
        EXPECT_EQ(mockI2c.RecoverBusCallCount, 1U);
        EXPECT_EQ(mockI2c.LastRecoverPort, 0U);
        EXPECT_EQ(log.lastText, "Failed to write to device");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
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

    TEST_F(StandaloneI2cDeviceDriverTest,
           RecoversBusAfterReadTimeoutAndLogsRecoveryFailure)
    {
        M90::UnitTests::TestLog log;
        M60::I2c::I2cDeviceDriver loggedDriver{0,       21,        22,  100'000,
                                               mockI2c, assertion, &log};
        EXPECT_TRUE(loggedDriver.Initialize());
        mockI2c.MasterReadResult = ESP_ERR_TIMEOUT;
        mockI2c.RecoverBusResult = ESP_FAIL;
        uint8_t buffer[2] = {};

        EXPECT_FALSE(loggedDriver.Read(0x38, buffer, sizeof(buffer)));
        EXPECT_EQ(mockI2c.MasterReadCallCount, 3U);
        EXPECT_EQ(mockI2c.RecoverBusCallCount, 1U);
        EXPECT_EQ(log.lastText, "I2C bus recovery failed");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }

    TEST_F(StandaloneI2cDeviceDriverTest, MissingDeviceDoesNotRecoverBus)
    {
        EXPECT_TRUE(driver.Initialize());
        mockI2c.MasterWriteResult = ESP_FAIL;
        const uint8_t data[] = {0x01};

        EXPECT_FALSE(driver.Write(0x38, data, sizeof(data)));
        EXPECT_EQ(mockI2c.MasterWriteCallCount, 3U);
        EXPECT_EQ(mockI2c.RecoverBusCallCount, 0U);
    }

    TEST_F(StandaloneI2cDeviceDriverTest,
           RegisterFailureDeletesCommandLinkEachAttempt)
    {
        M90::UnitTests::TestLog log;
        M60::I2c::I2cDeviceDriver loggedDriver{0,       21,        22,  100'000,
                                               mockI2c, assertion, &log};
        EXPECT_TRUE(loggedDriver.Initialize());
        mockI2c.MasterCmdBeginResult = ESP_FAIL;
        uint8_t value = 0;

        EXPECT_FALSE(loggedDriver.ReadRegister(0x38, 0x10, value));
        EXPECT_EQ(mockI2c.CmdLinkCreateCallCount, 3U);
        EXPECT_EQ(mockI2c.CmdLinkDeleteCallCount, 3U);
        EXPECT_EQ(mockI2c.RecoverBusCallCount, 0U);
        EXPECT_EQ(log.lastText, "Failed to read register");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }

    TEST_F(StandaloneI2cDeviceDriverTest, NotInitializedTransfersReturnFalse)
    {
        const uint8_t data[] = {0x01};
        uint8_t value = 0;
        uint8_t buffer[2] = {};

        EXPECT_FALSE(driver.Write(0x38, data, sizeof(data)));
        EXPECT_FALSE(driver.Read(0x38, buffer, sizeof(buffer)));
        EXPECT_FALSE(driver.ReadRegister(0x38, 0x10, value));
        EXPECT_FALSE(driver.ReadRegister(0x38, 0x10, buffer, sizeof(buffer)));
        EXPECT_FALSE(driver.WriteRegister(0x38, 0x10, 0xFF));
        EXPECT_FALSE(driver.WriteRegister(0x38, 0x10, data, sizeof(data)));
        EXPECT_EQ(mockI2c.MasterWriteCallCount, 0U);
        EXPECT_EQ(mockI2c.MasterReadCallCount, 0U);
        EXPECT_EQ(mockI2c.CmdLinkCreateCallCount, 0U);
    }
}

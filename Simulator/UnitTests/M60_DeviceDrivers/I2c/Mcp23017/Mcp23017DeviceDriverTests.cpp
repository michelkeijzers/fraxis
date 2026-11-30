// @file I2cDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "gtest/gtest.h"
#include "../../../../../main/M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017InterruptHandler.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017Registers.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/II2cDeviceDriver.hpp"
#include "../../../../../main/M80_Services/I2c/II2c.hpp"
#include "../../../../../main/M80_Services/Gpio/IGpio.hpp"
#include "../../../../../main/M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include <vector>

namespace
{
    // Safe heap-allocated mock command structure to prevent pointer dereference crashes
    struct MockCmdLink
    {
        uint8_t deviceAddress = 0;
        uint8_t registerAddress = 0;
        std::vector<uint8_t> bytes;
    };

    class MockI2c : public M80::I2c::II2c
    {
    public:
        MockI2c() = default;

        bool IsValidPort(uint8_t /*port*/) override
        {
            IsValidPortCallCount++;
            return true;
        }

        esp_err_t ParamConfig(uint8_t port, uint8_t sdaPin, uint8_t sclPin, uint32_t frequency) override
        {
            ConfiguredPort = port;
            SdaPin = sdaPin;
            SclPin = sclPin;
            Frequency = frequency;
            ParamConfigCallCount++;
            return ESP_OK;
        }

        esp_err_t DriverInstall(uint8_t port) override
        {
            InstalledPort = port;
            DriverInstallCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterWriteToDevice(uint8_t port, uint8_t deviceAddress, const uint8_t* data, size_t length, uint32_t timeoutInMs) override
        {
            LastPort = port;
            LastDeviceAddress = deviceAddress;
            LastWrittenData.assign(data, data + length);
            TimeoutMs = timeoutInMs;
            MasterWriteToDeviceCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterReadFromDevice(uint8_t port, uint8_t deviceAddress, uint8_t* data, size_t length, uint32_t timeoutInMs) override
        {
            LastPort = port;
            LastDeviceAddress = deviceAddress;
            TimeoutMs = timeoutInMs;
            if (data != nullptr && length > 0)
            {
                data[0] = MockReadReturnValue;
            }
            MasterReadFromDeviceCallCount++;
            return ESP_OK;
        }

        void* CmdLinkCreate() override
        {
            CmdLinkCreateCallCount++;
            return new MockCmdLink(); // Return a valid heap-allocated object
        }

        void CmdLinkDelete(void* cmd) override
        {
            CmdLinkDeleteCallCount++;
            delete static_cast<MockCmdLink*>(cmd); // Clean up safely
        }

        esp_err_t MasterStart(void* /*cmd*/) override
        {
            MasterStartCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterWriteDeviceAddress(void* cmd, uint8_t deviceAddress) override
        {
            auto* link = static_cast<MockCmdLink*>(cmd);
            if (link != nullptr)
            {
                link->deviceAddress = deviceAddress;
                LastDeviceAddress = deviceAddress;
            }
            MasterWriteDeviceAddressCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterWriteRegisterAddress(void* cmd, uint8_t registerAddress) override
        {
            auto* link = static_cast<MockCmdLink*>(cmd);
            if (link != nullptr)
            {
                link->registerAddress = registerAddress;
                LastRegisterAddress = registerAddress;
            }
            RegisterAddresses.push_back(registerAddress);
            MasterWriteRegisterAddressCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterWriteByte(void* cmd, uint8_t byteToWrite) override
        {
            auto* link = static_cast<MockCmdLink*>(cmd);
            if (link != nullptr)
            {
                link->bytes.push_back(byteToWrite);
                LastWrittenBytes.push_back(byteToWrite);
            }
            MasterWriteByteCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterReadByte(void* /*cmd*/, uint8_t* byteToRead) override
        {
            if (byteToRead != nullptr)
            {
                *byteToRead = MockReadReturnValue;
            }
            MasterReadByteCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterWrite(void* cmd, const uint8_t* data, size_t length) override
        {
            auto* link = static_cast<MockCmdLink*>(cmd);
            if (link != nullptr && data != nullptr)
            {
                link->bytes.insert(link->bytes.end(), data, data + length);
                LastWrittenData.assign(data, data + length);
            }
            MasterWriteCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterRead(void* /*cmd*/, uint8_t* data, size_t length) override
        {
            if (data != nullptr && length > 0)
            {
                data[0] = MockReadReturnValue;
            }
            MasterReadCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterStop(void* /*cmd*/) override
        {
            MasterStopCallCount++;
            return ESP_OK;
        }

        esp_err_t MasterCmdBegin(uint8_t port, void* /*cmd*/, uint32_t timeoutInMs) override
        {
            LastPort = port;
            TimeoutMs = timeoutInMs;
            MasterCmdBeginCallCount++;
            return ESP_OK;
        }

        // Tracking fields
        uint8_t ConfiguredPort = 0;
        uint8_t InstalledPort = 0;
        uint8_t SdaPin = 0;
        uint8_t SclPin = 0;
        uint32_t Frequency = 0;
        uint8_t LastPort = 0;
        uint8_t LastDeviceAddress = 0;
        uint8_t LastRegisterAddress = 0;
        uint32_t TimeoutMs = 0;
        std::vector<uint8_t> LastWrittenData;
        std::vector<uint8_t> LastWrittenBytes;
        std::vector<uint8_t> RegisterAddresses;
        uint8_t MockReadReturnValue = 0xAA;

        size_t IsValidPortCallCount = 0;
        size_t ParamConfigCallCount = 0;
        size_t DriverInstallCallCount = 0;
        size_t MasterWriteToDeviceCallCount = 0;
        size_t MasterReadFromDeviceCallCount = 0;
        size_t CmdLinkCreateCallCount = 0;
        size_t CmdLinkDeleteCallCount = 0;
        size_t MasterStartCallCount = 0;
        size_t MasterWriteDeviceAddressCallCount = 0;
        size_t MasterWriteRegisterAddressCallCount = 0;
        size_t MasterWriteByteCallCount = 0;
        size_t MasterReadByteCallCount = 0;
        size_t MasterWriteCallCount = 0;
        size_t MasterReadCallCount = 0;
        size_t MasterStopCallCount = 0;
        size_t MasterCmdBeginCallCount = 0;
    };

    class TestGpio : public M80::Gpio::IGpio
    {
    public:
        esp_err_t ConfigAsOutput(uint8_t) override { return ESP_OK; }
        esp_err_t ConfigAsInterruptInput(uint8_t) override { ++configInputCalls; return ESP_OK; }
        esp_err_t SetLevel(uint8_t, bool) override { return ESP_OK; }
        esp_err_t InstallIsrService() override { ++installCalls; return ESP_OK; }
        esp_err_t AddMcp23017InterruptHandler(int, void (*)(void*), void*) override
        {
            ++handlerCalls;
            return ESP_OK;
        }
        void DelayUs(uint32_t) override {}
        size_t configInputCalls = 0;
        size_t installCalls = 0;
        size_t handlerCalls = 0;
    };
}

namespace M60::I2c::Tests
{
    class Mcp23017DeviceDriverTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        MockI2c i2c;
        M60::I2c::I2cDeviceDriver i2cDriver{
            0, 21, 22, 100'000, i2c, assertion, stringUtilities };
        TestGpio gpio;
        M50::I2c::Mcp23017DeviceModel model{ assertion, log, stringUtilities };
        M60::I2c::Mcp23017DeviceDriver implementation{
            i2cDriver, false, 0, gpio, assertion, stringUtilities };
        M60::I2c::IMcp23017DeviceDriver& driver = implementation;

        void SetUp() override
        {
            model.SetI2cAddress(0x20);
            model.Initialize();
            i2cDriver.Initialize();
            driver.SetMcp23017DeviceModel(model);
            implementation.SetDeviceModel(model);
        }
    };

    TEST_F(Mcp23017DeviceDriverTest, InitializesAndWritesModelStateThroughInterfaces)
    {
        EXPECT_EQ(&driver.GetMcp23017DeviceModel(), &model);
        EXPECT_EQ(&driver.GetI2cDeviceDriver(), &i2cDriver);
        implementation.Initialize();
        EXPECT_EQ(i2c.MasterWriteCallCount, 2U);
        driver.WriteToDriver();
        EXPECT_EQ(i2c.MasterWriteCallCount, 2U);

        model.SetOutputBit(2, true);
        ASSERT_TRUE(model.IsDirty());
        driver.WriteToDriver();
        EXPECT_EQ(i2c.MasterWriteCallCount, 4U);
        EXPECT_FALSE(model.IsDirty());
    }

    TEST_F(Mcp23017DeviceDriverTest, ReadsInterruptCaptureThroughInterface)
    {
        EXPECT_FALSE(driver.HasInterruptTriggered());
        M60::I2c::Mcp23017InterruptHandler(nullptr);
        EXPECT_TRUE(driver.HasInterruptTriggered());
        EXPECT_EQ(driver.ReadLastInterrupGpioStates(), 0xAAAA);
        EXPECT_FALSE(driver.HasInterruptTriggered());
        EXPECT_EQ(i2c.MasterReadByteCallCount, 2U);
    }

    TEST_F(Mcp23017DeviceDriverTest, InitializesEspAndChipInterruptsWhenEnabled)
    {
        M60::I2c::Mcp23017DeviceDriver interruptDriver{
            i2cDriver, true, 4, gpio, assertion, stringUtilities };
        interruptDriver.SetMcp23017DeviceModel(model);
        interruptDriver.SetDeviceModel(model);

        interruptDriver.Initialize();

        EXPECT_EQ(gpio.configInputCalls, 1U);
        EXPECT_EQ(gpio.installCalls, 1U);
        EXPECT_EQ(gpio.handlerCalls, 1U);
        EXPECT_EQ(i2c.MasterWriteCallCount, 2U);
        EXPECT_EQ(i2c.MasterReadByteCallCount, 2U);
        EXPECT_EQ(i2c.LastDeviceAddress, 0x20);
        EXPECT_EQ(i2c.RegisterAddresses, (std::vector<uint8_t>{
            MCP23017_IODIRA, MCP23017_IODIRB, MCP23017_GPINTENA, MCP23017_GPINTENB,
            MCP23017_INTCONA, MCP23017_INTCONB, MCP23017_INTCAPA, MCP23017_INTCAPB }));
    }
}

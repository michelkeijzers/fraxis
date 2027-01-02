// @file I2cDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "gtest/gtest.h"
#include "../../../../../main/M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017InterruptHandler.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017Registers.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/II2cDeviceDriver.hpp"
#include "../../../../../main/M80_Services/I2cService/II2cService.hpp"
#include "../../../../../main/M80_Services/GpioService/IGpioService.hpp"
#include "../../../../../main/M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include <list>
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

    class MockI2c : public M80::I2cService::II2cService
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
            return failTransactions ? ESP_FAIL : ESP_OK;
        }

        esp_err_t MasterReadByte(void* /*cmd*/, uint8_t* byteToRead) override
        {
            if (byteToRead != nullptr)
            {
                if (ReadByteValueIndex < ReadByteValues.size())
                {
                    *byteToRead = ReadByteValues[ReadByteValueIndex++];
                }
                else
                {
                    *byteToRead = MockReadReturnValue;
                }
            }
            MasterReadByteCallCount++;
            return failTransactions ? ESP_FAIL : ESP_OK;
        }

        esp_err_t MasterWrite(void* cmd, const uint8_t* data, size_t length) override
        {
            auto* link = static_cast<MockCmdLink*>(cmd);
            if (link != nullptr && data != nullptr)
            {
                link->bytes.insert(link->bytes.end(), data, data + length);
                LastWrittenData.assign(data, data + length);
                WrittenDataHistory.emplace_back(data, data + length);
            }
            MasterWriteCallCount++;
            return failTransactions ? ESP_FAIL : ESP_OK;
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
            return failTransactions ? ESP_FAIL : ESP_OK;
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
        std::vector<std::vector<uint8_t>> WrittenDataHistory;
        std::vector<uint8_t> LastWrittenBytes;
        std::vector<uint8_t> RegisterAddresses;
        uint8_t MockReadReturnValue = 0xAA;
        std::vector<uint8_t> ReadByteValues;
        size_t ReadByteValueIndex = 0;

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
        bool failTransactions = false;
    };

    class TestGpio : public M80::GpioService::IGpioService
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
            0, 21, 22, 100'000, i2c, assertion};
        TestGpio gpio;
        std::list<uint8_t> inputBits;
        M50::I2c::Mcp23017DeviceModel model{ 0x20, inputBits, assertion, log, stringUtilities };
        M60::I2c::Mcp23017DeviceDriver implementation{
            model, model, i2cDriver, false, 0, gpio, assertion, stringUtilities };
        M60::I2c::IMcp23017DeviceDriver& driver = implementation;

        void SetUp() override
        {
            model.Initialize();
            i2cDriver.Initialize();
        }
    };

    TEST_F(Mcp23017DeviceDriverTest, InitializesAndWritesModelStateThroughInterfaces)
    {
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
        implementation.Initialize();
        EXPECT_FALSE(driver.HasInterruptTriggered());
        M60::I2c::Mcp23017InterruptHandler(nullptr);
        EXPECT_TRUE(driver.HasInterruptTriggered());
        EXPECT_EQ(driver.ReadLastInterrupGpioStates(), 0xAAAA);
        EXPECT_FALSE(driver.HasInterruptTriggered());
        EXPECT_EQ(i2c.MasterReadByteCallCount, 2U);
    }

    TEST_F(Mcp23017DeviceDriverTest, InitializesEspAndChipInterruptsWhenEnabled)
    {
        M50::I2c::Mcp23017DeviceModel model{ 0x20, inputBits, assertion, log, stringUtilities };
        M60::I2c::Mcp23017DeviceDriver interruptDriver{
            model, model, i2cDriver, true, 4, gpio, assertion, stringUtilities };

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

    TEST_F(Mcp23017DeviceDriverTest, ReadsLiveGpioStatesAndClearsInterruptFlag)
    {
        implementation.Initialize();
        M60::I2c::Mcp23017InterruptHandler(nullptr);
        EXPECT_TRUE(driver.HasInterruptTriggered());
        const size_t registerCountBefore = i2c.RegisterAddresses.size();
        i2c.ReadByteValues = { 0x12, 0x34 };

        EXPECT_EQ(driver.ReadGpioStates(), 0x1234);

        EXPECT_FALSE(driver.HasInterruptTriggered());
        EXPECT_EQ(i2c.MasterReadByteCallCount, 2U);
        ASSERT_EQ(i2c.RegisterAddresses.size(), registerCountBefore + 2);
        EXPECT_EQ(i2c.RegisterAddresses[registerCountBefore], MCP23017_GPIOA);
        EXPECT_EQ(i2c.RegisterAddresses[registerCountBefore + 1], MCP23017_GPIOB);
    }

    TEST_F(Mcp23017DeviceDriverTest, WritesOutputLatchRegistersAndClearsDirty)
    {
        implementation.Initialize();
        const size_t registerCountAfterInitialize = i2c.RegisterAddresses.size();
        const size_t writeCountAfterInitialize = i2c.MasterWriteCallCount;
        const size_t historyCountAfterInitialize = i2c.WrittenDataHistory.size();
        EXPECT_FALSE(model.IsDirty());

        driver.WriteToDriver();
        EXPECT_EQ(i2c.MasterWriteCallCount, writeCountAfterInitialize);
        EXPECT_EQ(i2c.RegisterAddresses.size(), registerCountAfterInitialize);
        EXPECT_EQ(i2c.WrittenDataHistory.size(), historyCountAfterInitialize);

        model.SetOutputBit(15, true);
        driver.WriteToDriver();
        EXPECT_FALSE(model.IsDirty());
        EXPECT_EQ(i2c.MasterWriteCallCount, writeCountAfterInitialize + 2);
        EXPECT_EQ(i2c.RegisterAddresses.size(), registerCountAfterInitialize + 2);
        EXPECT_EQ(i2c.RegisterAddresses[registerCountAfterInitialize], MCP23017_OLATA);
        EXPECT_EQ(i2c.RegisterAddresses[registerCountAfterInitialize + 1], MCP23017_OLATB);
        ASSERT_EQ(i2c.WrittenDataHistory.size(), historyCountAfterInitialize + 2);
        EXPECT_EQ(i2c.WrittenDataHistory[historyCountAfterInitialize],
            (std::vector<uint8_t>{ 0x80 }));
        EXPECT_EQ(i2c.WrittenDataHistory[historyCountAfterInitialize + 1],
            (std::vector<uint8_t>{ 0x00 }));

        model.SetOutputBit(7, true);
        driver.WriteToDriver();
        ASSERT_EQ(i2c.WrittenDataHistory.size(), historyCountAfterInitialize + 4);
        EXPECT_EQ(i2c.WrittenDataHistory[historyCountAfterInitialize + 2],
            (std::vector<uint8_t>{ 0x80 }));
        EXPECT_EQ(i2c.WrittenDataHistory[historyCountAfterInitialize + 3],
            (std::vector<uint8_t>{ 0x80 }));
    }

    TEST_F(Mcp23017DeviceDriverTest, AbsentDeviceLogsOnceAndKeepsLastGpioStates)
    {
        M90::UnitTests::TestLog deviceLog;
        M60::I2c::Mcp23017DeviceDriver loggedDriver{
            model, model,     i2cDriver,       false,     0,
            gpio,  assertion, stringUtilities, &deviceLog};
        const uint16_t initialGpioStates = model.GetInputPinsMask();
        i2c.failTransactions = true;

        loggedDriver.Initialize();

        EXPECT_EQ(deviceLog.textCalls, 1);
        EXPECT_EQ(deviceLog.lastText, "MCP23017 unavailable");
        EXPECT_EQ(deviceLog.lastLogLevel, M30::Types::ELogLevel::Error);
        for (int poll = 0; poll < 49; ++poll)
        {
            EXPECT_EQ(loggedDriver.ReadGpioStates(), initialGpioStates);
        }
        EXPECT_EQ(deviceLog.textCalls, 1);
    }

    TEST_F(Mcp23017DeviceDriverTest, UnavailableDeviceRetriesAfterFiftyPolls)
    {
        M90::UnitTests::TestLog deviceLog;
        M60::I2c::Mcp23017DeviceDriver loggedDriver{
            model, model,     i2cDriver,       false,     0,
            gpio,  assertion, stringUtilities, &deviceLog};
        const uint16_t initialGpioStates = model.GetInputPinsMask();
        i2c.failTransactions = true;
        loggedDriver.Initialize();
        const size_t writeCallsAfterFailedInitialize = i2c.MasterWriteCallCount;
        i2c.failTransactions = false;
        i2c.MockReadReturnValue = 0x5A;

        for (int poll = 0; poll < 49; ++poll)
        {
            EXPECT_EQ(loggedDriver.ReadGpioStates(), initialGpioStates);
        }
        EXPECT_EQ(i2c.MasterWriteCallCount, writeCallsAfterFailedInitialize);

        EXPECT_EQ(loggedDriver.ReadGpioStates(), 0x5A5A);
        EXPECT_GT(i2c.MasterWriteCallCount, writeCallsAfterFailedInitialize);
    }
}

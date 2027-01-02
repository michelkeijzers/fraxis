// @file Ds3231DeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/II2cDeviceDriver.hpp"
#include "../../../../../main/M80_Services/I2cService/II2cService.hpp"
#include "../../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include <array>
#include <algorithm>
#include <vector>

namespace M60::Ds3231Tests
{
    class MockI2cService : public M80::I2cService::II2cService
    {
    public:
        bool IsValidPort(uint8_t) override { return true; }
        esp_err_t ParamConfig(uint8_t, uint8_t, uint8_t, uint32_t) override { return ESP_OK; }
        esp_err_t DriverInstall(uint8_t) override { return ESP_OK; }
        esp_err_t MasterWriteToDevice(
            uint8_t, uint8_t, const uint8_t*, size_t, uint32_t) override { return ESP_OK; }
        esp_err_t MasterReadFromDevice(
            uint8_t, uint8_t, uint8_t*, size_t, uint32_t) override { return ESP_OK; }
        void* CmdLinkCreate() override { return nullptr; }
        void CmdLinkDelete(void*) override {}
        esp_err_t MasterStart(void*) override { return ESP_OK; }
        esp_err_t MasterWriteDeviceAddress(void*, uint8_t) override { return ESP_OK; }
        esp_err_t MasterWriteRegisterAddress(void*, uint8_t) override { return ESP_OK; }
        esp_err_t MasterWriteByte(void*, uint8_t) override { return ESP_OK; }
        esp_err_t MasterReadByte(void*, uint8_t*) override { return ESP_OK; }
        esp_err_t MasterWrite(void*, const uint8_t*, size_t) override { return ESP_OK; }
        esp_err_t MasterRead(void*, uint8_t*, size_t) override { return ESP_OK; }
        esp_err_t MasterStop(void*) override { return ESP_OK; }
        esp_err_t MasterCmdBegin(uint8_t, void*, uint32_t) override { return ESP_OK; }
    };

    class TestI2cDeviceDriver : public M60::I2c::II2cDeviceDriver
    {
    public:
        explicit TestI2cDeviceDriver(M80::I2cService::II2cService& i2c) : i2cService(i2c) {}
        M80::I2cService::II2cService& GetI2c() override { return i2cService; }
        bool Initialize() override { return true; }
        bool Read(uint8_t, uint8_t *, size_t) override { return false; }
        bool Write(uint8_t, const uint8_t *, size_t) override { return false; }
        bool ReadRegister(uint8_t, uint8_t, uint8_t &) override
        {
            return false;
        }
        bool ReadRegister(uint8_t address, uint8_t registerAddress,
                          uint8_t *data, size_t length) override
        {
            lastReadAddress = address;
            lastReadRegister = registerAddress;
            lastReadLength = length;
            if (readResult != ESP_OK)
            {
                return false;
            }
            const uint8_t* source = nullptr;
            size_t sourceLength = 0;
            if (registerAddress == 0x11)
            {
                source = temperatureRegisters.data();
                sourceLength = temperatureRegisters.size();
            }
            else
            {
                source = dateTimeRegisters.data();
                sourceLength = dateTimeRegisters.size();
            }
            std::copy_n(source, std::min(length, sourceLength), data);
            return true;
        }
        bool WriteRegister(uint8_t, uint8_t, uint8_t) override { return false; }
        bool WriteRegister(uint8_t address, uint8_t registerAddress,
                           const uint8_t *data, size_t length) override
        {
            lastWriteAddress = address;
            lastWriteRegister = registerAddress;
            writtenRegisters.assign(data, data + length);
            return writeResult == ESP_OK;
        }

        esp_err_t readResult = ESP_OK;
        esp_err_t writeResult = ESP_OK;

        M80::I2cService::II2cService& i2cService;
        std::array<uint8_t, 7> dateTimeRegisters{ 0x58, 0x34, 0x12, 4, 0x29, 0x02, 0x26 };
        std::array<uint8_t, 2> temperatureRegisters{ 25, 0x80 };
        std::vector<uint8_t> writtenRegisters;
        uint8_t lastReadAddress = 0;
        uint8_t lastReadRegister = 0;
        uint8_t lastWriteAddress = 0;
        uint8_t lastWriteRegister = 0;
        size_t lastReadLength = 0;
    };

    TEST(Ds3231DeviceDriverTest, InitializesAndDecodesDateTimeRegisters)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        MockI2cService i2cService;
        TestI2cDeviceDriver i2cDriver{ i2cService };
        M50::I2c::Ds3231DeviceModel model{ assertion, log, strings };
        M60::I2c::Ds3231DeviceDriver driver{ 0x68, model, model, i2cDriver, assertion, log, strings };
        driver.Initialize();

        EXPECT_TRUE(driver.IsInitialized());
        M30::Types::DateTimeStamp dateTime = driver.GetDateTime();
        EXPECT_EQ(i2cDriver.lastReadAddress, 0x68);
        EXPECT_EQ(i2cDriver.lastReadRegister, 0x00);
        EXPECT_EQ(i2cDriver.lastReadLength, 7U);
        EXPECT_EQ(dateTime.year, 2026);
        EXPECT_EQ(dateTime.month, 2);
        EXPECT_EQ(dateTime.day, 29);
        EXPECT_EQ(dateTime.hour, 12);
        EXPECT_EQ(dateTime.minute, 34);
        EXPECT_EQ(dateTime.second, 58);
        EXPECT_EQ(dateTime.dayOfWeek, 4);
    }

    TEST(Ds3231DeviceDriverTest, EncodesDateTimeRegistersAndReadsTemperature)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        MockI2cService i2cService;
        TestI2cDeviceDriver i2cDriver{ i2cService };
        M50::I2c::Ds3231DeviceModel model{ assertion, log, strings };
        M60::I2c::Ds3231DeviceDriver driver{ 0x68, model, model, i2cDriver, assertion, log, strings };

        const M30::Types::DateTimeStamp dateTime{ 2026, 7, 28, 12, 34, 56, 3 };
        driver.SetDateTime(dateTime);
        EXPECT_EQ(i2cDriver.lastWriteAddress, 0x68);
        EXPECT_EQ(i2cDriver.lastWriteRegister, 0x00);
        EXPECT_EQ(i2cDriver.writtenRegisters, (std::vector<uint8_t>{ 0x56, 0x34, 0x12, 3, 0x28, 0x07, 0x26 }));

        EXPECT_FLOAT_EQ(driver.GetTemperature(), 25.5f);
        EXPECT_EQ(i2cDriver.lastReadAddress, 0x68);
        EXPECT_EQ(i2cDriver.lastReadRegister, 0x11);
        EXPECT_EQ(i2cDriver.lastReadLength, 2U);
    }

    TEST(Ds3231DeviceDriverTest, KeepsLastValuesWhenReadFails)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{assertion};
        MockI2cService i2cService;
        TestI2cDeviceDriver i2cDriver{i2cService};
        M50::I2c::Ds3231DeviceModel model{assertion, log, strings};
        M60::I2c::Ds3231DeviceDriver driver{0x68,      model, model,  i2cDriver,
                                            assertion, log,   strings};
        driver.Initialize();

        const M30::Types::DateTimeStamp dateTime = driver.GetDateTime();
        const float temperature = driver.GetTemperature();
        i2cDriver.readResult = ESP_FAIL;

        const M30::Types::DateTimeStamp failedDateTime = driver.GetDateTime();
        EXPECT_EQ(failedDateTime.year, dateTime.year);
        EXPECT_EQ(failedDateTime.month, dateTime.month);
        EXPECT_EQ(failedDateTime.day, dateTime.day);
        EXPECT_EQ(failedDateTime.hour, dateTime.hour);
        EXPECT_EQ(failedDateTime.minute, dateTime.minute);
        EXPECT_EQ(failedDateTime.second, dateTime.second);
        EXPECT_FLOAT_EQ(driver.GetTemperature(), temperature);
        EXPECT_EQ(log.lastText, "DS3231 read failed");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }
}

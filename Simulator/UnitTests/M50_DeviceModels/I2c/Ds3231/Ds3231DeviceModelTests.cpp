// @file Ds3231DeviceModelTests.cpp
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

namespace M50::Ds3231Tests
{
    class TestI2cService : public M80::I2cService::II2cService
    {
    public:
        bool IsValidPort(uint8_t port) override { return port <= 1; }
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
            return true;
        }

        M80::I2cService::II2cService& i2cService;
        std::array<uint8_t, 7> dateTimeRegisters{ 0x56, 0x34, 0x12, 3, 0x28, 0x07, 0x24 };
        std::array<uint8_t, 2> temperatureRegisters{ 25, 0x80 };
        std::vector<uint8_t> writtenRegisters;
        uint8_t lastReadAddress = 0;
        uint8_t lastReadRegister = 0;
        uint8_t lastWriteAddress = 0;
        uint8_t lastWriteRegister = 0;
    };

    TEST(Ds3231DeviceModelTest, StoresConfigurationAndForwardsClockOperationsToDriver)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        TestI2cService i2cService;
        TestI2cDeviceDriver i2cDriver{ i2cService };
        M50::I2c::Ds3231DeviceModel model{ assertion, log, strings };
        M60::I2c::Ds3231DeviceDriver driver{
            0x68, model, model, i2cDriver, assertion, log, strings };
        model.SetDeviceDriver(driver);

        EXPECT_EQ(model.GetI2cAddress(), 0);
        model.Initialize();
        const M30::Types::DateTimeStamp setDateTime{ 2026, 7, 28, 12, 34, 56, 3 };
        model.SetDateTime(setDateTime);
        EXPECT_EQ(i2cDriver.lastWriteAddress, 0x68);
        EXPECT_EQ(i2cDriver.lastWriteRegister, 0x00);
        EXPECT_EQ(i2cDriver.writtenRegisters, (std::vector<uint8_t>{ 0x56, 0x34, 0x12, 3, 0x28, 0x07, 0x26 }));

        const auto actual = model.GetDateTime();
        EXPECT_EQ(i2cDriver.lastReadAddress, 0x68);
        EXPECT_EQ(i2cDriver.lastReadRegister, 0x00);
        EXPECT_EQ(actual.year, 2024);
        EXPECT_EQ(actual.month, 7);
        EXPECT_EQ(actual.day, 28);
        EXPECT_EQ(actual.hour, 12);
        EXPECT_EQ(actual.minute, 34);
        EXPECT_EQ(actual.second, 56);
        EXPECT_EQ(actual.dayOfWeek, 3);
        EXPECT_FLOAT_EQ(model.GetTemperature(), 25.5f);
        EXPECT_EQ(i2cDriver.lastReadRegister, 0x11);
    }

    TEST(Ds3231DeviceModelTest, ReturnsCachedDefaultsBeforeDriverIsAttached)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Ds3231DeviceModel model{ assertion, log, strings };
        model.Initialize();

        const auto dateTime = model.GetDateTime();
        EXPECT_EQ(assertion.isNotNullptrCalls, 1);
        EXPECT_EQ(assertion.lastPointer, nullptr);
        EXPECT_EQ(dateTime.year, 0);
        EXPECT_EQ(dateTime.month, 0);
        EXPECT_EQ(dateTime.day, 0);
        EXPECT_EQ(dateTime.hour, 0);
        EXPECT_EQ(dateTime.minute, 0);
        EXPECT_EQ(dateTime.second, 0);
        EXPECT_EQ(dateTime.dayOfWeek, 0);
        EXPECT_FLOAT_EQ(model.GetTemperature(), 0.0f);
        EXPECT_EQ(assertion.isNotNullptrCalls, 2);
        EXPECT_EQ(assertion.lastPointer, nullptr);

        const M30::Types::DateTimeStamp setDateTime{ 2026, 7, 28, 12, 34, 56, 3 };
        model.SetDateTime(setDateTime);
        EXPECT_EQ(assertion.isNotNullptrCalls, 3);
        EXPECT_EQ(assertion.lastPointer, nullptr);
        const auto cachedDateTime = model.GetDateTime();
        EXPECT_EQ(assertion.isNotNullptrCalls, 4);
        EXPECT_EQ(cachedDateTime.year, 2026);
        EXPECT_EQ(cachedDateTime.month, 7);
        EXPECT_EQ(cachedDateTime.day, 28);
        EXPECT_EQ(cachedDateTime.hour, 12);
        EXPECT_EQ(cachedDateTime.minute, 34);
        EXPECT_EQ(cachedDateTime.second, 56);
        EXPECT_EQ(cachedDateTime.dayOfWeek, 3);
    }

    TEST(Ds3231DeviceModelTest, RejectsClockOperationsBeforeInitialization)
    {
        M90::UnitTests::TestLog log;
        M90::Assert::Assert assertion{ log };
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Ds3231DeviceModel model{ assertion, log, strings };
        const M30::Types::DateTimeStamp setDateTime{ 2026, 7, 28, 12, 34, 56, 3 };

        EXPECT_DEATH((void)model.GetDateTime(), ".*");
        EXPECT_DEATH(model.SetDateTime(setDateTime), ".*");
        EXPECT_DEATH((void)model.GetTemperature(), ".*");
    }

    TEST(Ds3231DeviceModelTest, InitializeMarksInitialized)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::I2c::Ds3231DeviceModel model{ assertion, log, strings };

        EXPECT_FALSE(model.IsInitialized());
        model.Initialize();
        EXPECT_TRUE(model.IsInitialized());
    }
}

// @file Lcd2004DeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/II2cDeviceDriver.hpp"
#include "../../../../../main/M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../../../../main/M80_Services/I2cService/II2cService.hpp"
#include "../../../../../main/M90_Utilities/Container/ContainerUtilities.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../../../main/M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include <vector>

namespace M60::Lcd2004Tests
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

    class MockRtosTask : public M81::RtosTask::IRtosTask
    {
    public:
        void Start() override {}
        bool DelayTask(uint32_t microseconds) override
        {
            delays.push_back(microseconds);
            return true;
        }
        uint32_t GetTaskTickCount() override { return 0; }
        uint32_t GetStackFreeBytes() override { return 0; }
        std::vector<uint32_t> delays;
    };

    class MockI2cDeviceDriver : public M60::I2c::II2cDeviceDriver
    {
    public:
        explicit MockI2cDeviceDriver(M80::I2cService::II2cService& i2c) : i2cService(i2c) {}
        M80::I2cService::II2cService& GetI2c() override { return i2cService; }
        bool Initialize() override { return true; }
        bool Read(uint8_t, uint8_t *, size_t) override { return false; }
        bool Write(uint8_t address, const uint8_t *data, size_t length) override
        {
            addresses.push_back(address);
            writes.emplace_back(data, data + length);
            return writeResult;
        }
        bool ReadRegister(uint8_t, uint8_t, uint8_t &) override
        {
            return false;
        }
        bool ReadRegister(uint8_t, uint8_t, uint8_t *, size_t) override
        {
            return false;
        }
        bool WriteRegister(uint8_t, uint8_t, uint8_t) override { return false; }
        bool WriteRegister(uint8_t, uint8_t, const uint8_t *, size_t) override
        {
            return false;
        }

        bool writeResult = true;

        M80::I2cService::II2cService& i2cService;
        std::vector<uint8_t> addresses;
        std::vector<std::vector<uint8_t>> writes;
    };

    struct DecodedLcdByte
    {
        bool registerSelect;
        uint8_t value;
    };

    static std::vector<DecodedLcdByte> DecodeLcdBytes(
        const MockI2cDeviceDriver& i2cDriver,
        size_t firstWriteIndex = 0)
    {
        std::vector<DecodedLcdByte> result;
        const auto& writes = i2cDriver.writes;
        size_t index = firstWriteIndex;
        while (index + 1 < writes.size())
        {
            const auto& highNibbleWrite = writes[index];
            const auto& lowNibbleWrite = writes[index + 1];
            if (highNibbleWrite.size() != 3 || lowNibbleWrite.size() != 3)
            {
                break;
            }
            result.push_back(
            {
                (highNibbleWrite[0] & 0x01) != 0,
                static_cast<uint8_t>(
                    (highNibbleWrite[0] & 0xF0) | (lowNibbleWrite[0] >> 4))
            });
            index += 2;
        }
        return result;
    }

    TEST(Lcd2004DeviceDriverTest, InitializesAndUsesInjectedInterfaces)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M90::Container::ContainerUtilities containerUtilities;
        M50::I2c::Lcd2004DeviceModel model{
            0x27, assertion, log, containerUtilities, stringUtilities };
        MockI2cService i2cService;
        MockI2cDeviceDriver i2cDriver{ i2cService };
        MockRtosTask rtosTask;
        M60::I2c::Lcd2004DeviceDriver implementation{
            model, model, i2cDriver, assertion, stringUtilities };
        M60::I2c::ILcd2004DeviceDriver& display = implementation;
        M60::IDeviceDriver& deviceDriver = implementation;

        display.SetRtosTask(rtosTask);
        EXPECT_EQ(&display.GetRtosTask(), &rtosTask);

        deviceDriver.Initialize();

        EXPECT_TRUE(deviceDriver.IsInitialized());
        ASSERT_EQ(i2cDriver.writes.size(), 11U);
        EXPECT_EQ(i2cDriver.addresses.front(), 0x27);
        EXPECT_EQ(rtosTask.delays, (std::vector<uint32_t>{ 50, 5, 1, 2 }));

        for (const auto& write : i2cDriver.writes)
        {
            ASSERT_FALSE(write.empty());
            EXPECT_NE(static_cast<uint8_t>(write[0] & 0x08), 0);
        }
        const auto initBytes = DecodeLcdBytes(i2cDriver, 3);
        ASSERT_EQ(initBytes.size(), 4U);
        EXPECT_FALSE(initBytes[0].registerSelect);
        EXPECT_EQ(initBytes[0].value, 0x28);
        EXPECT_EQ(initBytes[1].value, 0x0C);
        EXPECT_EQ(initBytes[2].value, 0x06);
        EXPECT_EQ(initBytes[3].value, 0x01);
    }

    TEST(Lcd2004DeviceDriverTest, UpdatesCustomCharactersAndBothLineStrategies)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M90::Container::ContainerUtilities containerUtilities;
        M50::I2c::Lcd2004DeviceModel model{
            0x27, assertion, log, containerUtilities, stringUtilities };
        model.Initialize();

        MockI2cService i2cService;
        MockI2cDeviceDriver i2cDriver{ i2cService };
        MockRtosTask rtosTask;
        M60::I2c::Lcd2004DeviceDriver implementation{
            model, model, i2cDriver, assertion, stringUtilities };
        M60::I2c::ILcd2004DeviceDriver& display = implementation;
        M60::IDeviceDriver& deviceDriver = implementation;
        display.SetRtosTask(rtosTask);
        deviceDriver.Initialize();

        model.SetPredefinedCharacterIndex(0, 0);
        model.SetCustomCharacterData(1, { 1, 2, 3, 4, 5, 6, 7, 8 });
        model.SetLine(0, std::string(20, 'A'));
        model.SetLine(1, std::string(20, 'B'));
        model.SetLine(2, std::string(20, 'C'));
        model.SetLine(3, std::string(20, 'D'));

        for (size_t line = 0; line < 4; ++line)
        {
            display.Update();
        }

        std::string partialLine(20, 'A');
        partialLine[2] = 'X';
        partialLine[10] = 'Y';
        model.SetLine(0, partialLine);
        display.Update();

        EXPECT_FALSE(model.IsDirty());
        EXPECT_EQ(model.GetDirtyLineNumber(), -1);
        EXPECT_GT(i2cDriver.writes.size(), 100U);
    }

    TEST(Lcd2004DeviceDriverTest, UpdatesDisplayCursorAndBacklightControls)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M90::Container::ContainerUtilities containerUtilities;
        M50::I2c::Lcd2004DeviceModel model{
            0x27, assertion, log, containerUtilities, stringUtilities };
        model.Initialize();

        MockI2cService i2cService;
        MockI2cDeviceDriver i2cDriver{ i2cService };
        MockRtosTask rtosTask;
        M60::I2c::Lcd2004DeviceDriver implementation{
            model, model, i2cDriver, assertion, stringUtilities };
        M60::I2c::ILcd2004DeviceDriver& display = implementation;
        M60::IDeviceDriver& deviceDriver = implementation;
        display.SetRtosTask(rtosTask);
        deviceDriver.Initialize();
        i2cDriver.writes.clear();

        model.SetDisplayEnabled(false);
        model.SetCursorEnabled(true);
        display.Update();
        auto bytes = DecodeLcdBytes(i2cDriver);
        ASSERT_EQ(bytes.size(), 1U);
        EXPECT_FALSE(bytes[0].registerSelect);
        EXPECT_EQ(bytes[0].value, 0x0A);
        EXPECT_FALSE(model.IsDirty());

        i2cDriver.writes.clear();
        model.SetDisplayEnabled(true);
        model.SetCursorEnabled(false);
        display.Update();
        bytes = DecodeLcdBytes(i2cDriver);
        ASSERT_EQ(bytes.size(), 1U);
        EXPECT_EQ(bytes[0].value, 0x0C);
        EXPECT_FALSE(model.IsDirty());

        i2cDriver.writes.clear();
        model.SetBacklightEnabled(false);
        display.Update();
        ASSERT_EQ(i2cDriver.writes.size(), 1U);
        ASSERT_EQ(i2cDriver.writes[0].size(), 1U);
        EXPECT_EQ(i2cDriver.writes[0][0], 0x00);
        EXPECT_FALSE(model.IsDirty());

        i2cDriver.writes.clear();
        model.SetCursorPosition(2, 5);
        display.Update();
        ASSERT_FALSE(i2cDriver.writes.empty());
        for (const auto& write : i2cDriver.writes)
        {
            ASSERT_FALSE(write.empty());
            EXPECT_EQ(static_cast<uint8_t>(write[0] & 0x08), 0);
        }
        bytes = DecodeLcdBytes(i2cDriver);
        ASSERT_EQ(bytes.size(), 1U);
        EXPECT_EQ(bytes[0].value, 0x99);
        EXPECT_FALSE(model.IsCursorPositionDirty());
        EXPECT_FALSE(model.IsDirty());

        i2cDriver.writes.clear();
        model.SetBacklightEnabled(true);
        display.Update();
        ASSERT_EQ(i2cDriver.writes.size(), 1U);
        ASSERT_EQ(i2cDriver.writes[0].size(), 1U);
        EXPECT_EQ(i2cDriver.writes[0][0], 0x08);
        EXPECT_FALSE(model.IsDirty());

        i2cDriver.writes.clear();
        model.SetCursorPosition(0, 0);
        display.Update();
        ASSERT_FALSE(i2cDriver.writes.empty());
        for (const auto& write : i2cDriver.writes)
        {
            ASSERT_FALSE(write.empty());
            EXPECT_NE(static_cast<uint8_t>(write[0] & 0x08), 0);
        }
        bytes = DecodeLcdBytes(i2cDriver);
        ASSERT_EQ(bytes.size(), 1U);
        EXPECT_EQ(bytes[0].value, 0x80);
        EXPECT_FALSE(model.IsDirty());
    }

    TEST(Lcd2004DeviceDriverTest, UpdatesClearScreenAndReturnHome)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M90::Container::ContainerUtilities containerUtilities;
        M50::I2c::Lcd2004DeviceModel model{
            0x27, assertion, log, containerUtilities, stringUtilities };
        model.Initialize();

        MockI2cService i2cService;
        MockI2cDeviceDriver i2cDriver{ i2cService };
        MockRtosTask rtosTask;
        M60::I2c::Lcd2004DeviceDriver implementation{
            model, model, i2cDriver, assertion, stringUtilities };
        M60::I2c::ILcd2004DeviceDriver& display = implementation;
        M60::IDeviceDriver& deviceDriver = implementation;
        display.SetRtosTask(rtosTask);
        deviceDriver.Initialize();
        i2cDriver.writes.clear();
        const size_t initialDelayCount = rtosTask.delays.size();

        model.SetLine(0, std::string(20, 'A'));
        model.ClearScreen();
        display.Update();
        auto bytes = DecodeLcdBytes(i2cDriver);
        ASSERT_EQ(bytes.size(), 1U);
        EXPECT_FALSE(bytes[0].registerSelect);
        EXPECT_EQ(bytes[0].value, 0x01);
        ASSERT_EQ(rtosTask.delays.size(), initialDelayCount + 1);
        EXPECT_EQ(rtosTask.delays.back(), 2U);
        EXPECT_FALSE(model.IsClearScreenDirty());
        EXPECT_FALSE(model.IsDirty());

        i2cDriver.writes.clear();
        model.ReturnHome();
        display.Update();
        bytes = DecodeLcdBytes(i2cDriver);
        ASSERT_EQ(bytes.size(), 1U);
        EXPECT_EQ(bytes[0].value, 0x02);
        ASSERT_EQ(rtosTask.delays.size(), initialDelayCount + 2);
        EXPECT_EQ(rtosTask.delays.back(), 2U);
        EXPECT_FALSE(model.IsReturnHomeDirty());
        EXPECT_FALSE(model.IsDirty());
    }

    TEST(Lcd2004DeviceDriverTest, AppliesCursorPositionAfterLineWrite)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M90::Container::ContainerUtilities containerUtilities;
        M50::I2c::Lcd2004DeviceModel model{
            0x27, assertion, log, containerUtilities, stringUtilities };
        model.Initialize();

        MockI2cService i2cService;
        MockI2cDeviceDriver i2cDriver{ i2cService };
        MockRtosTask rtosTask;
        M60::I2c::Lcd2004DeviceDriver implementation{
            model, model, i2cDriver, assertion, stringUtilities };
        M60::I2c::ILcd2004DeviceDriver& display = implementation;
        display.SetRtosTask(rtosTask);
        implementation.Initialize();
        i2cDriver.writes.clear();

        model.SetCursorPosition(2, 5);
        model.SetLine(0, std::string(20, 'Z'));
        display.Update();

        const auto bytes = DecodeLcdBytes(i2cDriver);
        ASSERT_EQ(bytes.size(), 22U);
        EXPECT_EQ(bytes.front().value, 0x80);
        EXPECT_EQ(bytes.back().value, 0x99);
        EXPECT_FALSE(model.IsCursorPositionDirty());
        EXPECT_FALSE(model.IsDirty());
    }
}


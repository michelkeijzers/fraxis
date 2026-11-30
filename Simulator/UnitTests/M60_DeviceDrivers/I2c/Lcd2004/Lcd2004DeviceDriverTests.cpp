// @file Lcd2004DeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/I2c/II2cDeviceDriver.hpp"
#include "../../../../../main/M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../../../../main/M80_Services/I2c/WindowsI2c.hpp"
#include "../../../../../main/M90_Utilities/Container/ContainerUtilities.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../../../main/M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include <vector>

namespace M60::Lcd2004Tests
{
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
        std::vector<uint32_t> delays;
    };

    class MockI2cDeviceDriver : public M60::I2c::II2cDeviceDriver
    {
    public:
        explicit MockI2cDeviceDriver(M80::I2c::II2c& i2c) : i2cService(i2c) {}
        M80::I2c::II2c& GetI2c() override { return i2cService; }
        void Initialize() override {}
        void Read(uint8_t, uint8_t*, size_t) override {}
        void Write(uint8_t address, const uint8_t* data, size_t length) override
        {
            addresses.push_back(address);
            writes.emplace_back(data, data + length);
        }
        uint8_t ReadRegister(uint8_t, uint8_t) override { return 0; }
        void ReadRegister(uint8_t, uint8_t, uint8_t*, size_t) override {}
        void WriteRegister(uint8_t, uint8_t, uint8_t) override {}
        void WriteRegister(uint8_t, uint8_t, const uint8_t*, size_t) override {}

        M80::I2c::II2c& i2cService;
        std::vector<uint8_t> addresses;
        std::vector<std::vector<uint8_t>> writes;
    };

    TEST(Lcd2004DeviceDriverTest, InitializesAndUsesInjectedInterfaces)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M90::Container::ContainerUtilities containerUtilities;
        M50::I2c::Lcd2004DeviceModel model{
            assertion, log, containerUtilities, stringUtilities };
        model.SetI2cAddress(0x27);
        M80::I2c::WindowsI2c i2cService{ assertion };
        MockI2cDeviceDriver i2cDriver{ i2cService };
        MockRtosTask rtosTask;
        M60::I2c::Lcd2004DeviceDriver implementation{
            i2cDriver, assertion, stringUtilities };
        M60::I2c::ILcd2004DeviceDriver& display = implementation;
        M60::IDeviceDriver& deviceDriver = implementation;

        display.SetLcd2004DeviceModel(model);
        display.SetRtosTask(rtosTask);
        deviceDriver.SetDeviceModel(model);
        EXPECT_EQ(&display.GetLcd2004DeviceModel(), &model);
        EXPECT_EQ(&display.GetRtosTask(), &rtosTask);

        deviceDriver.Initialize();

        EXPECT_TRUE(deviceDriver.IsInitialized());
        ASSERT_EQ(i2cDriver.writes.size(), 11U);
        EXPECT_EQ(i2cDriver.addresses.front(), 0x27);
        EXPECT_EQ(rtosTask.delays, (std::vector<uint32_t>{ 50, 5, 1, 2 }));
    }

    TEST(Lcd2004DeviceDriverTest, UpdatesCustomCharactersAndBothLineStrategies)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M90::Container::ContainerUtilities containerUtilities;
        M50::I2c::Lcd2004DeviceModel model{
            assertion, log, containerUtilities, stringUtilities };
        model.SetI2cAddress(0x27);
        model.Initialize();

        M80::I2c::WindowsI2c i2cService{ assertion };
        MockI2cDeviceDriver i2cDriver{ i2cService };
        MockRtosTask rtosTask;
        M60::I2c::Lcd2004DeviceDriver implementation{
            i2cDriver, assertion, stringUtilities };
        M60::I2c::ILcd2004DeviceDriver& display = implementation;
        M60::IDeviceDriver& deviceDriver = implementation;
        display.SetLcd2004DeviceModel(model);
        display.SetRtosTask(rtosTask);
        deviceDriver.SetDeviceModel(model);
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
}

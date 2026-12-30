// @file MicroSdCardDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/Spi/MicroSdCard/IMicroSdCardDeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/Spi/SpiDeviceDriver.hpp"
#include "../../../../../main/M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../../../../main/M80_Services/SpiService/WindowsSpiService.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include <string>
#include <vector>

namespace M60::SpiTests
{
    TEST(MicroSdCardDeviceDriverTest, ExposesModelAndFileOperationsThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M80::SpiService::WindowsSpiService spi{ assertion };
        M60::SpiService::SpiDeviceDriver spiDriver{
            0, 23, 19, 18, 10, 1'000'000, spi, assertion };
        M50::SpiService::MicroSdCardDeviceModel model{ assertion, log, stringUtilities };
        M60::SpiService::MicroSdCardDeviceDriver implementation{
            model, model, spiDriver, assertion, stringUtilities };
        M60::SpiService::IMicroSdCardDeviceDriver& driver = implementation;

        model.SetSpiPort(0);
        model.SetCsPin(5);
        implementation.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());

        EXPECT_TRUE(driver.OpenFile("/music/test.wav"));
        EXPECT_TRUE(driver.CloseFile());

        uint8_t buffer[4] = {};
        size_t bytes = 99;
        EXPECT_FALSE(driver.ReadFile(buffer, sizeof(buffer), &bytes));
        EXPECT_EQ(bytes, 0U);
        bytes = 0;
        EXPECT_TRUE(driver.WriteFile(buffer, sizeof(buffer), &bytes));
        EXPECT_EQ(bytes, sizeof(buffer));
        EXPECT_TRUE(driver.SeekFile(0, 0));
        EXPECT_EQ(driver.GetFileSize(), 0U);
        EXPECT_FALSE(driver.FileExists("/music/missing.wav"));
        EXPECT_FALSE(driver.DeleteFile("/music/missing.wav"));

        std::vector<std::string> files{ "stale-entry" };
        EXPECT_TRUE(driver.ListFiles(files));
        EXPECT_TRUE(files.empty());
    }
}

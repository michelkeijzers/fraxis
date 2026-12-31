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
#include <array>
#include <string>
#include <vector>

namespace M60::SpiTests
{
    TEST(MicroSdCardDeviceDriverTest, ForwardsFileOperationsToDeviceModel)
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

        model.Initialize();
        implementation.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
        EXPECT_TRUE(model.IsMounted());

        EXPECT_TRUE(driver.DeleteFile("/apps/driver_test.bin"));
        EXPECT_TRUE(driver.OpenFile("/apps/driver_test.bin"));
        const std::array<uint8_t, 4> data{ 5, 6, 7, 8 };
        size_t bytes = 0;
        EXPECT_TRUE(driver.WriteFile(data.data(), data.size(), &bytes));
        EXPECT_EQ(bytes, data.size());
        EXPECT_TRUE(driver.CloseFile());

        EXPECT_TRUE(driver.FileExists("/apps/driver_test.bin"));
        EXPECT_TRUE(driver.OpenFile("/apps/driver_test.bin"));
        EXPECT_EQ(driver.GetFileSize(), data.size());
        EXPECT_TRUE(driver.SeekFile(1, 0));
        std::array<uint8_t, 2> readData{};
        EXPECT_TRUE(driver.ReadFile(readData.data(), readData.size(), &bytes));
        EXPECT_EQ(bytes, 2U);
        EXPECT_EQ(readData[0], 6);
        EXPECT_EQ(readData[1], 7);
        EXPECT_TRUE(driver.CloseFile());

        EXPECT_TRUE(driver.DeleteFile("/apps/driver_test.bin"));
        EXPECT_FALSE(driver.FileExists("/apps/driver_test.bin"));

        std::vector<std::string> files{ "stale-entry" };
        EXPECT_TRUE(driver.ListFiles(files));
        EXPECT_TRUE(files.empty());
    }
}

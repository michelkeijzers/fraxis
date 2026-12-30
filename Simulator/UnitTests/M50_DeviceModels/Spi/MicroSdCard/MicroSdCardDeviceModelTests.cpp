// @file MicroSdCardDeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../../../../main/M50_DeviceModels/Spi/MicroSdCard/IMicroSdCardDeviceModel.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include "../../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include <array>
#include <string>
#include <vector>

namespace M50::MicroSdCardTests
{
    TEST(MicroSdCardDeviceModelTest, StoresConfigurationAndModelsFileOperations)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::SpiService::MicroSdCardDeviceModel implementation{ assertion, log, strings };
        M50::SpiService::IMicroSdCardDeviceModel& model = implementation;

        EXPECT_EQ(model.GetSpiPort(), 0);
        EXPECT_EQ(model.GetCsPin(), 0);
        model.SetSpiPort(2);
        model.SetCsPin(15);
        implementation.Initialize();
        EXPECT_EQ(model.GetSpiPort(), 2);
        EXPECT_EQ(model.GetCsPin(), 15);

        EXPECT_TRUE(model.OpenFile("/logs/session.bin"));
        std::array<uint8_t, 4> buffer{ 1, 2, 3, 4 };
        size_t bytesRead = 42;
        EXPECT_FALSE(model.ReadFile(buffer.data(), buffer.size(), &bytesRead));
        EXPECT_EQ(bytesRead, 0U);
        EXPECT_FALSE(model.ReadFile(buffer.data(), buffer.size(), nullptr));

        size_t bytesWritten = 0;
        EXPECT_TRUE(model.WriteFile(buffer.data(), buffer.size(), &bytesWritten));
        EXPECT_EQ(bytesWritten, buffer.size());
        EXPECT_TRUE(model.WriteFile(buffer.data(), 3, nullptr));
        EXPECT_TRUE(model.SeekFile(12, 0));
        EXPECT_EQ(model.GetFileSize(), 0U);
        EXPECT_FALSE(model.FileExists("/logs/session.bin"));
        EXPECT_FALSE(model.DeleteFile("/logs/session.bin"));

        std::vector<std::string> paths{ "stale entry" };
        EXPECT_TRUE(model.ListFiles(paths));
        EXPECT_TRUE(paths.empty());
        EXPECT_TRUE(model.CloseFile());
    }

    TEST(MicroSdCardDeviceModelTest, RejectsFileChangesBeforeInitialization)
    {
        M90::UnitTests::TestLog log;
        M90::Assert::Assert assertion{ log };
        M90::String::StringUtilities strings{ assertion };
        M50::SpiService::MicroSdCardDeviceModel implementation{
            assertion, log, strings };
        M50::SpiService::IMicroSdCardDeviceModel& model = implementation;

        EXPECT_DEATH(model.OpenFile("/logs/session.bin"), ".*");
        EXPECT_DEATH(model.CloseFile(), ".*");
    }

    TEST(MicroSdCardDeviceModelTest, InitializeMarksInitialized)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::SpiService::MicroSdCardDeviceModel implementation{
            assertion, log, strings };

        EXPECT_FALSE(implementation.IsInitialized());
        implementation.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
    }
}

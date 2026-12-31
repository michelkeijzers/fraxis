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
    TEST(MicroSdCardDeviceModelTest, StoresConfigurationAndPins)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::SpiService::MicroSdCardDeviceModel implementation{ assertion, log, strings };
        M50::SpiService::IMicroSdCardDeviceModel& model = implementation;

        EXPECT_EQ(model.GetSpiPort(), 0);
        EXPECT_EQ(model.GetCsPin(), 0);
        EXPECT_EQ(model.GetMosiPin(), 0);
        EXPECT_EQ(model.GetMisoPin(), 0);
        EXPECT_EQ(model.GetSclkPin(), 0);
        EXPECT_EQ(model.GetFrequency(), 0U);
        model.SetSpiPort(2);
        model.SetCsPin(15);
        model.SetMosiPin(11);
        model.SetMisoPin(13);
        model.SetSclkPin(12);
        model.SetFrequency(1'000'000);
        EXPECT_EQ(model.GetSpiPort(), 2);
        EXPECT_EQ(model.GetCsPin(), 15);
        EXPECT_EQ(model.GetMosiPin(), 11);
        EXPECT_EQ(model.GetMisoPin(), 13);
        EXPECT_EQ(model.GetSclkPin(), 12);
        EXPECT_EQ(model.GetFrequency(), 1'000'000U);
    }

    TEST(MicroSdCardDeviceModelTest, WritesReadsSeeksAndDeletesFiles)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::SpiService::MicroSdCardDeviceModel implementation{ assertion, log, strings };
        M50::SpiService::IMicroSdCardDeviceModel& model = implementation;

        implementation.Initialize();
        EXPECT_TRUE(model.IsMounted());
        (void)model.DeleteFile("/apps/unit_test.bin");

        EXPECT_TRUE(model.OpenFile("/apps/unit_test.bin"));
        const std::array<uint8_t, 4> writtenData{ 1, 2, 3, 4 };
        size_t bytesWritten = 0;
        EXPECT_TRUE(model.WriteFile(writtenData.data(), writtenData.size(), &bytesWritten));
        EXPECT_EQ(bytesWritten, writtenData.size());
        EXPECT_EQ(model.GetFileSize(), writtenData.size());
        EXPECT_TRUE(model.CloseFile());

        EXPECT_TRUE(model.FileExists("/apps/unit_test.bin"));

        EXPECT_TRUE(model.OpenFile("/apps/unit_test.bin"));
        std::array<uint8_t, 4> readData{};
        size_t bytesRead = 0;
        EXPECT_TRUE(model.ReadFile(readData.data(), readData.size(), &bytesRead));
        EXPECT_EQ(bytesRead, readData.size());
        EXPECT_EQ(readData, writtenData);

        EXPECT_TRUE(model.SeekFile(2, 0));
        std::array<uint8_t, 2> tail{};
        EXPECT_TRUE(model.ReadFile(tail.data(), tail.size(), &bytesRead));
        EXPECT_EQ(bytesRead, 2U);
        EXPECT_EQ(tail[0], 3);
        EXPECT_EQ(tail[1], 4);
        EXPECT_TRUE(model.CloseFile());

        EXPECT_TRUE(model.DeleteFile("/apps/unit_test.bin"));
        EXPECT_FALSE(model.FileExists("/apps/unit_test.bin"));
    }

    TEST(MicroSdCardDeviceModelTest, OpenCreatesMissingFileAndDeleteFailsWhenMissing)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::SpiService::MicroSdCardDeviceModel implementation{ assertion, log, strings };
        M50::SpiService::IMicroSdCardDeviceModel& model = implementation;
        implementation.Initialize();
        (void)model.DeleteFile("/apps/unit_created.bin");

        EXPECT_TRUE(model.OpenFile("/apps/unit_created.bin"));
        EXPECT_TRUE(model.CloseFile());
        EXPECT_TRUE(model.FileExists("/apps/unit_created.bin"));
        EXPECT_TRUE(model.DeleteFile("/apps/unit_created.bin"));
        EXPECT_FALSE(model.DeleteFile("/apps/unit_created.bin"));
        EXPECT_FALSE(model.FileExists("/apps/unit_created.bin"));
    }

    TEST(MicroSdCardDeviceModelTest, ReadWriteAndSeekFailWithoutOpenFile)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::SpiService::MicroSdCardDeviceModel implementation{ assertion, log, strings };
        M50::SpiService::IMicroSdCardDeviceModel& model = implementation;
        implementation.Initialize();

        std::array<uint8_t, 2> buffer{};
        size_t bytes = 42;
        EXPECT_FALSE(model.ReadFile(buffer.data(), buffer.size(), &bytes));
        EXPECT_EQ(bytes, 0U);
        EXPECT_FALSE(model.ReadFile(buffer.data(), buffer.size(), nullptr));
        bytes = 42;
        EXPECT_FALSE(model.WriteFile(buffer.data(), buffer.size(), &bytes));
        EXPECT_EQ(bytes, 0U);
        EXPECT_FALSE(model.SeekFile(0, 0));
        EXPECT_EQ(model.GetFileSize(), 0U);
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

    TEST(MicroSdCardDeviceModelTest, InitializeMarksInitializedAndMounted)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M50::SpiService::MicroSdCardDeviceModel implementation{
            assertion, log, strings };

        EXPECT_FALSE(implementation.IsInitialized());
        EXPECT_FALSE(implementation.IsMounted());
        implementation.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
        EXPECT_TRUE(implementation.IsMounted());
    }
}

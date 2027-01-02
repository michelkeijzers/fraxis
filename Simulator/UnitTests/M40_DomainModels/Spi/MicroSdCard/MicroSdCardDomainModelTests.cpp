// @file MicroSdCardDomainModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "../../../../../main/M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M40TestDoubles.hpp"

namespace M40::MicroSdCardTests
{
    class Fixture
    {
    public:
        Fixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            domainModel{ deviceModel, sdDeviceModel, assertion, log }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestMicroSdCardDeviceModel sdDeviceModel;
        M40::SpiService::MicroSdCardDomainModel domainModel;
    };

    TEST(MicroSdCardDomainModelTest, InitializeSetsInitializedFlag)
    {
        Fixture fixture;

        EXPECT_FALSE(fixture.domainModel.IsInitialized());
        fixture.domainModel.Initialize();
        EXPECT_TRUE(fixture.domainModel.IsInitialized());
        EXPECT_EQ(&fixture.domainModel.GetMicroSdCardDeviceModel(),
            &fixture.sdDeviceModel);
    }

    TEST(MicroSdCardDomainModelTest, IsMountedForwardsDeviceModelState)
    {
        Fixture fixture;

        fixture.sdDeviceModel.mounted = true;
        EXPECT_TRUE(fixture.domainModel.IsMounted());
        fixture.sdDeviceModel.mounted = false;
        EXPECT_FALSE(fixture.domainModel.IsMounted());
    }

    TEST(MicroSdCardDomainModelTest, GetDirtyMarksAndClearsDirtyState)
    {
        Fixture fixture;

        EXPECT_FALSE(fixture.domainModel.GetDirty().IsDirty());
        fixture.domainModel.GetDirty().MarkDirty();
        EXPECT_TRUE(fixture.domainModel.GetDirty().IsDirty());
        fixture.domainModel.GetDirty().ClearDirty();
        EXPECT_FALSE(fixture.domainModel.GetDirty().IsDirty());
    }

    TEST(MicroSdCardDomainModelTest, OpenAndCloseForwardPathAndResult)
    {
        Fixture fixture;
        fixture.sdDeviceModel.openFileResult = true;
        fixture.sdDeviceModel.closeFileResult = true;

        EXPECT_TRUE(fixture.domainModel.OpenFile("/sound.wav"));
        EXPECT_EQ(fixture.sdDeviceModel.lastPath, "/sound.wav");
        EXPECT_TRUE(fixture.domainModel.CloseFile());

        fixture.sdDeviceModel.openFileResult = false;
        fixture.sdDeviceModel.closeFileResult = false;
        EXPECT_FALSE(fixture.domainModel.OpenFile("/other.wav"));
        EXPECT_FALSE(fixture.domainModel.CloseFile());
    }

    TEST(MicroSdCardDomainModelTest, ReadFileForwardsArgumentsAndResult)
    {
        Fixture fixture;
        uint8_t buffer[4]{};
        size_t bytesRead = 0;
        fixture.sdDeviceModel.readFileResult = true;
        fixture.sdDeviceModel.bytesReadValue = 3;

        EXPECT_TRUE(fixture.domainModel.ReadFile(buffer, sizeof(buffer), &bytesRead));
        EXPECT_EQ(fixture.sdDeviceModel.lastReadLength, sizeof(buffer));
        EXPECT_EQ(bytesRead, 3U);

        fixture.sdDeviceModel.readFileResult = false;
        EXPECT_FALSE(fixture.domainModel.ReadFile(buffer, 2, &bytesRead));
        EXPECT_EQ(fixture.sdDeviceModel.lastReadLength, 2U);
    }

    TEST(MicroSdCardDomainModelTest, WriteFileForwardsDataAndMarksDirtyOnlyOnSuccess)
    {
        Fixture fixture;
        const uint8_t buffer[] = { 1, 2, 3 };
        size_t bytesWritten = 0;

        fixture.sdDeviceModel.writeFileResult = false;
        EXPECT_FALSE(fixture.domainModel.WriteFile(
            buffer, sizeof(buffer), &bytesWritten));
        EXPECT_FALSE(fixture.domainModel.GetDirty().IsDirty());
        EXPECT_EQ(fixture.sdDeviceModel.lastWritten,
            (std::vector<uint8_t>{ 1, 2, 3 }));

        fixture.sdDeviceModel.writeFileResult = true;
        fixture.sdDeviceModel.bytesWrittenValue = 3;
        EXPECT_TRUE(fixture.domainModel.WriteFile(
            buffer, sizeof(buffer), &bytesWritten));
        EXPECT_EQ(bytesWritten, 3U);
        EXPECT_TRUE(fixture.domainModel.GetDirty().IsDirty());

        fixture.domainModel.GetDirty().ClearDirty();
        fixture.sdDeviceModel.writeFileResult = false;
        EXPECT_FALSE(fixture.domainModel.WriteFile(buffer, sizeof(buffer), nullptr));
        EXPECT_FALSE(fixture.domainModel.GetDirty().IsDirty());
    }

    TEST(MicroSdCardDomainModelTest, SeekFileForwardsArgumentsAndResult)
    {
        Fixture fixture;
        fixture.sdDeviceModel.seekFileResult = true;

        EXPECT_TRUE(fixture.domainModel.SeekFile(123, 2));
        EXPECT_EQ(fixture.sdDeviceModel.lastSeekOffset, 123U);
        EXPECT_EQ(fixture.sdDeviceModel.lastSeekOrigin, 2);

        fixture.sdDeviceModel.seekFileResult = false;
        EXPECT_FALSE(fixture.domainModel.SeekFile(0, 0));
    }

    TEST(MicroSdCardDomainModelTest, FileSizeExistsAndDeleteAreForwarded)
    {
        Fixture fixture;
        fixture.sdDeviceModel.fileSize = 4096;
        fixture.sdDeviceModel.fileExistsResult = true;
        fixture.sdDeviceModel.deleteFileResult = true;

        EXPECT_EQ(fixture.domainModel.GetFileSize(), 4096U);

        EXPECT_TRUE(fixture.domainModel.FileExists("/a.wav"));
        EXPECT_EQ(fixture.sdDeviceModel.lastPath, "/a.wav");

        EXPECT_TRUE(fixture.domainModel.DeleteFile("/b.wav"));
        EXPECT_EQ(fixture.sdDeviceModel.lastPath, "/b.wav");

        fixture.sdDeviceModel.fileExistsResult = false;
        fixture.sdDeviceModel.deleteFileResult = false;
        EXPECT_FALSE(fixture.domainModel.FileExists("/c.wav"));
        EXPECT_FALSE(fixture.domainModel.DeleteFile("/d.wav"));
    }

    TEST(MicroSdCardDomainModelTest, ListFilesAppendsDeviceFiles)
    {
        Fixture fixture;
        fixture.sdDeviceModel.listedFiles = { "a.wav", "b.wav" };
        fixture.sdDeviceModel.listFilesResult = true;
        std::vector<std::string> files{ "existing.wav" };

        EXPECT_TRUE(fixture.domainModel.ListFiles(files));
        EXPECT_EQ(files,
            (std::vector<std::string>{ "existing.wav", "a.wav", "b.wav" }));

        fixture.sdDeviceModel.listFilesResult = false;
        EXPECT_FALSE(fixture.domainModel.ListFiles(files));
    }
}

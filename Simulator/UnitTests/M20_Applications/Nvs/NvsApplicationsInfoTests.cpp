// @file NvsApplicationsInfoTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../../../main/M20_Applications/Nvs/NvsApplicationsInfo.hpp"
#include "../TestSupport.hpp"
#include <array>
#include <cstdint>
#include <vector>

namespace M20::NvsTests
{
    class NvsApplicationsInfoTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestAssert assertion;
        M20::UnitTests::MockNvsService nvs;
        M20::Nvs::NvsApplicationsInfo info{ nvs, assertion };
    };

    TEST_F(NvsApplicationsInfoTest, KeysAndNamespaceAreStable)
    {
        EXPECT_EQ(M20::Nvs::NvsApplicationsInfo::NAMESPACE, "apps_info");
        EXPECT_EQ(M20::Nvs::NvsApplicationsInfo::FAVORITES_KEY, "favorites");
        EXPECT_EQ(
            M20::Nvs::NvsApplicationsInfo::NUMBER_OF_TIMES_STARTED_KEY,
            "nr_of_times_sta");
        EXPECT_EQ(
            M20::Nvs::NvsApplicationsInfo::LAST_START_TIMES_KEY,
            "last_start_tims");
    }

    TEST_F(NvsApplicationsInfoTest, DefaultsAreZero)
    {
        for (uint16_t index = 0; index < 4; ++index)
        {
            EXPECT_FALSE(info.GetFavorite(index));
            EXPECT_EQ(info.GetNumberOfTimesStarted(index), 0);
            EXPECT_EQ(info.GetLastStartTime(index), 0U);
        }
        EXPECT_TRUE(assertion.lastIsTrueCondition);
    }

    TEST_F(NvsApplicationsInfoTest, ReadLoadsStoredBlobs)
    {
        using Index = uint16_t;
        nvs.blobValues[M20::Nvs::NvsApplicationsInfo::FAVORITES_KEY] =
            M20::UnitTests::MockNvsService::ToBytes(
                std::array<bool, 4>{ true, false, true, false });
        nvs.blobValues[
            M20::Nvs::NvsApplicationsInfo::NUMBER_OF_TIMES_STARTED_KEY] =
            M20::UnitTests::MockNvsService::ToBytes(
                std::array<uint16_t, 4>{ 10, 20, 30, 40 });
        nvs.blobValues[M20::Nvs::NvsApplicationsInfo::LAST_START_TIMES_KEY] =
            M20::UnitTests::MockNvsService::ToBytes(
                std::array<uint32_t, 4>{ 100, 200, 300, 400 });

        info.Read();

        EXPECT_EQ(nvs.currentNamespace,
            M20::Nvs::NvsApplicationsInfo::NAMESPACE);
        EXPECT_EQ(nvs.namespaces.size(), 1U);
        EXPECT_EQ(nvs.closeCalls, 1);
        EXPECT_EQ(nvs.commitAndCloseCalls, 0);
        EXPECT_EQ(nvs.readBlobCalls, 3);

        EXPECT_TRUE(info.GetFavorite(0));
        EXPECT_FALSE(info.GetFavorite(1));
        EXPECT_TRUE(info.GetFavorite(2));

        EXPECT_EQ(info.GetNumberOfTimesStarted(0), 10);
        EXPECT_EQ(info.GetNumberOfTimesStarted(1), 20);
        EXPECT_EQ(info.GetNumberOfTimesStarted(2), 30);

        EXPECT_EQ(info.GetLastStartTime(0), 100U);
        EXPECT_EQ(info.GetLastStartTime(1), 200U);
        EXPECT_EQ(info.GetLastStartTime(2), 300U);

        // A successful read does not write the blob back.
        EXPECT_EQ(nvs.writeBlobCalls, 0);
        EXPECT_TRUE(nvs.writtenBlobKeys.empty());
        EXPECT_EQ(assertion.equalsCalls, 0);
        (void)sizeof(Index);
    }

    TEST_F(NvsApplicationsInfoTest, ReadWithMissingBlobsKeepsDefaults)
    {
        info.Read();

        EXPECT_EQ(nvs.currentNamespace,
            M20::Nvs::NvsApplicationsInfo::NAMESPACE);
        EXPECT_EQ(nvs.closeCalls, 0);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(nvs.readBlobCalls, 3);
        // Missing blobs are written back with the full array sizes.
        EXPECT_EQ(nvs.writeBlobCalls, 3);
        ASSERT_EQ(nvs.writtenBlobLengths.size(), 3U);
        EXPECT_EQ(nvs.writtenBlobLengths[0], sizeof(std::array<bool, 4>));
        EXPECT_EQ(nvs.writtenBlobLengths[1], sizeof(std::array<uint16_t, 4>));
        EXPECT_EQ(nvs.writtenBlobLengths[2], sizeof(std::array<uint32_t, 4>));
        EXPECT_EQ(assertion.equalsCalls, 0);

        for (uint16_t index = 0; index < 4; ++index)
        {
            EXPECT_FALSE(info.GetFavorite(index));
            EXPECT_EQ(info.GetNumberOfTimesStarted(index), 0);
            EXPECT_EQ(info.GetLastStartTime(index), 0U);
        }
    }

    TEST_F(NvsApplicationsInfoTest, ReadWithShorterBlobsRewritesFullValues)
    {
        using Info = M20::Nvs::NvsApplicationsInfo;
        nvs.blobValues[Info::FAVORITES_KEY] = { 1 };
        nvs.blobValues[Info::NUMBER_OF_TIMES_STARTED_KEY] = { 1, 0 };
        nvs.blobValues[Info::LAST_START_TIMES_KEY] = { 1, 0, 0, 0 };

        info.Read();

        EXPECT_EQ(nvs.currentNamespace, Info::NAMESPACE);
        EXPECT_EQ(nvs.closeCalls, 0);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(nvs.readBlobCalls, 3);
        EXPECT_EQ(nvs.writeBlobCalls, 3);
        ASSERT_EQ(nvs.writtenBlobKeys.size(), 3U);
        EXPECT_EQ(nvs.writtenBlobKeys[0], Info::FAVORITES_KEY);
        EXPECT_EQ(nvs.writtenBlobKeys[1], Info::NUMBER_OF_TIMES_STARTED_KEY);
        EXPECT_EQ(nvs.writtenBlobKeys[2], Info::LAST_START_TIMES_KEY);
        ASSERT_EQ(nvs.writtenBlobLengths.size(), 3U);
        EXPECT_EQ(nvs.writtenBlobLengths[0], sizeof(std::array<bool, 4>));
        EXPECT_EQ(nvs.writtenBlobLengths[1], sizeof(std::array<uint16_t, 4>));
        EXPECT_EQ(nvs.writtenBlobLengths[2], sizeof(std::array<uint32_t, 4>));
        EXPECT_EQ(assertion.equalsCalls, 0);

        nvs.writtenBlobKeys.clear();
        info.Sync();
        EXPECT_TRUE(nvs.writtenBlobKeys.empty());
        EXPECT_EQ(nvs.commitAndCloseCalls, 2);
    }

    TEST_F(NvsApplicationsInfoTest, ReadWithLongerBlobsRewritesFullValues)
    {
        using Info = M20::Nvs::NvsApplicationsInfo;
        nvs.blobValues[Info::FAVORITES_KEY] =
            std::vector<uint8_t>(sizeof(std::array<bool, 4>) + 1, 0);
        nvs.blobValues[Info::NUMBER_OF_TIMES_STARTED_KEY] =
            std::vector<uint8_t>(sizeof(std::array<uint16_t, 4>) + 1, 0);
        nvs.blobValues[Info::LAST_START_TIMES_KEY] =
            std::vector<uint8_t>(sizeof(std::array<uint32_t, 4>) + 1, 0);

        info.Read();

        EXPECT_EQ(nvs.readBlobCalls, 3);
        EXPECT_EQ(nvs.writeBlobCalls, 3);
        EXPECT_EQ(nvs.closeCalls, 0);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        ASSERT_EQ(nvs.writtenBlobLengths.size(), 3U);
        EXPECT_EQ(nvs.writtenBlobLengths[0], sizeof(std::array<bool, 4>));
        EXPECT_EQ(nvs.writtenBlobLengths[1], sizeof(std::array<uint16_t, 4>));
        EXPECT_EQ(nvs.writtenBlobLengths[2], sizeof(std::array<uint32_t, 4>));
        EXPECT_EQ(assertion.equalsCalls, 0);
    }

    TEST_F(NvsApplicationsInfoTest, SetFavoriteWritesOnlyOnChange)
    {
        info.SetFavorite(1, true);
        EXPECT_TRUE(info.GetFavorite(1));

        info.Sync();
        EXPECT_EQ(nvs.currentNamespace,
            M20::Nvs::NvsApplicationsInfo::NAMESPACE);
        EXPECT_EQ(nvs.writtenBlobKeys.size(), 1U);
        EXPECT_EQ(nvs.writtenBlobKeys[0],
            M20::Nvs::NvsApplicationsInfo::FAVORITES_KEY);
        ASSERT_EQ(nvs.writtenBlobLengths.size(), 1U);
        EXPECT_EQ(nvs.writtenBlobLengths[0], sizeof(std::array<bool, 4>));
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);

        info.SetFavorite(1, true);
        info.Sync();
        EXPECT_EQ(nvs.writtenBlobKeys.size(), 1U);
        EXPECT_EQ(nvs.commitAndCloseCalls, 2);

        info.SetFavorite(1, false);
        info.Sync();
        EXPECT_EQ(nvs.writtenBlobKeys.size(), 2U);
        ASSERT_EQ(nvs.writtenBlobLengths.size(), 2U);
        EXPECT_EQ(nvs.writtenBlobLengths[1], sizeof(std::array<bool, 4>));
        EXPECT_EQ(nvs.commitAndCloseCalls, 3);
        EXPECT_FALSE(info.GetFavorite(1));
    }

    TEST_F(NvsApplicationsInfoTest, IncreaseNumberOfTimesStartedTracksChanges)
    {
        info.IncreaseNumberOfTimesStarted(0);
        info.IncreaseNumberOfTimesStarted(0);

        EXPECT_EQ(info.GetNumberOfTimesStarted(0), 2);
        info.Sync();
        ASSERT_EQ(nvs.writtenBlobKeys.size(), 1U);
        EXPECT_EQ(nvs.writtenBlobKeys[0],
            M20::Nvs::NvsApplicationsInfo::NUMBER_OF_TIMES_STARTED_KEY);
        ASSERT_EQ(nvs.writtenBlobLengths.size(), 1U);
        EXPECT_EQ(nvs.writtenBlobLengths[0], sizeof(std::array<uint16_t, 4>));

        nvs.writtenBlobKeys.clear();
        info.IncreaseNumberOfTimesStarted(0);
        info.Sync();
        EXPECT_EQ(nvs.writtenBlobKeys.size(), 1U);
    }

    TEST_F(NvsApplicationsInfoTest, IncreaseNumberOfTimesStartedSaturates)
    {
        nvs.blobValues[
            M20::Nvs::NvsApplicationsInfo::NUMBER_OF_TIMES_STARTED_KEY] =
            M20::UnitTests::MockNvsService::ToBytes(
                std::array<uint16_t, 4>{ 0xFFFF, 0, 0, 0 });
        info.Read();
        nvs.writtenBlobKeys.clear();

        info.IncreaseNumberOfTimesStarted(0);
        EXPECT_EQ(info.GetNumberOfTimesStarted(0), 0xFFFF);

        info.Sync();
        EXPECT_TRUE(nvs.writtenBlobKeys.empty());

        info.IncreaseNumberOfTimesStarted(1);
        EXPECT_EQ(info.GetNumberOfTimesStarted(1), 1);
        info.Sync();
        ASSERT_EQ(nvs.writtenBlobKeys.size(), 1U);
        EXPECT_EQ(nvs.writtenBlobKeys[0],
            M20::Nvs::NvsApplicationsInfo::NUMBER_OF_TIMES_STARTED_KEY);
    }

    TEST_F(NvsApplicationsInfoTest, SetLastStartTimeWritesOnlyOnChange)
    {
        info.SetLastStartTime(2, 1234);
        EXPECT_EQ(info.GetLastStartTime(2), 1234U);

        info.Sync();
        ASSERT_EQ(nvs.writtenBlobKeys.size(), 1U);
        EXPECT_EQ(nvs.writtenBlobKeys[0],
            M20::Nvs::NvsApplicationsInfo::LAST_START_TIMES_KEY);
        ASSERT_EQ(nvs.writtenBlobLengths.size(), 1U);
        EXPECT_EQ(nvs.writtenBlobLengths[0], sizeof(std::array<uint32_t, 4>));

        nvs.writtenBlobKeys.clear();
        info.SetLastStartTime(2, 1234);
        info.Sync();
        EXPECT_TRUE(nvs.writtenBlobKeys.empty());

        info.SetLastStartTime(2, 4321);
        EXPECT_EQ(info.GetLastStartTime(2), 4321U);
        info.Sync();
        ASSERT_EQ(nvs.writtenBlobKeys.size(), 1U);
    }

    TEST_F(NvsApplicationsInfoTest, SyncWithoutChangesOnlyCommits)
    {
        info.Sync();

        EXPECT_EQ(nvs.currentNamespace,
            M20::Nvs::NvsApplicationsInfo::NAMESPACE);
        EXPECT_EQ(nvs.writeBlobCalls, 0);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
    }

    TEST_F(NvsApplicationsInfoTest, ReadWithFailedBlobReadLogsAndWritesDefaults)
    {
        M90::UnitTests::TestLog log;
        M20::Nvs::NvsApplicationsInfo loggedInfo{ nvs, assertion, &log };
        nvs.readError = ESP_FAIL;

        loggedInfo.Read();

        EXPECT_EQ(nvs.readBlobCalls, 3);
        EXPECT_EQ(nvs.writeBlobCalls, 3);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(log.lastText, "Failed to read LastStartTimes.");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
        EXPECT_EQ(loggedInfo.GetNumberOfTimesStarted(0), 0);
    }

    TEST_F(NvsApplicationsInfoTest, ReadWithFailedWriteKeepsDirtyAndSyncRetries)
    {
        M90::UnitTests::TestLog log;
        M20::Nvs::NvsApplicationsInfo loggedInfo{ nvs, assertion, &log };
        nvs.writeError = ESP_FAIL;

        loggedInfo.Read();

        EXPECT_EQ(nvs.readBlobCalls, 3);
        EXPECT_EQ(nvs.writeBlobCalls, 3);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(log.lastText, "Failed to write LastStartTimes.");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);

        nvs.writtenBlobKeys.clear();
        nvs.writeError = ESP_OK;
        loggedInfo.Sync();

        EXPECT_EQ(nvs.writtenBlobKeys.size(), 3U);
        EXPECT_EQ(nvs.commitAndCloseCalls, 2);
    }

    TEST_F(NvsApplicationsInfoTest, SyncLogsErrorWhenBlobWriteFails)
    {
        M90::UnitTests::TestLog log;
        M20::Nvs::NvsApplicationsInfo loggedInfo{ nvs, assertion, &log };
        loggedInfo.SetFavorite(1, true);
        nvs.writeError = ESP_FAIL;

        loggedInfo.Sync();

        EXPECT_EQ(nvs.writeBlobCalls, 1);
        EXPECT_EQ(log.lastText, "Failed to sync favorites.");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);

        nvs.writeError = ESP_OK;
        loggedInfo.Sync();

        EXPECT_EQ(nvs.writeBlobCalls, 2);
        EXPECT_EQ(nvs.commitAndCloseCalls, 2);
    }

    TEST_F(NvsApplicationsInfoTest, SyncLogsErrorWhenCommitFails)
    {
        M90::UnitTests::TestLog log;
        M20::Nvs::NvsApplicationsInfo loggedInfo{ nvs, assertion, &log };
        nvs.commitAndCloseError = ESP_FAIL;

        loggedInfo.Sync();

        EXPECT_EQ(log.lastText, "Failed to commit ApplicationsInfo.");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }
}

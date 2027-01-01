// @file ApplicationsInfoTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../../../main/M20_Applications/Nvs/NvsApplicationsInfo.hpp"
#include "../TestSupport.hpp"
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace M20::ApplicationsTests
{
    namespace
    {
        class ThrowingApplicationsAssert
            : public M20::UnitTests::ThrowingAssert
        {
        };
    }

    class ApplicationsInfoTest : public ::testing::Test
    {
    protected:
        ApplicationsInfoTest()
        {
            M20::Applications::ApplicationsInfo::SetAssert(assertion);
            M20::Applications::ApplicationsInfo::SetNvsApplicationsInfo(info);
        }

        M90::UnitTests::TestAssert assertion;
        M20::UnitTests::MockNvsService nvs;
        M20::Nvs::NvsApplicationsInfo info{ nvs, assertion };
    };

    TEST_F(ApplicationsInfoTest, ConstantsMatchApplicationIds)
    {
        EXPECT_EQ(
            M20::Applications::ApplicationsInfo::NUMBER_OF_APPLICATIONS, 4);
        EXPECT_EQ(
            M20::Applications::ApplicationsInfo::GetNumberOfApplications(), 4);
        EXPECT_EQ(
            static_cast<uint8_t>(
                M20::Applications::EApplicationId::Count),
            4);
    }

    TEST_F(ApplicationsInfoTest, MetadataMatchesByIndexAndId)
    {
        using M20::Applications::ApplicationsInfo;
        using M20::Applications::EApplicationId;
        using M20::Applications::IApplication;

        EXPECT_TRUE(ApplicationsInfo::GetIdByIndex(0) == EApplicationId::Menu);
        EXPECT_TRUE(ApplicationsInfo::GetIdByIndex(1) == EApplicationId::Pong);
        EXPECT_TRUE(ApplicationsInfo::GetIdByIndex(2) == EApplicationId::AutoRun);
        EXPECT_TRUE(ApplicationsInfo::GetIdByIndex(3) ==
            EApplicationId::ColorPatterns);

        EXPECT_EQ(ApplicationsInfo::GetIndexById(EApplicationId::Menu), 0);
        EXPECT_EQ(ApplicationsInfo::GetIndexById(EApplicationId::Pong), 1);
        EXPECT_EQ(ApplicationsInfo::GetIndexById(EApplicationId::AutoRun), 2);
        EXPECT_EQ(ApplicationsInfo::GetIndexById(
            EApplicationId::ColorPatterns), 3);

        EXPECT_EQ(ApplicationsInfo::GetNameByIndex(0), "Menu");
        EXPECT_EQ(ApplicationsInfo::GetNameById(EApplicationId::Pong), "Pong");
        EXPECT_EQ(ApplicationsInfo::GetNameById(EApplicationId::AutoRun),
            "AutoRun");
        EXPECT_EQ(ApplicationsInfo::GetNameById(
            EApplicationId::ColorPatterns), "Color Patterns");

        EXPECT_TRUE(ApplicationsInfo::GetTypeByIndex(0) ==
            IApplication::EType::Menu);
        EXPECT_TRUE(ApplicationsInfo::GetTypeById(EApplicationId::Pong) ==
            IApplication::EType::Game);
        EXPECT_TRUE(ApplicationsInfo::GetTypeById(EApplicationId::AutoRun) ==
            IApplication::EType::Utility);
        EXPECT_TRUE(ApplicationsInfo::GetTypeById(
            EApplicationId::ColorPatterns) ==
            IApplication::EType::Demo);

        EXPECT_EQ(ApplicationsInfo::GetReleaseDateByIndex(0), 23424U);
        EXPECT_EQ(ApplicationsInfo::GetReleaseDateById(EApplicationId::Pong),
            23111U);
        EXPECT_EQ(
            ApplicationsInfo::GetReleaseDateById(EApplicationId::AutoRun),
            13424U);
        EXPECT_EQ(
            ApplicationsInfo::GetReleaseDateById(
                EApplicationId::ColorPatterns),
            10127U);
    }

    TEST_F(ApplicationsInfoTest, TagsMatchByIndexAndId)
    {
        using M20::Applications::ApplicationsInfo;
        using M20::Applications::EApplicationId;
        using M20::Applications::IApplication;

        const auto menuTags =
            ApplicationsInfo::GetTagsByIndex(0);
        EXPECT_TRUE(menuTags.empty());

        const auto pongTags =
            ApplicationsInfo::GetTagsById(EApplicationId::Pong);
        ASSERT_EQ(pongTags.size(), 8U);
        EXPECT_TRUE(pongTags[0] == IApplication::ETag::Arcade);
        EXPECT_TRUE(pongTags[1] == IApplication::ETag::Interactive);
        EXPECT_TRUE(pongTags[2] == IApplication::ETag::TimeBased);
        EXPECT_TRUE(pongTags[3] == IApplication::ETag::TwoPlayers);
        EXPECT_TRUE(pongTags[4] == IApplication::ETag::DualMatrix);
        EXPECT_TRUE(pongTags[5] == IApplication::ETag::Ball);
        EXPECT_TRUE(pongTags[6] == IApplication::ETag::Bounce);
        EXPECT_TRUE(pongTags[7] == IApplication::ETag::Famous);

        const auto autoRunTags =
            ApplicationsInfo::GetTagsByIndex(2);
        ASSERT_EQ(autoRunTags.size(), 2U);
        EXPECT_TRUE(autoRunTags[0] == IApplication::ETag::LedStrips);
        EXPECT_TRUE(autoRunTags[1] == IApplication::ETag::Continuous);

        const auto colorPatternTags =
            ApplicationsInfo::GetTagsByIndex(3);
        ASSERT_EQ(colorPatternTags.size(), 3U);
        EXPECT_TRUE(colorPatternTags[0] == IApplication::ETag::LedStrips);
        EXPECT_TRUE(colorPatternTags[1] == IApplication::ETag::Displays);
        EXPECT_TRUE(colorPatternTags[2] == IApplication::ETag::Interactive);
    }

    TEST_F(ApplicationsInfoTest, NvsBackedValuesAreReturnedByIndex)
    {
        using M20::Applications::ApplicationsInfo;

        info.SetFavorite(0, true);
        info.SetFavorite(2, true);
        info.IncreaseNumberOfTimesStarted(1);
        info.IncreaseNumberOfTimesStarted(1);
        info.SetLastStartTime(2, 555);

        EXPECT_TRUE(ApplicationsInfo::GetFavoriteByIndex(0));
        EXPECT_FALSE(ApplicationsInfo::GetFavoriteByIndex(1));
        EXPECT_TRUE(ApplicationsInfo::GetFavoriteByIndex(2));
        EXPECT_TRUE(ApplicationsInfo::GetFavoriteById(
            M20::Applications::EApplicationId::Menu));
        EXPECT_FALSE(ApplicationsInfo::GetFavoriteById(
            M20::Applications::EApplicationId::Pong));
        EXPECT_TRUE(ApplicationsInfo::GetFavoriteById(
            M20::Applications::EApplicationId::AutoRun));

        EXPECT_EQ(ApplicationsInfo::GetNumberOfStartsByIndex(0), 0);
        EXPECT_EQ(ApplicationsInfo::GetNumberOfStartsByIndex(1), 2);
        EXPECT_EQ(
            ApplicationsInfo::GetNumberOfStartsById(
                M20::Applications::EApplicationId::Pong),
            2);

        EXPECT_EQ(ApplicationsInfo::GetLastStartTimeByIndex(2), 555U);
        EXPECT_EQ(
            ApplicationsInfo::GetLastStartTimeById(
                M20::Applications::EApplicationId::AutoRun),
            555U);
    }

    TEST_F(ApplicationsInfoTest, InvalidIdReportsAssertFailure)
    {
        ThrowingApplicationsAssert throwingAssert;
        M20::Applications::ApplicationsInfo::SetAssert(throwingAssert);

        EXPECT_THROW(
            (void)M20::Applications::ApplicationsInfo::GetIndexById(
                M20::Applications::EApplicationId::Count),
            std::runtime_error);
        EXPECT_EQ(throwingAssert.failCalls, 1);

        M20::Applications::ApplicationsInfo::SetAssert(assertion);
    }
}

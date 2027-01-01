// @file ApplicationSelectionStatesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../TestDoubles.hpp"
#include "../../../../main/M27_Menu/States/ApplicationSelectionStates.hpp"

#include <vector>

namespace M27::ApplicationSelectionStatesTests
{
    using namespace M27::MenuTests;
    using M20::Applications::Application;
    using M27::States::ApplicationSelectionStates;

    TEST(ApplicationSelectionStatesTest, AccessorsForwardToNvsMenu)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();

        selection.SetSelectedApplicationIndex(2);
        EXPECT_EQ(selection.GetSelectedApplicationIndex(), 2);
        EXPECT_EQ(fixture.nvsMenu.lastSelectedApplicationIndex, 2);

        selection.SetSelectedTagIndex(3);
        EXPECT_EQ(selection.GetSelectedTagIndex(), 3);
        EXPECT_EQ(fixture.nvsMenu.lastSelectedTagIndex, 3);

        selection.SetSelectedViewMode(
            ApplicationSelectionStates::EViewMode::MostUsed);
        EXPECT_EQ(
            selection.GetSelectedViewMode(),
            ApplicationSelectionStates::EViewMode::MostUsed);
        EXPECT_EQ(
            fixture.nvsMenu.lastSelectedViewModeIndex,
            static_cast<uint8_t>(ApplicationSelectionStates::EViewMode::MostUsed));

        selection.SetSelectedApplicationType(Application::EType::Utility);
        EXPECT_EQ(selection.GetSelectedApplicationType(), Application::EType::Utility);
        EXPECT_EQ(
            fixture.nvsMenu.lastSelectedApplicationTypeIndex,
            static_cast<uint8_t>(Application::EType::Utility));
    }

    TEST(ApplicationSelectionStatesTest, ViewModeModificationWrapsAround)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();

        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::All);
        selection.ModifySelectedViewMode(false);
        EXPECT_EQ(
            selection.GetSelectedViewMode(),
            ApplicationSelectionStates::EViewMode::Random);

        selection.ModifySelectedViewMode(true);
        EXPECT_EQ(
            selection.GetSelectedViewMode(),
            ApplicationSelectionStates::EViewMode::All);

        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::Random);
        selection.ModifySelectedViewMode(true);
        EXPECT_EQ(
            selection.GetSelectedViewMode(),
            ApplicationSelectionStates::EViewMode::All);
    }

    TEST(ApplicationSelectionStatesTest, ApplicationTypeModificationWrapsAround)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();

        selection.SetSelectedApplicationType(Application::EType::Game);
        selection.ModifySelectedApplicationType(false);
        EXPECT_EQ(selection.GetSelectedApplicationType(), Application::EType::Utility);

        selection.ModifySelectedApplicationType(true);
        EXPECT_EQ(selection.GetSelectedApplicationType(), Application::EType::Game);
    }

    TEST(ApplicationSelectionStatesTest, FilterSelectableTagsDependsOnApplicationType)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();

        selection.SetSelectedApplicationType(Application::EType::Game);
        selection.FilterSelectableTags();
        auto tags = selection.GetSelectableTags();
        ASSERT_EQ(tags.size(), 8U);
        EXPECT_EQ(tags[0], Application::ETag::Arcade);
        EXPECT_EQ(tags[1], Application::ETag::Interactive);
        EXPECT_EQ(tags[7], Application::ETag::Famous);

        selection.SetSelectedApplicationType(Application::EType::Utility);
        selection.FilterSelectableTags();
        tags = selection.GetSelectableTags();
        ASSERT_EQ(tags.size(), 2U);
        EXPECT_EQ(tags[0], Application::ETag::LedStrips);
        EXPECT_EQ(tags[1], Application::ETag::Continuous);

        selection.SetSelectedApplicationType(Application::EType::Demo);
        selection.FilterSelectableTags();
        tags = selection.GetSelectableTags();
        ASSERT_EQ(tags.size(), 3U);
        EXPECT_EQ(tags[0], Application::ETag::LedStrips);
        EXPECT_EQ(tags[1], Application::ETag::Displays);
        EXPECT_EQ(tags[2], Application::ETag::Interactive);
    }

    TEST(ApplicationSelectionStatesTest, FilterApplicationsByType)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();

        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::All);
        selection.SetSelectedApplicationType(Application::EType::Game);
        selection.FilterSelectableApplications();
        EXPECT_EQ(
            selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 1 }));

        selection.SetSelectedApplicationType(Application::EType::Utility);
        selection.FilterSelectableApplications();
        EXPECT_EQ(
            selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 2 }));

        selection.SetSelectedApplicationType(Application::EType::Demo);
        selection.FilterSelectableApplications();
        EXPECT_EQ(
            selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 3 }));
    }

    TEST(ApplicationSelectionStatesTest, FavoritesViewModeUsesNvsFavorites)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();

        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::Favorites);
        selection.SetSelectedApplicationType(Application::EType::Game);
        selection.FilterSelectableApplications();
        EXPECT_TRUE(selection.GetSelectableApplicationIndices().empty());

        fixture.applicationsInfo.SetFavorite(1, true);
        selection.FilterSelectableApplications();
        EXPECT_EQ(
            selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 1 }));

        fixture.applicationsInfo.SetFavorite(1, false);
        selection.FilterSelectableApplications();
        EXPECT_TRUE(selection.GetSelectableApplicationIndices().empty());
    }

    TEST(ApplicationSelectionStatesTest, TagViewModeFiltersBySelectedTag)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();

        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::Tag);
        selection.SetSelectedApplicationType(Application::EType::Game);
        selection.FilterSelectableTags();
        selection.SetSelectedTagIndex(0);
        selection.FilterSelectableApplications();
        EXPECT_EQ(
            selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 1 }));

        selection.SetSelectedApplicationType(Application::EType::Utility);
        selection.FilterSelectableTags();
        selection.SetSelectedTagIndex(1);
        selection.FilterSelectableApplications();
        EXPECT_EQ(
            selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 2 }));
    }

    TEST(ApplicationSelectionStatesTest, OutOfRangeTagIndexDoesNotReadSelectableTags)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();

        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::Tag);
        selection.SetSelectedApplicationType(Application::EType::Game);
        selection.FilterSelectableTags();
        ASSERT_EQ(selection.GetSelectableTags().size(), 8U);

        selection.SetSelectedTagIndex(8);
        selection.FilterSelectableApplications();

        EXPECT_TRUE(selection.GetSelectableApplicationIndices().empty());
    }

    TEST(ApplicationSelectionStatesTest, RegularViewModesIncludeAllApplicationsOfType)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();
        const std::vector<ApplicationSelectionStates::EViewMode> modes{
            ApplicationSelectionStates::EViewMode::All,
            ApplicationSelectionStates::EViewMode::Recent,
            ApplicationSelectionStates::EViewMode::MostUsed,
            ApplicationSelectionStates::EViewMode::Alphabetic,
            ApplicationSelectionStates::EViewMode::New,
            ApplicationSelectionStates::EViewMode::Random
        };

        selection.SetSelectedApplicationType(Application::EType::Game);
        for (const auto mode : modes)
        {
            selection.SetSelectedViewMode(mode);
            selection.FilterSelectableApplications();
            EXPECT_EQ(
                selection.GetSelectableApplicationIndices(),
                (std::vector<uint16_t>{ 1 }));
        }
    }

    TEST(ApplicationSelectionStatesTest, SortKeepsFilteredApplications)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();
        selection.SetSelectedApplicationType(Application::EType::Game);

        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::All);
        selection.FilterSelectableApplications();
        selection.SortSelectableApplications();
        EXPECT_EQ(
            selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 1 }));

        fixture.randomService.randomValue = 12345;
        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::Random);
        selection.FilterSelectableApplications();
        selection.SortSelectableApplications();
        EXPECT_EQ(
            selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 1 }));
    }

    TEST(ApplicationSelectionStatesTest, SortOrdersTwoApplicationsByNameAscending)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();
        const std::vector<ApplicationSelectionStates::EViewMode> modes{
            ApplicationSelectionStates::EViewMode::All,
            ApplicationSelectionStates::EViewMode::Alphabetic,
            ApplicationSelectionStates::EViewMode::Favorites,
            ApplicationSelectionStates::EViewMode::Tag
        };

        for (const auto mode : modes)
        {
            selection.SetSelectedViewMode(mode);
            selection.SetSelectableApplicationIndices({ 1, 2 });
            selection.SortSelectableApplications();
            EXPECT_EQ(
                selection.GetSelectableApplicationIndices(),
                (std::vector<uint16_t>{ 2, 1 }))
                << "view mode index " << static_cast<int>(mode);
        }
    }

    TEST(ApplicationSelectionStatesTest, FilterClampsSelectedApplicationIndex)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();
        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::All);

        selection.SetSelectedApplicationType(Application::EType::Game);
        selection.SetSelectedApplicationIndex(4);
        selection.FilterSelectableApplications();
        EXPECT_EQ(
            selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 1 }));
        EXPECT_EQ(selection.GetSelectedApplicationIndex(), 0);

        selection.SetSelectedApplicationIndex(1);
        selection.SetSelectedApplicationType(Application::EType::Tool);
        selection.FilterSelectableApplications();
        EXPECT_TRUE(selection.GetSelectableApplicationIndices().empty());
        EXPECT_EQ(selection.GetSelectedApplicationIndex(), 0);
    }

    TEST(ApplicationSelectionStatesTest, SetSelectableApplicationIndicesClampsSelectedIndex)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();
        selection.SetSelectableApplicationIndices({ 1, 2 });
        selection.SetSelectedApplicationIndex(1);

        selection.SetSelectableApplicationIndices({ 1 });
        EXPECT_EQ(selection.GetSelectedApplicationIndex(), 0);
    }
}

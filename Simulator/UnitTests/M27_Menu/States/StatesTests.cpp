// @file StatesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../TestDoubles.hpp"
#include "../../../../main/M27_Menu/States/States.hpp"

#include <chrono>

namespace M27::StatesTests
{
    using namespace M27::MenuTests;
    using namespace std::chrono;

    TEST(StatesTest, InitialStateIsWelcomeWithDefaultSelections)
    {
        StatesFixture fixture;

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S000_Welcome);
        EXPECT_EQ(fixture.states.GetSelectedHighscoreIndex(), 0);
        EXPECT_FALSE(fixture.states.GetSwapFavoriteStatus());
    }

    TEST(StatesTest, WelcomeStateAdvancesAfterTwoSeconds)
    {
        StatesFixture fixture;

        fixture.time.Advance(microseconds(1'999'999));
        EXPECT_FALSE(fixture.states.OnTimePassed());
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S000_Welcome);

        fixture.time.Advance(microseconds(1));
        EXPECT_TRUE(fixture.states.OnTimePassed());
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
    }

    TEST(StatesTest, JoystickDirectionsFromWelcomeMoveToTypeSelection)
    {
        StatesFixture fixture;
        fixture.states.OnJoystickDirectionChanged(
            M30::Types::EJoystickDirection::Up);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);

        StatesFixture downFixture;
        downFixture.states.OnJoystickDirectionChanged(
            M30::Types::EJoystickDirection::Down);
        EXPECT_EQ(
            downFixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
    }

    TEST(StatesTest, JoystickRightActsAsButtonPress)
    {
        StatesFixture fixture;
        fixture.states.OnJoystickDirectionChanged(
            M30::Types::EJoystickDirection::Right);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
    }

    TEST(StatesTest, SystemButtonOutsideApplicationModeReturnsHome)
    {
        StatesFixture fixture;
        fixture.GoToTypeSelection();
        fixture.GoToViewModeSelection();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S020_SelectViewMode);

        fixture.states.OnSystemButtonPressed();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
    }

    TEST(StatesTest, NavigationThroughStatesAndBackWithLeft)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S040_ApplicationMode);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectedApplicationMode(),
            M27::States::ApplicationModesStates::EApplicationMode::Start);

        fixture.states.OnJoystickLeft();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S030_SelectApplication);

        fixture.states.OnJoystickLeft();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S020_SelectViewMode);

        fixture.states.OnJoystickLeft();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
    }

    TEST(StatesTest, TagViewModeLeadsToTagSelection)
    {
        StatesFixture fixture;
        fixture.nvsMenu.lastSelectedViewModeIndex = static_cast<uint8_t>(
            M27::States::ApplicationSelectionStates::EViewMode::Tag);

        fixture.GoToTypeSelection();
        fixture.GoToViewModeSelection();
        fixture.states.OnJoystickButtonPressed();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S021_SelectTag);
        const auto tags =
            fixture.states.GetApplicationSelectionStates().GetSelectableTags();
        ASSERT_EQ(tags.size(), 8U);
        EXPECT_EQ(tags[0], M20::Applications::Application::ETag::Arcade);
        EXPECT_EQ(tags[1], M20::Applications::Application::ETag::Interactive);
        EXPECT_EQ(tags[2], M20::Applications::Application::ETag::TimeBased);
        EXPECT_EQ(tags[3], M20::Applications::Application::ETag::TwoPlayers);
        EXPECT_EQ(tags[4], M20::Applications::Application::ETag::DualMatrix);
        EXPECT_EQ(tags[5], M20::Applications::Application::ETag::Ball);
        EXPECT_EQ(tags[6], M20::Applications::Application::ETag::Bounce);
        EXPECT_EQ(tags[7], M20::Applications::Application::ETag::Famous);

        fixture.states.OnJoystickLeft();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S020_SelectViewMode);
    }

    TEST(StatesTest, SystemButtonPausesRunningApplicationAndSelectsResume)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();

        fixture.states.OnJoystickButtonPressed();
        EXPECT_EQ(fixture.commands.startApplicationCalls, 1);
        EXPECT_EQ(
            fixture.commands.lastStartedApplicationId,
            M20::Applications::EApplicationId::Pong);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectedApplicationMode(),
            M27::States::ApplicationModesStates::EApplicationMode::Running);
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 1);

        fixture.states.OnSystemButtonPressed();
        EXPECT_EQ(fixture.commands.pauseApplicationCalls, 1);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectedApplicationMode(),
            M27::States::ApplicationModesStates::EApplicationMode::Resume);
    }

    TEST(StatesTest, EmptyTypeSelectionDoesNotEnterApplicationModes)
    {
        StatesFixture fixture;
        fixture.nvsMenu.lastSelectedApplicationTypeIndex = static_cast<uint8_t>(
            M20::Applications::Application::EType::Demo);

        fixture.GoToTypeSelection();
        fixture.GoToViewModeSelection();
        fixture.GoToApplicationSelection();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S030_SelectApplication);
        EXPECT_TRUE(fixture.states.GetApplicationSelectionStates()
            .GetSelectableApplicationIndices().empty());

        fixture.states.OnJoystickButtonPressed();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S030_SelectApplication);

        fixture.states.OnJoystickUp();
        EXPECT_EQ(
            fixture.states.GetApplicationSelectionStates()
                .GetSelectedApplicationIndex(),
            0);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(
            fixture.states.GetApplicationSelectionStates()
                .GetSelectedApplicationIndex(),
            0);
    }

    TEST(StatesTest, StartApplicationIgnoresIndexOutsideSelectableApplications)
    {
        StatesFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();
        selection.SetSelectedApplicationType(
            M20::Applications::Application::EType::Game);
        selection.SetSelectedViewMode(
            M27::States::ApplicationSelectionStates::EViewMode::All);
        selection.FilterSelectableApplications();
        ASSERT_EQ(selection.GetSelectableApplicationIndices().size(), 1U);
        selection.SetSelectedApplicationIndex(1);

        fixture.states.StartApplication();
        EXPECT_EQ(fixture.commands.startApplicationCalls, 0);

        selection.SetSelectedApplicationIndex(0);
        fixture.states.StartApplication();
        EXPECT_EQ(fixture.commands.startApplicationCalls, 1);
        EXPECT_EQ(
            fixture.commands.lastStartedApplicationId,
            M20::Applications::EApplicationId::Pong);
    }

    TEST(StatesTest, QuitWithPendingScoreEntersPlayerIdState)
    {
        StatesFixture fixture;
        fixture.commands.pendingHighscore = 4321U;
        fixture.GoToApplicationModes();
        fixture.states.GetApplicationModesStates().SetSelectedApplicationMode(
            M27::States::ApplicationModesStates::EApplicationMode::Quit);
        fixture.states.OnJoystickButtonPressed();

        EXPECT_EQ(fixture.commands.stopApplicationCalls, 1);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S903_EnterPlayerId);
        auto& playerId = fixture.states.GetPlayerIdStates();
        EXPECT_EQ(playerId.GetApplicationId(),
            M20::Applications::EApplicationId::Pong);
        EXPECT_EQ(playerId.GetScore(), 4321U);
        EXPECT_EQ(playerId.GetName(), "AAA");
    }

    TEST(StatesTest, PlayerIdNavigationEditsAndConfirmsInitials)
    {
        StatesFixture fixture;
        fixture.commands.pendingHighscore = 4321U;
        fixture.GoToApplicationModes();
        fixture.states.GetApplicationModesStates().SetSelectedApplicationMode(
            M27::States::ApplicationModesStates::EApplicationMode::Quit);
        fixture.states.OnJoystickButtonPressed();

        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickRight();
        fixture.states.OnJoystickUp();
        EXPECT_EQ(
            fixture.states.GetPlayerIdStates().GetName(), "B A");

        fixture.states.OnJoystickButtonPressed();
        EXPECT_EQ(fixture.commands.submitHighscoreCalls, 1);
        EXPECT_EQ(fixture.commands.lastSubmittedHighscoreId,
            M20::Applications::EApplicationId::Pong);
        EXPECT_EQ(fixture.commands.lastSubmittedHighscoreName, "B A");
        EXPECT_EQ(fixture.commands.lastSubmittedHighscoreValue, 4321U);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S040_ApplicationMode);
    }

    TEST(StatesTest, SystemButtonCancelsPlayerIdWithoutSubmit)
    {
        StatesFixture fixture;
        fixture.commands.pendingHighscore = 4321U;
        fixture.GoToApplicationModes();
        fixture.states.GetApplicationModesStates().SetSelectedApplicationMode(
            M27::States::ApplicationModesStates::EApplicationMode::Quit);
        fixture.states.OnJoystickButtonPressed();

        fixture.states.OnSystemButtonPressed();

        EXPECT_EQ(fixture.commands.submitHighscoreCalls, 0);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S040_ApplicationMode);
    }

    TEST(StatesTest, ApplicationSelectionIndexStaysClampedWithOneApplication)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();
        fixture.states.OnJoystickLeft();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S030_SelectApplication);
        EXPECT_EQ(
            fixture.states.GetApplicationSelectionStates()
                .GetSelectedApplicationIndex(),
            0);

        fixture.states.OnJoystickUp();
        EXPECT_EQ(
            fixture.states.GetApplicationSelectionStates()
                .GetSelectedApplicationIndex(),
            0);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(
            fixture.states.GetApplicationSelectionStates()
                .GetSelectedApplicationIndex(),
            0);
    }

    TEST(StatesTest, TypeSelectionHasSettingsRowAfterUtility)
    {
        StatesFixture fixture;
        fixture.GoToTypeSelection();
        ASSERT_FALSE(fixture.states.IsSystemSettingsSelected());

        fixture.states.OnJoystickUp();
        EXPECT_TRUE(fixture.states.IsSystemSettingsSelected());

        fixture.states.OnJoystickUp();
        EXPECT_FALSE(fixture.states.IsSystemSettingsSelected());
        EXPECT_TRUE(
            fixture.states.GetApplicationSelectionStates()
                .GetSelectedApplicationType() ==
            M20::Applications::Application::EType::Utility);

        fixture.states.OnJoystickDown();
        EXPECT_TRUE(fixture.states.IsSystemSettingsSelected());

        fixture.states.OnJoystickDown();
        EXPECT_FALSE(fixture.states.IsSystemSettingsSelected());
        EXPECT_TRUE(
            fixture.states.GetApplicationSelectionStates()
                .GetSelectedApplicationType() ==
            M20::Applications::Application::EType::Game);
    }

    TEST(StatesTest, SettingsRowOpensSystemSettingsAndLeftSaves)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
        EXPECT_EQ(
            fixture.states.GetSystemSettingsStates()
                .GetSelectedSettingIndex(),
            0);

        fixture.states.OnJoystickLeft();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 1);
        EXPECT_FALSE(fixture.states.IsSystemSettingsSelected());
    }

    TEST(StatesTest, SystemSettingsSystemButtonLeavesAndSaves)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();

        fixture.states.OnSystemButtonPressed();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 1);
    }

    TEST(StatesTest, SystemSettingsEditAcceptsAndCancels)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickButtonPressed();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S071_EditGeneralSetting);

        fixture.states.OnJoystickDown();
        EXPECT_EQ(fixture.commands.sevenSegmentBrightness, 6);

        fixture.states.OnJoystickButtonPressed();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
        EXPECT_EQ(fixture.commands.sevenSegmentBrightness, 6);

        fixture.states.OnJoystickButtonPressed();
        fixture.states.OnJoystickUp();
        EXPECT_EQ(fixture.commands.sevenSegmentBrightness, 7);
        fixture.states.OnSystemButtonPressed();
        EXPECT_EQ(fixture.commands.sevenSegmentBrightness, 6);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
    }
}

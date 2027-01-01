// @file ApplicationModesStatesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../TestDoubles.hpp"
#include "../../../../main/M20_Applications/Applications/Application.hpp"
#include "../../../../main/M20_Applications/Applications/Send.hpp"
#include "../../../../main/M27_Menu/States/ApplicationModesStates.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"

#include <algorithm>
#include <vector>

namespace M27::ApplicationModesStatesTests
{
    using namespace M27::MenuTests;
    using M20::Applications::Application;
    using M27::States::ApplicationModesStates;
    using EApplicationMode = M27::States::ApplicationModesStates::EApplicationMode;

    class TestApplication final : public Application
    {
    public:
        TestApplication(
            M20::Applications::Send& send,
            M80::RandomService::IRandomService& randomService,
            M90::String::IStringUtilities& stringUtilities)
        : Application(
            M20::Applications::EApplicationId::Pong,
            send,
            randomService,
            stringUtilities)
        {
        }

        void Tick() override
        {
        }

        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId,
            M30::Types::EJoystickDirection) override
        {
        }

        void OnJoystickButtonChanged(
            M30::Types::EJoystickId,
            bool) override
        {
        }

        void OnSystemButtonChanged(bool) override
        {
        }
    };

    bool Contains(
        const std::vector<EApplicationMode>& modes,
        EApplicationMode mode)
    {
        return std::find(modes.begin(), modes.end(), mode) != modes.end();
    }

    TEST(ApplicationModesStatesTest, ExecuteS040FiltersModesForIdleGame)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();

        auto& modes = fixture.states.GetApplicationModesStates();
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::Start);
        EXPECT_EQ(
            modes.GetSelectableApplicationModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Start,
                EApplicationMode::Settings,
                EApplicationMode::Highscores,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetSettings,
                EApplicationMode::ResetHighscores,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));
    }

    TEST(ApplicationModesStatesTest, ExecuteS040FiltersModesForIdleUtility)
    {
        StatesFixture fixture;
        fixture.nvsMenu.lastSelectedApplicationTypeIndex = static_cast<uint8_t>(
            Application::EType::Utility);
        fixture.GoToApplicationModes();

        const auto selectableModes =
            fixture.states.GetApplicationModesStates().GetSelectableApplicationModes();
        EXPECT_EQ(
            selectableModes,
            (std::vector<EApplicationMode>{
                EApplicationMode::Start,
                EApplicationMode::Settings,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetSettings,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));
    }

    TEST(ApplicationModesStatesTest, SystemButtonPauseRefreshesSelectableModes)
    {
        StatesFixture fixture;
        M20::Applications::Send send{ fixture.assertion };
        TestRandomService random{ fixture.assertion };
        M90::String::StringUtilities stringUtilities{ fixture.assertion };
        TestApplication application{ send, random, stringUtilities };
        fixture.GoToApplicationModes();
        fixture.states.OnJoystickButtonPressed();

        // ApplicationsManager sets the active application and pause state.
        fixture.commands.activeApplication = &application;
        fixture.commands.paused = true;
        fixture.states.OnSystemButtonPressed();

        const auto selectableModes =
            fixture.states.GetApplicationModesStates().GetSelectableApplicationModes();

        EXPECT_TRUE(Contains(selectableModes, EApplicationMode::Resume));
        EXPECT_TRUE(Contains(selectableModes, EApplicationMode::Quit));
        EXPECT_FALSE(Contains(selectableModes, EApplicationMode::Start));
        EXPECT_FALSE(Contains(selectableModes, EApplicationMode::Settings));
        EXPECT_EQ(
            selectableModes,
            (std::vector<EApplicationMode>{
                EApplicationMode::Resume,
                EApplicationMode::Quit }));
    }

    TEST(ApplicationModesStatesTest, PausedApplicationSelectsResumeAndQuit)
    {
        StatesFixture fixture;
        M20::Applications::Send send{ fixture.assertion };
        TestRandomService random{ fixture.assertion };
        M90::String::StringUtilities stringUtilities{ fixture.assertion };
        TestApplication application{ send, random, stringUtilities };
        fixture.commands.activeApplication = &application;
        fixture.commands.paused = true;

        fixture.GoToApplicationModes();
        const auto selectableModes =
            fixture.states.GetApplicationModesStates().GetSelectableApplicationModes();

        EXPECT_TRUE(Contains(selectableModes, EApplicationMode::Resume));
        EXPECT_TRUE(Contains(selectableModes, EApplicationMode::Quit));
        EXPECT_FALSE(Contains(selectableModes, EApplicationMode::Start));
        EXPECT_FALSE(Contains(selectableModes, EApplicationMode::Settings));
        EXPECT_FALSE(Contains(selectableModes, EApplicationMode::ResetSettings));
        EXPECT_EQ(
            selectableModes,
            (std::vector<EApplicationMode>{
                EApplicationMode::Resume,
                EApplicationMode::Quit }));
    }

    TEST(ApplicationModesStatesTest, DownNavigationFollowsGameModeOrder)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();
        auto& modes = fixture.states.GetApplicationModesStates();

        modes.OnJoystickDown();
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::Settings);
        modes.OnJoystickDown();
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::Highscores);
        modes.OnJoystickDown();
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::MakeFavorite);
        modes.OnJoystickDown();
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::ResetSettings);
        modes.OnJoystickDown();
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::ResetHighscores);
        modes.OnJoystickDown();
        EXPECT_EQ(
            modes.GetSelectedApplicationMode(),
            EApplicationMode::ResetNumberOfTimesStarted);
        modes.OnJoystickDown();
        EXPECT_EQ(
            modes.GetSelectedApplicationMode(),
            EApplicationMode::ResetLastStartTime);
        modes.OnJoystickDown();
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::Start);
    }

    TEST(ApplicationModesStatesTest, UpNavigationWrapsToLastMode)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();
        auto& modes = fixture.states.GetApplicationModesStates();

        modes.OnJoystickUp();
        EXPECT_EQ(
            modes.GetSelectedApplicationMode(),
            EApplicationMode::ResetLastStartTime);
        modes.OnJoystickUp();
        EXPECT_EQ(
            modes.GetSelectedApplicationMode(),
            EApplicationMode::ResetNumberOfTimesStarted);
        modes.OnJoystickUp();
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::ResetHighscores);
        modes.OnJoystickUp();
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::ResetSettings);
    }

    TEST(ApplicationModesStatesTest, StartProcessStartsApplicationAndSyncsNvs)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();

        fixture.states.OnJoystickButtonPressed();
        EXPECT_EQ(fixture.commands.startApplicationCalls, 1);
        EXPECT_EQ(
            fixture.commands.lastStartedApplicationId,
            M20::Applications::EApplicationId::Pong);
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 1);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectedApplicationMode(),
            EApplicationMode::Running);
    }

    TEST(ApplicationModesStatesTest, StartProcessRefreshesSelectableModes)
    {
        StatesFixture fixture;
        M20::Applications::Send send{ fixture.assertion };
        TestRandomService random{ fixture.assertion };
        M90::String::StringUtilities stringUtilities{ fixture.assertion };
        TestApplication application{ send, random, stringUtilities };
        fixture.GoToApplicationModes();

        // ApplicationsManager makes the started application active.
        fixture.commands.activeApplication = &application;
        fixture.states.OnJoystickButtonPressed();

        EXPECT_EQ(fixture.commands.startApplicationCalls, 1);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectableApplicationModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Highscores,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetHighscores,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));
    }

    TEST(ApplicationModesStatesTest, ResumeProcessResumesApplication)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();
        auto& modes = fixture.states.GetApplicationModesStates();
        modes.SetSelectedApplicationMode(EApplicationMode::Resume);

        modes.ProcessApplicationMode();
        EXPECT_EQ(fixture.commands.resumeApplicationCalls, 1);
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::Running);
    }

    TEST(ApplicationModesStatesTest, ResumeProcessRefreshesSelectableModes)
    {
        StatesFixture fixture;
        M20::Applications::Send send{ fixture.assertion };
        TestRandomService random{ fixture.assertion };
        M90::String::StringUtilities stringUtilities{ fixture.assertion };
        TestApplication application{ send, random, stringUtilities };
        fixture.commands.activeApplication = &application;
        fixture.commands.paused = true;
        fixture.GoToApplicationModes();
        auto& modes = fixture.states.GetApplicationModesStates();
        modes.SetSelectedApplicationMode(EApplicationMode::Resume);

        // ApplicationsManager clears the pause flag before the menu filters.
        fixture.commands.paused = false;
        modes.ProcessApplicationMode();

        EXPECT_EQ(fixture.commands.resumeApplicationCalls, 1);
        EXPECT_EQ(
            modes.GetSelectableApplicationModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Highscores,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetHighscores,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));
    }

    TEST(ApplicationModesStatesTest, QuitProcessStopsApplicationAndReturnsToStart)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();
        auto& modes = fixture.states.GetApplicationModesStates();
        modes.SetSelectedApplicationMode(EApplicationMode::Quit);

        modes.ProcessApplicationMode();
        EXPECT_EQ(fixture.commands.stopApplicationCalls, 1);
        EXPECT_EQ(
            fixture.commands.lastStoppedApplicationId,
            M20::Applications::EApplicationId::Pong);
        EXPECT_EQ(modes.GetSelectedApplicationMode(), EApplicationMode::Start);
        EXPECT_EQ(
            modes.GetSelectableApplicationModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Start,
                EApplicationMode::Settings,
                EApplicationMode::Highscores,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetSettings,
                EApplicationMode::ResetHighscores,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));
    }

    TEST(ApplicationModesStatesTest, ResetHighscoresAsksConfirmation)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();
        auto& modes = fixture.states.GetApplicationModesStates();
        modes.SetSelectedApplicationMode(EApplicationMode::ResetHighscores);

        // The first press only asks for confirmation.
        fixture.states.OnJoystickButtonPressed();
        EXPECT_TRUE(modes.IsConfirmResetHighscores());
        EXPECT_EQ(fixture.commands.resetHighscoresCalls, 0);

        // The second press resets the highscores.
        fixture.states.OnJoystickButtonPressed();
        EXPECT_FALSE(modes.IsConfirmResetHighscores());
        EXPECT_EQ(fixture.commands.resetHighscoresCalls, 1);
        EXPECT_EQ(
            fixture.commands.lastResetHighscoresId,
            M20::Applications::EApplicationId::Pong);
    }

    TEST(ApplicationModesStatesTest,
         NavigatingCancelsResetHighscoresConfirmation)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();
        auto& modes = fixture.states.GetApplicationModesStates();
        modes.SetSelectedApplicationMode(EApplicationMode::ResetHighscores);
        fixture.states.OnJoystickButtonPressed();
        ASSERT_TRUE(modes.IsConfirmResetHighscores());

        fixture.states.OnJoystickUp();
        EXPECT_FALSE(modes.IsConfirmResetHighscores());

        // Selecting Reset Highscores again asks for confirmation again.
        modes.SetSelectedApplicationMode(EApplicationMode::ResetHighscores);
        fixture.states.OnJoystickButtonPressed();
        EXPECT_TRUE(modes.IsConfirmResetHighscores());
        EXPECT_EQ(fixture.commands.resetHighscoresCalls, 0);
    }

    TEST(ApplicationModesStatesTest, ResetSettingsProcessResetsSettings)
    {
        StatesFixture fixture;
        fixture.GoToApplicationModes();
        auto& modes = fixture.states.GetApplicationModesStates();
        modes.SetSelectedApplicationMode(EApplicationMode::ResetSettings);

        fixture.states.OnJoystickButtonPressed();

        EXPECT_EQ(fixture.commands.resetSettingsCalls, 1);
        EXPECT_EQ(
            fixture.commands.lastResetSettingsId,
            M20::Applications::EApplicationId::Pong);
    }
}

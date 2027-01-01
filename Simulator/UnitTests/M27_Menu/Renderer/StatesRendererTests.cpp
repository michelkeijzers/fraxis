// @file StatesRendererTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../TestDoubles.hpp"
#include "../../../../main/M27_Menu/Renderer/StatesRenderer.hpp"
#include "../../../../main/M90_Utilities/Container/ContainerUtilities.hpp"

#include <vector>

namespace M27::StatesRendererTests
{
    using namespace M27::MenuTests;
    using M20::Applications::Application;
    using M27::States::ApplicationModesStates;
    using M27::States::ApplicationSelectionStates;

    class StatesRendererFixture : public StatesFixture
    {
    public:
        M90::Container::ContainerUtilities containerUtilities;
        M27::Renderer::StatesRenderer renderer{
            states, assertion, containerUtilities };
    };

    TEST(StatesRendererTest, RenderS000RendersWelcomeLines)
    {
        StatesRendererFixture fixture;
        fixture.renderer.RenderS000();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "--------------------");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "Welcome to");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(2), "FRAXIS v0.1");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(3), "--------------------");
        EXPECT_FALSE(fixture.renderer.GetRenderItems());
        EXPECT_FALSE(fixture.renderer.GetSubstituteLine0WithApplicationName());
    }

    TEST(StatesRendererTest, RenderS010RendersApplicationTypes)
    {
        StatesRendererFixture fixture;
        fixture.nvsMenu.lastSelectedApplicationTypeIndex = static_cast<uint8_t>(
            Application::EType::Utility);
        fixture.renderer.RenderS010();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Select Type");
        EXPECT_EQ(fixture.renderer.GetRenderedSelectedIndex(), 3);
        EXPECT_TRUE(fixture.renderer.GetRenderItems());
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 5U);
        EXPECT_EQ(items[0], "Game");
        EXPECT_EQ(items[1], "Demo");
        EXPECT_EQ(items[2], "Tool");
        EXPECT_EQ(items[3], "Utility");
        EXPECT_EQ(items[4], "Settings");
    }

    TEST(StatesRendererTest, RenderS010MarksSystemSettingsRow)
    {
        StatesRendererFixture fixture;
        fixture.GoToTypeSelection();
        fixture.states.OnJoystickUp();
        ASSERT_TRUE(fixture.states.IsSystemSettingsSelected());

        fixture.renderer.RenderS010();

        EXPECT_EQ(fixture.renderer.GetRenderedSelectedIndex(), 4);
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 5U);
        EXPECT_EQ(items[4], "Settings");
    }

    TEST(StatesRendererTest, RenderS020RendersViewModes)
    {
        StatesRendererFixture fixture;
        fixture.nvsMenu.lastSelectedViewModeIndex = static_cast<uint8_t>(
            ApplicationSelectionStates::EViewMode::Tag);
        fixture.renderer.RenderS020();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Select View Mode");
        EXPECT_EQ(fixture.renderer.GetRenderedSelectedIndex(), 5);
        EXPECT_TRUE(fixture.renderer.GetRenderItems());
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 8U);
        EXPECT_EQ(items[0], "All");
        EXPECT_EQ(items[4], "Alphabetic");
        EXPECT_EQ(items[7], "Random");
    }

    TEST(StatesRendererTest, RenderS021RendersSelectableTags)
    {
        StatesRendererFixture fixture;
        fixture.states.GetApplicationSelectionStates()
            .SetSelectedApplicationType(Application::EType::Game);
        fixture.states.GetApplicationSelectionStates().FilterSelectableTags();
        fixture.nvsMenu.lastSelectedTagIndex = 1;
        fixture.renderer.RenderS021();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Select Tag");
        EXPECT_EQ(fixture.renderer.GetRenderedSelectedIndex(), 1);
        EXPECT_TRUE(fixture.renderer.GetRenderItems());
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 8U);
        EXPECT_EQ(items[0], "Arcade");
        EXPECT_EQ(items[1], "Interactive");
        EXPECT_EQ(items[4], "DualMatrix");
        EXPECT_EQ(items[7], "Famous");
    }

    TEST(StatesRendererTest, RenderS030RendersApplicationSelection)
    {
        StatesRendererFixture fixture;
        fixture.states.GetApplicationSelectionStates()
            .SetSelectedApplicationType(Application::EType::Game);
        fixture.states.GetApplicationSelectionStates().FilterSelectableApplications();
        fixture.renderer.RenderS030();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Select  Game");
        EXPECT_EQ(fixture.renderer.GetRenderedSelectedIndex(), 0);
        EXPECT_TRUE(fixture.renderer.GetRenderItems());
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 1U);
        EXPECT_EQ(items[0], "Pong");

        StatesRendererFixture utilityFixture;
        utilityFixture.nvsMenu.lastSelectedApplicationTypeIndex = static_cast<uint8_t>(
            Application::EType::Utility);
        utilityFixture.states.GetApplicationSelectionStates()
            .SetSelectedApplicationType(Application::EType::Utility);
        utilityFixture.states.GetApplicationSelectionStates()
            .FilterSelectableApplications();
        utilityFixture.renderer.RenderS030();

        EXPECT_EQ(utilityFixture.renderer.GetRenderedLine(0), "Select  Utility");
        const auto utilityItems = utilityFixture.renderer.GetItemsToRender();
        ASSERT_EQ(utilityItems.size(), 1U);
        EXPECT_EQ(utilityItems[0], "AutoRun");
    }

    TEST(StatesRendererTest, RenderS030RendersNamesInSortedSelectableListOrder)
    {
        StatesRendererFixture fixture;
        auto& selection = fixture.states.GetApplicationSelectionStates();
        selection.SetSelectedApplicationType(Application::EType::Game);
        selection.SetSelectedViewMode(ApplicationSelectionStates::EViewMode::Recent);
        selection.SetSelectableApplicationIndices({ 1, 2 });
        fixture.applicationsInfo.SetLastStartTime(1, 100);
        fixture.applicationsInfo.SetLastStartTime(2, 200);

        fixture.renderer.RenderS030();

        const auto sortedIndices = selection.GetSelectableApplicationIndices();
        ASSERT_EQ(sortedIndices.size(), 2U);
        EXPECT_EQ(sortedIndices[0], 2);
        EXPECT_EQ(sortedIndices[1], 1);
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 2U);
        EXPECT_EQ(items[0], "AutoRun");
        EXPECT_EQ(items[1], "Pong");
    }

    TEST(StatesRendererTest, RenderS040RendersModesAndSubstitutesHeader)
    {
        StatesRendererFixture fixture;
        fixture.GoToApplicationModes();
        fixture.states.GetApplicationModesStates().SetSelectedApplicationMode(
            ApplicationModesStates::EApplicationMode::Settings);
        fixture.renderer.RenderS040();

        EXPECT_TRUE(fixture.renderer.GetSubstituteLine0WithApplicationName());
        EXPECT_TRUE(fixture.renderer.GetRenderItems());
        EXPECT_EQ(fixture.renderer.GetRenderedSelectedIndex(), 1);
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 8U);
        EXPECT_EQ(items[0], "Start");
        EXPECT_EQ(items[1], "Settings");
        EXPECT_EQ(items[7], "Reset Start Time");

        fixture.renderer.Clear();
        EXPECT_FALSE(fixture.renderer.GetSubstituteLine0WithApplicationName());
        EXPECT_FALSE(fixture.renderer.GetRenderItems());
    }

    TEST(StatesRendererTest, GetRenderedLineReturnsEmptyForOutOfRangeLine)
    {
        StatesRendererFixture fixture;
        fixture.renderer.RenderS000();

        EXPECT_TRUE(fixture.renderer.GetRenderedLine(4).empty());
        EXPECT_TRUE(fixture.renderer.GetRenderedLine(255).empty());
        EXPECT_EQ(fixture.renderer.GetRenderedLine(3), "--------------------");
    }

    TEST(StatesRendererTest, RenderS021KeepsItemsWhenSelectedTagIndexIsOutOfRange)
    {
        StatesRendererFixture fixture;
        fixture.states.GetApplicationSelectionStates()
            .SetSelectedApplicationType(Application::EType::Game);
        fixture.states.GetApplicationSelectionStates().FilterSelectableTags();
        fixture.nvsMenu.lastSelectedTagIndex = 255;
        fixture.renderer.RenderS021();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Select Tag");
        EXPECT_EQ(fixture.renderer.GetRenderedSelectedIndex(), 255);
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 8U);
        EXPECT_EQ(items[0], "Arcade");
        EXPECT_EQ(items[1], "Interactive");
        EXPECT_EQ(items[4], "DualMatrix");
        EXPECT_EQ(items[7], "Famous");
    }

    TEST(StatesRendererTest, RenderS040KeepsModesWhenSelectedModeIsOutOfRange)
    {
        StatesRendererFixture fixture;
        fixture.GoToApplicationModes();
        fixture.states.GetApplicationModesStates().SetSelectedApplicationMode(
            static_cast<ApplicationModesStates::EApplicationMode>(255));
        fixture.renderer.RenderS040();

        EXPECT_EQ(fixture.renderer.GetRenderedSelectedIndex(), 255);
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 8U);
        EXPECT_EQ(items[0], "Start");
        EXPECT_EQ(items[7], "Reset Start Time");
    }

    TEST(StatesRendererTest, RenderS050RendersHighscoresHeaderAndLoading)
    {
        StatesRendererFixture fixture;
        fixture.renderer.RenderS050();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Highscores");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "Loading...");
        EXPECT_FALSE(fixture.renderer.GetRenderItems());
        EXPECT_TRUE(fixture.renderer.GetItemsToRender().empty());
    }

    TEST(StatesRendererTest, RenderS050RendersNoSdCard)
    {
        StatesRendererFixture fixture;
        fixture.commands.SetHighscoresStatus(
            M20::Applications::EApplicationId::Pong,
            M20::Games::EHighscoresStatus::NoCard);
        fixture.states.GetHighscoresStates().Enter(
            M20::Applications::EApplicationId::Pong);
        fixture.renderer.RenderS050();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "No SD card");
        EXPECT_FALSE(fixture.renderer.GetRenderItems());
    }

    TEST(StatesRendererTest, RenderS050RendersReadError)
    {
        StatesRendererFixture fixture;
        fixture.commands.SetHighscoresStatus(
            M20::Applications::EApplicationId::Pong,
            M20::Games::EHighscoresStatus::Error);
        fixture.states.GetHighscoresStates().Enter(
            M20::Applications::EApplicationId::Pong);
        fixture.renderer.RenderS050();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "Read error");
        EXPECT_FALSE(fixture.renderer.GetRenderItems());
    }

    TEST(StatesRendererTest, RenderS050RendersNoHighscores)
    {
        StatesRendererFixture fixture;
        fixture.commands.SetHighscoresStatus(
            M20::Applications::EApplicationId::Pong,
            M20::Games::EHighscoresStatus::Loaded);
        fixture.states.GetHighscoresStates().Enter(
            M20::Applications::EApplicationId::Pong);
        fixture.renderer.RenderS050();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "No highscores");
        EXPECT_FALSE(fixture.renderer.GetRenderItems());
    }

    TEST(StatesRendererTest, RenderS050FormatsNamesAndScores)
    {
        StatesRendererFixture fixture;
        auto& highscores = fixture.commands.Highscores(
            M20::Applications::EApplicationId::Pong);
        highscores.Insert("ABC", 12345);
        highscores.Insert("LONGNAME", 999'999'999);
        fixture.commands.SetHighscoresStatus(
            M20::Applications::EApplicationId::Pong,
            M20::Games::EHighscoresStatus::Loaded);
        fixture.states.GetHighscoresStates().Enter(
            M20::Applications::EApplicationId::Pong);
        fixture.renderer.RenderS050();

        EXPECT_TRUE(fixture.renderer.GetRenderItems());
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 2U);
        EXPECT_EQ(items[0], "LONGNAME:999999999");
        EXPECT_EQ(items[1], "ABC     :    12345");
    }

    TEST(StatesRendererTest, RenderS903ShowsInitialsCursorAndScore)
    {
        StatesRendererFixture fixture;
        fixture.states.GetPlayerIdStates().Enter(
            M20::Applications::EApplicationId::Pong, 12345);
        fixture.renderer.RenderS903();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Enter initials");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "AAA");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(2), "^  ");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(3), "Score: 12345");
        EXPECT_FALSE(fixture.renderer.GetRenderItems());

        fixture.states.GetPlayerIdStates().OnJoystickRight();
        fixture.renderer.RenderS903();
        EXPECT_EQ(fixture.renderer.GetRenderedLine(2), " ^ ");
    }

    TEST(StatesRendererTest, RenderS070RendersSystemSettingsList)
    {
        StatesRendererFixture fixture;
        fixture.commands.sevenSegmentBrightness = 3;
        fixture.commands.ledStripsBrightness = 45;
        fixture.commands.buzzerVolume = 25;
        fixture.GoToSystemSettings();
        fixture.renderer.RenderS070();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "System settings");
        EXPECT_EQ(fixture.renderer.GetRenderedSelectedIndex(), 0);
        EXPECT_TRUE(fixture.renderer.GetRenderItems());
        EXPECT_FALSE(fixture.renderer.GetSubstituteLine0WithApplicationName());
        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 6U);
        EXPECT_EQ(items[0], "7Seg Bright: 3");
        EXPECT_EQ(items[1], "Led Bright: 45%");
        EXPECT_EQ(items[2], "Buzzer Volume: 25%");
        EXPECT_EQ(items[3], "Sound Enabled: On");
        EXPECT_EQ(items[4], "Lcd Backlight: On");
        EXPECT_EQ(items[5], "Reset Defaults");
    }

    TEST(StatesRendererTest, RenderS070ShowsOffForZeroBuzzerVolume)
    {
        StatesRendererFixture fixture;
        fixture.commands.buzzerVolume = 0;
        fixture.GoToSystemSettings();
        fixture.renderer.RenderS070();

        const auto items = fixture.renderer.GetItemsToRender();
        ASSERT_EQ(items.size(), 6U);
        EXPECT_EQ(items[2], "Buzzer Volume: Off");
    }

    TEST(StatesRendererTest, RenderS071ShowsSoundEnabled)
    {
        StatesRendererFixture fixture;
        fixture.commands.soundEnabled = false;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickButtonPressed();
        fixture.renderer.RenderS071();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Sound Enabled");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "  Off");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(2), "  (Off/On)");
    }

    TEST(StatesRendererTest, RenderS071ShowsLcdBacklight)
    {
        StatesRendererFixture fixture;
        fixture.commands.lcdBacklightEnabled = false;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickButtonPressed();
        fixture.renderer.RenderS071();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Lcd Backlight");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "  Off");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(2), "  (Off/On)");
    }

    TEST(StatesRendererTest, RenderS070ShowsResetConfirmation)
    {
        StatesRendererFixture fixture;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickButtonPressed();
        fixture.renderer.RenderS070();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "System settings");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "  Reset Defaults");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(2), "Press again: confirm");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(3), "Up/Down: cancel");
        EXPECT_FALSE(fixture.renderer.GetRenderItems());
        EXPECT_TRUE(fixture.renderer.GetItemsToRender().empty());
    }

    TEST(StatesRendererTest, RenderS071ShowsNameValueAndLimits)
    {
        StatesRendererFixture fixture;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();
        fixture.renderer.RenderS071();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "Buzzer Volume");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "  50%");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(2), "  (0..50%)");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(3), "");
        EXPECT_FALSE(fixture.renderer.GetRenderItems());
    }

    TEST(StatesRendererTest, RenderDefaultRendersNotImplemented)
    {
        StatesRendererFixture fixture;
        fixture.renderer.RenderDefault();

        EXPECT_EQ(fixture.renderer.GetRenderedLine(0), "NOT IMPLEMENTED");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(1), "YET");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(2), "");
        EXPECT_EQ(fixture.renderer.GetRenderedLine(3), "");
        EXPECT_FALSE(fixture.renderer.GetRenderItems());
    }
}

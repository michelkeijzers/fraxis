// @file SettingsMenuStatesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../TestDoubles.hpp"
#include "../../../../main/M27_Menu/States/SettingsMenuStates.hpp"

#include <chrono>

namespace M27::SettingsMenuStatesTests
{
    using namespace M27::MenuTests;
    using namespace std::chrono;

    namespace
    {
        using States = M27::States::States;
        using SettingsMenu = M27::States::SettingsMenuStates;

        constexpr auto RIGHT = M30::Types::EJoystickDirection::Right;
        constexpr auto LEFT = M30::Types::EJoystickDirection::Left;

        class SettingsMenuFixture : public StatesFixture
        {
        public:
            SettingsMenuFixture()
            {
                GoToApplicationModes();
                auto& modes = states.GetApplicationModesStates();
                for (int step = 0;
                     (step < 12) &&
                     (modes.GetSelectedApplicationMode() !=
                        M27::States::ApplicationModesStates::EApplicationMode::Settings);
                     step++)
                {
                    modes.OnJoystickDown();
                }
                states.OnJoystickButtonPressed();
            }

            void AddPreset()
            {
                states.OnJoystickDirectionChanged(RIGHT);
                time.Advance(milliseconds(600));
                states.OnTimePassed();
                states.OnJoystickCentered();
                // Adding opens the name editor; save the default name.
                states.OnJoystickButtonPressed();
            }

            /// @brief Adds a preset, opens it (becomes last used), returns to
            /// S060 and selects the user preset Default (deletable).
            void PrepareDeletablePresetSelected()
            {
                AddPreset();
                // Short Right opens the new preset and marks it last used.
                states.OnJoystickDirectionChanged(RIGHT);
                states.OnJoystickCentered();
                // Left returns to S060.
                states.OnJoystickLeft();
                // Move selection from the new preset to Default.
                states.OnJoystickUp();
            }

            void HoldLeft()
            {
                states.OnJoystickDirectionChanged(LEFT);
                time.Advance(milliseconds(600));
                states.OnTimePassed();
            }

            SettingsMenu& menu()
            {
                return states.GetSettingsMenuStates();
            }
        };
    }

    TEST(SettingsMenuStatesTest, DeleteConfirmationStaysActiveAfterRelease)
    {
        SettingsMenuFixture fixture;
        fixture.PrepareDeletablePresetSelected();
        ASSERT_EQ(fixture.menu().GetSelectedPresetIndex(), 2);
        ASSERT_FALSE(fixture.menu().GetPresets()->IsFixedIndex(2));
        ASSERT_EQ(fixture.menu().GetPresets()->GetCount(), 4U);

        fixture.HoldLeft();
        EXPECT_TRUE(fixture.menu().IsConfirmDelete());
        EXPECT_EQ(fixture.menu().GetMessage(), "Hold Left: Delete");

        // Releasing Left must not cancel the confirmation.
        fixture.states.OnJoystickCentered();
        EXPECT_TRUE(fixture.menu().IsConfirmDelete());
        EXPECT_EQ(fixture.menu().GetMessage(), "Hold Left: Delete");
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S060_SelectPreset);

        // A second hold confirms the delete.
        const int storesBefore = fixture.commands.storePresetsCalls;
        fixture.HoldLeft();
        EXPECT_FALSE(fixture.menu().IsConfirmDelete());
        EXPECT_EQ(fixture.menu().GetPresets()->GetCount(), 3U);
        EXPECT_GT(fixture.commands.storePresetsCalls, storesBefore);
    }

    TEST(SettingsMenuStatesTest, MovingSelectionCancelsDeleteConfirmation)
    {
        SettingsMenuFixture fixture;
        fixture.PrepareDeletablePresetSelected();
        fixture.HoldLeft();
        fixture.states.OnJoystickCentered();
        ASSERT_TRUE(fixture.menu().IsConfirmDelete());
        const uint8_t countBefore =
            fixture.menu().GetPresets()->GetCount();

        fixture.states.OnJoystickUp();
        EXPECT_FALSE(fixture.menu().IsConfirmDelete());
        EXPECT_TRUE(fixture.menu().GetMessage().empty());

        // A later hold must ask for confirmation again, not delete.
        fixture.states.OnJoystickDown();
        fixture.HoldLeft();
        EXPECT_TRUE(fixture.menu().IsConfirmDelete());
        EXPECT_EQ(fixture.menu().GetPresets()->GetCount(), countBefore);
    }

    TEST(SettingsMenuStatesTest, AddOpensNameEditorImmediately)
    {
        SettingsMenuFixture fixture;
        const uint8_t countBefore =
            static_cast<uint8_t>(fixture.menu().GetPresets()->GetCount());

        fixture.states.OnJoystickDirectionChanged(RIGHT);
        fixture.time.Advance(milliseconds(600));
        fixture.states.OnTimePassed();
        fixture.states.OnJoystickCentered();

        EXPECT_TRUE(fixture.menu().IsRenaming());
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S060_SelectPreset);
        EXPECT_EQ(
            fixture.menu().GetSelectedPresetIndex(), countBefore);
        EXPECT_EQ(fixture.menu().GetRenameName(), "Preset 1");

        // Holding Right while the editor is open does not add another preset.
        fixture.states.OnJoystickDirectionChanged(RIGHT);
        fixture.time.Advance(milliseconds(600));
        fixture.states.OnTimePassed();
        fixture.states.OnJoystickCentered();
        EXPECT_TRUE(fixture.menu().IsRenaming());
        EXPECT_EQ(
            fixture.menu().GetPresets()->GetCount(),
            static_cast<uint8_t>(countBefore + 1U));

        // Confirming keeps the default name and closes the editor.
        fixture.states.OnJoystickButtonPressed();
        EXPECT_FALSE(fixture.menu().IsRenaming());
        EXPECT_EQ(
            fixture.menu().GetPresets()->GetPreset(countBefore).GetName(),
            "Preset 1");
    }

    TEST(SettingsMenuStatesTest, RenameCancelsDeleteConfirmation)
    {
        SettingsMenuFixture fixture;
        fixture.PrepareDeletablePresetSelected();
        fixture.HoldLeft();
        fixture.states.OnJoystickCentered();
        ASSERT_TRUE(fixture.menu().IsConfirmDelete());

        fixture.states.OnSystemButtonPressed();
        EXPECT_TRUE(fixture.menu().IsRenaming());
        EXPECT_FALSE(fixture.menu().IsConfirmDelete());
        EXPECT_TRUE(fixture.menu().GetMessage().empty());
    }

    TEST(SettingsMenuStatesTest, AcceptStoresValueAndKeepsItWhenReopened)
    {
        SettingsMenuFixture fixture;
        fixture.AddPreset();
        fixture.states.OnJoystickDirectionChanged(RIGHT);
        fixture.states.OnJoystickCentered();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S061_SelectSetting);

        // Open the first setting (Ball Speed), change it and accept.
        fixture.states.OnJoystickButtonPressed();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S062_EditSetting);
        const std::string before = fixture.menu().FormatEditValue();
        fixture.states.OnJoystickDown();
        const std::string after = fixture.menu().FormatEditValue();
        ASSERT_NE(before, after);

        const int storesBeforeAccept = fixture.commands.storePresetsCalls;
        fixture.states.OnJoystickButtonPressed();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S061_SelectSetting);
        // Accepting the value stores the presets immediately.
        EXPECT_GT(fixture.commands.storePresetsCalls, storesBeforeAccept);
        const int storesAfterAccept = fixture.commands.storePresetsCalls;
        const std::string acceptedValue = fixture.menu().FormatEditValue();
        EXPECT_EQ(acceptedValue, after);

        // Leaving S061 does not store again because accept saved it.
        fixture.states.OnJoystickLeft();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S060_SelectPreset);
        EXPECT_EQ(fixture.commands.storePresetsCalls, storesAfterAccept);

        // Reopen the preset and the setting: the changed value is kept.
        fixture.states.OnJoystickDirectionChanged(RIGHT);
        fixture.states.OnJoystickCentered();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S061_SelectSetting);
        fixture.states.OnJoystickButtonPressed();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S062_EditSetting);
        EXPECT_EQ(fixture.menu().FormatEditValue(), acceptedValue);
    }

    TEST(SettingsMenuStatesTest, ZeroValueShowsUnlimitedAndStepsUp)
    {
        const std::array<M20::Settings::SettingDefinition, 2>
            definitions{{
                M20::Settings::MakeIntSetting(
                    "Limit", 0, 0, 10, 1, "Unlimited"),
                M20::Settings::MakeIntSetting(
                    "Time", 0, 0, 100, 10, "Off") }};
        const M20::Settings::SettingsSchema schema{ definitions };

        SettingsMenuFixture fixture;
        fixture.commands.presets[
            M20::Applications::EApplicationId::Pong] =
            M20::Settings::Presets(schema);
        fixture.states.ShowSettings();
        fixture.states.OnJoystickButtonPressed();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S061_SelectSetting);

        // First setting: 0 shows Unlimited and Up goes to 1.
        fixture.states.OnJoystickButtonPressed();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S062_EditSetting);
        EXPECT_EQ(fixture.menu().FormatEditValue(), "Unlimited");
        fixture.states.OnJoystickUp();
        EXPECT_EQ(fixture.menu().FormatEditValue(), "1");
        fixture.states.OnJoystickDown();
        EXPECT_EQ(fixture.menu().FormatEditValue(), "Unlimited");
        fixture.states.OnJoystickButtonPressed();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S061_SelectSetting);

        // Second setting: 0 shows Off and Up goes to 10.
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S062_EditSetting);
        EXPECT_EQ(fixture.menu().FormatEditValue(), "Off");
        fixture.states.OnJoystickUp();
        EXPECT_EQ(fixture.menu().FormatEditValue(), "10");
        fixture.states.OnJoystickDown();
        EXPECT_EQ(fixture.menu().FormatEditValue(), "Off");
    }

    TEST(SettingsMenuStatesTest, FixedPresetCannotBeEditedRenamedOrDeleted)
    {
        const std::array<M20::Settings::SettingDefinition, 1>
            definitions{{
                M20::Settings::MakeIntSetting("Level", 5, 1, 10) }};
        const std::array<M20::Settings::FixedSettingValue, 1>
            fixedValues{{
                M20::Settings::MakeFixedIntValue("Level", 9) }};
        const std::array<M20::Settings::FixedPresetDefinition, 1>
            fixedPresets{{ { "Fast", fixedValues } }};
        const M20::Settings::SettingsSchema schema{
            definitions, fixedPresets };

        SettingsMenuFixture fixture;
        fixture.commands.presets[
            M20::Applications::EApplicationId::Pong] =
            M20::Settings::Presets(schema);
        fixture.states.ShowSettings();

        ASSERT_EQ(fixture.menu().GetSelectedPresetIndex(), 0);
        ASSERT_TRUE(fixture.menu().GetPresets()->IsFixedIndex(0));
        ASSERT_EQ(fixture.menu().GetPresets()->GetCount(), 2U);

        // Rename is blocked.
        fixture.states.OnSystemButtonPressed();
        EXPECT_FALSE(fixture.menu().IsRenaming());
        EXPECT_EQ(fixture.menu().GetMessage(), "Fixed preset");

        // Delete is blocked.
        fixture.states.OnJoystickLeft();
        fixture.HoldLeft();
        fixture.states.OnJoystickCentered();
        EXPECT_FALSE(fixture.menu().IsConfirmDelete());
        EXPECT_EQ(fixture.menu().GetMessage(), "Cannot delete");
        EXPECT_EQ(fixture.menu().GetPresets()->GetCount(), 2U);

        // Editing a setting is blocked; the value stays unchanged.
        fixture.states.OnJoystickDirectionChanged(RIGHT);
        fixture.states.OnJoystickCentered();
        ASSERT_EQ(fixture.states.GetCurrentState(),
            States::EState::S061_SelectSetting);
        fixture.states.OnJoystickButtonPressed();
        EXPECT_EQ(fixture.states.GetCurrentState(),
            States::EState::S061_SelectSetting);
        EXPECT_EQ(fixture.menu().GetMessage(), "Fixed preset");
        EXPECT_EQ(fixture.menu().GetPresets()->GetPreset(0)
            .GetSettings().GetValue("Level")->GetInt(), 9);
    }

    TEST(SettingsMenuStatesTest, ShortLeftStillLeavesPresetList)
    {
        SettingsMenuFixture fixture;
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S060_SelectPreset);

        fixture.states.OnJoystickDirectionChanged(LEFT);
        fixture.states.OnJoystickCentered();
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S040_ApplicationMode);
        EXPECT_FALSE(fixture.menu().IsConfirmDelete());
    }
} // namespace M27::SettingsMenuStatesTests

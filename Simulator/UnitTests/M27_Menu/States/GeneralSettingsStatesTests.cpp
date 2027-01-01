// @file GeneralSettingsStatesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../TestDoubles.hpp"
#include "../../../../main/M27_Menu/States/GeneralSettingsStates.hpp"
#include "../../../../main/M27_Menu/States/States.hpp"
#include <chrono>

namespace M27::GeneralSettingsStatesTests
{
    using namespace M27::MenuTests;
    using namespace std::chrono;
    using GeneralSettings = M27::States::GeneralSettingsStates;

    TEST(GeneralSettingsStatesTest, EnterSelectsFirstSetting)
    {
        StatesFixture fixture;
        fixture.GoToGeneralSettings();

        auto& general = fixture.states.GetGeneralSettingsStates();
        EXPECT_EQ(general.GetSelectedSettingIndex(), 0);
        EXPECT_EQ(general.GetEditSettingIndex(), 0);
        EXPECT_FALSE(general.IsEditing());
        EXPECT_EQ(GeneralSettings::GetSettingName(0), "7Seg Bright");
        EXPECT_EQ(GeneralSettings::GetSettingName(1), "Led Bright");
        EXPECT_EQ(GeneralSettings::GetSettingName(2), "Buzzer Volume");
    }

    TEST(GeneralSettingsStatesTest, SelectionWrapsThroughSettings)
    {
        StatesFixture fixture;
        fixture.GoToGeneralSettings();
        auto& general = fixture.states.GetGeneralSettingsStates();

        fixture.states.OnJoystickDown();
        EXPECT_EQ(general.GetSelectedSettingIndex(), 1);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(general.GetSelectedSettingIndex(), 2);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(general.GetSelectedSettingIndex(), 0);
        fixture.states.OnJoystickUp();
        EXPECT_EQ(general.GetSelectedSettingIndex(), 2);
    }

    TEST(GeneralSettingsStatesTest, FormatsValuesAndLimits)
    {
        EXPECT_EQ(GeneralSettings::FormatValue(0, 7), "7");
        EXPECT_EQ(GeneralSettings::FormatValue(1, 100), "100%");
        EXPECT_EQ(GeneralSettings::FormatValue(2, 50), "50%");
        EXPECT_EQ(GeneralSettings::FormatValue(2, 0), "Off");

        StatesFixture fixture;
        fixture.GoToGeneralSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();

        auto& general = fixture.states.GetGeneralSettingsStates();
        EXPECT_EQ(general.FormatEditValue(), "50%");
        EXPECT_EQ(general.FormatEditLimit(), "(0..50%)");
    }

    TEST(GeneralSettingsStatesTest, BuzzerEditClampsAndPlaysPreview)
    {
        StatesFixture fixture;
        fixture.GoToGeneralSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();
        auto& general = fixture.states.GetGeneralSettingsStates();
        ASSERT_EQ(general.GetEditSettingIndex(), 2);

        fixture.states.OnJoystickUp();
        EXPECT_EQ(fixture.commands.buzzerVolume, 50);
        EXPECT_EQ(fixture.commands.playBuzzerPreviewCalls, 0);

        fixture.states.OnJoystickDown();
        EXPECT_EQ(general.GetEditValue(), 45);
        EXPECT_EQ(fixture.commands.buzzerVolume, 45);
        EXPECT_EQ(fixture.commands.setBuzzerVolumeCalls, 1);
        EXPECT_EQ(fixture.commands.playBuzzerPreviewCalls, 1);
        EXPECT_EQ(fixture.commands.lastBuzzerPreviewVolume, 45);

        // Preview stops after 100 ms.
        fixture.time.Advance(milliseconds(99));
        EXPECT_FALSE(fixture.states.OnTimePassed());
        EXPECT_EQ(fixture.commands.stopBuzzerPreviewCalls, 0);
        fixture.time.Advance(milliseconds(1));
        EXPECT_FALSE(fixture.states.OnTimePassed());
        EXPECT_EQ(fixture.commands.stopBuzzerPreviewCalls, 1);
    }

    TEST(GeneralSettingsStatesTest, BuzzerZeroShowsOffAndStepsUpToFive)
    {
        StatesFixture fixture;
        fixture.commands.buzzerVolume = 5;
        fixture.GoToGeneralSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();

        fixture.states.OnJoystickDown();
        auto& general = fixture.states.GetGeneralSettingsStates();
        EXPECT_EQ(general.GetEditValue(), 0);
        EXPECT_EQ(general.FormatEditValue(), "Off");
        EXPECT_EQ(fixture.commands.buzzerVolume, 0);

        fixture.states.OnJoystickDown();
        EXPECT_EQ(general.GetEditValue(), 0);
        EXPECT_EQ(fixture.commands.buzzerVolume, 0);

        fixture.states.OnJoystickUp();
        EXPECT_EQ(general.GetEditValue(), 5);
        EXPECT_EQ(fixture.commands.buzzerVolume, 5);
    }

    TEST(GeneralSettingsStatesTest, LedBrightnessStepsByFiveAndClamps)
    {
        StatesFixture fixture;
        fixture.GoToGeneralSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();

        fixture.states.OnJoystickDown();
        EXPECT_EQ(fixture.commands.ledStripsBrightness, 95);
        EXPECT_EQ(fixture.commands.setLedStripsBrightnessCalls, 1);
        EXPECT_EQ(fixture.commands.playBuzzerPreviewCalls, 0);

        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickUp();
        EXPECT_EQ(fixture.commands.ledStripsBrightness, 100);
        EXPECT_EQ(fixture.commands.setLedStripsBrightnessCalls, 2);
    }

    TEST(GeneralSettingsStatesTest, AcceptKeepsValueAndCancelRestoresIt)
    {
        StatesFixture fixture;
        fixture.GoToGeneralSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();

        fixture.states.OnJoystickDown();
        EXPECT_EQ(fixture.commands.buzzerVolume, 45);
        EXPECT_EQ(fixture.commands.setBuzzerVolumeCalls, 1);
        fixture.states.OnJoystickButtonPressed();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_GeneralSettings);
        EXPECT_EQ(fixture.commands.buzzerVolume, 45);
        EXPECT_EQ(fixture.commands.stopBuzzerPreviewCalls, 1);

        fixture.states.OnJoystickButtonPressed();
        fixture.states.OnJoystickUp();
        EXPECT_EQ(fixture.commands.buzzerVolume, 50);
        fixture.states.OnSystemButtonPressed();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_GeneralSettings);
        EXPECT_EQ(fixture.commands.buzzerVolume, 45);
        EXPECT_GE(fixture.commands.stopBuzzerPreviewCalls, 2);
    }

    TEST(GeneralSettingsStatesTest, SystemButtonOnListLeavesAndSaves)
    {
        StatesFixture fixture;
        fixture.GoToGeneralSettings();

        fixture.states.OnSystemButtonPressed();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 1);
    }

    TEST(GeneralSettingsStatesTest, HoldingUpRepeatsSelectionMove)
    {
        StatesFixture fixture;
        fixture.GoToGeneralSettings();

        fixture.states.OnJoystickUp();
        EXPECT_EQ(
            fixture.states.GetGeneralSettingsStates().GetSelectedSettingIndex(),
            2);
        fixture.time.Advance(milliseconds(499));
        EXPECT_FALSE(fixture.states.OnTimePassed());
        fixture.time.Advance(milliseconds(1));
        EXPECT_TRUE(fixture.states.OnTimePassed());
        EXPECT_EQ(
            fixture.states.GetGeneralSettingsStates().GetSelectedSettingIndex(),
            1);

        fixture.states.OnJoystickCentered();
        fixture.time.Advance(milliseconds(500));
        EXPECT_FALSE(fixture.states.OnTimePassed());
    }

    TEST(GeneralSettingsStatesTest, HoldingDownRepeatsLedStep)
    {
        StatesFixture fixture;
        fixture.GoToGeneralSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();

        fixture.states.OnJoystickDown();
        EXPECT_EQ(fixture.commands.ledStripsBrightness, 95);
        fixture.time.Advance(milliseconds(500));
        EXPECT_TRUE(fixture.states.OnTimePassed());
        EXPECT_EQ(fixture.commands.ledStripsBrightness, 90);
    }
} // namespace M27::GeneralSettingsStatesTests

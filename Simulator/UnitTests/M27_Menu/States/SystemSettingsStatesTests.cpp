// @file SystemSettingsStatesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../TestDoubles.hpp"
#include "../../../../main/M27_Menu/States/SystemSettingsStates.hpp"
#include "../../../../main/M27_Menu/States/States.hpp"
#include <chrono>

namespace M27::SystemSettingsStatesTests
{
    using namespace M27::MenuTests;
    using namespace std::chrono;
    using SystemSettings = M27::States::SystemSettingsStates;

    TEST(SystemSettingsStatesTest, EnterSelectsFirstSetting)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();

        auto& system = fixture.states.GetSystemSettingsStates();
        EXPECT_EQ(system.GetSelectedSettingIndex(), 0);
        EXPECT_EQ(system.GetEditSettingIndex(), 0);
        EXPECT_FALSE(system.IsEditing());
        EXPECT_EQ(SystemSettings::GetSettingName(0), "7Seg Bright");
        EXPECT_EQ(SystemSettings::GetSettingName(1), "Led Bright");
        EXPECT_EQ(SystemSettings::GetSettingName(2), "Buzzer Volume");
        EXPECT_EQ(SystemSettings::GetSettingName(3), "Sound Enabled");
        EXPECT_EQ(SystemSettings::GetSettingName(4), "Lcd Backlight");
        EXPECT_EQ(SystemSettings::GetSettingName(5), "Reset Defaults");
        EXPECT_EQ(SystemSettings::NUMBER_OF_SETTINGS, 6);
        EXPECT_FALSE(SystemSettings::IsActionSetting(0));
        EXPECT_TRUE(SystemSettings::IsActionSetting(5));
    }

    TEST(SystemSettingsStatesTest, SelectionWrapsThroughSettings)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();
        auto& system = fixture.states.GetSystemSettingsStates();

        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetSelectedSettingIndex(), 1);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetSelectedSettingIndex(), 2);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetSelectedSettingIndex(), 3);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetSelectedSettingIndex(), 4);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetSelectedSettingIndex(), 5);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetSelectedSettingIndex(), 0);
        fixture.states.OnJoystickUp();
        EXPECT_EQ(system.GetSelectedSettingIndex(), 5);
    }

    TEST(SystemSettingsStatesTest, FormatsValuesAndLimits)
    {
        EXPECT_EQ(SystemSettings::FormatValue(0, 7), "7");
        EXPECT_EQ(SystemSettings::FormatValue(1, 100), "100%");
        EXPECT_EQ(SystemSettings::FormatValue(2, 50), "50%");
        EXPECT_EQ(SystemSettings::FormatValue(2, 0), "Off");
        EXPECT_EQ(SystemSettings::FormatValue(3, 1), "On");
        EXPECT_EQ(SystemSettings::FormatValue(3, 0), "Off");
        EXPECT_EQ(SystemSettings::FormatValue(4, 1), "On");
        EXPECT_EQ(SystemSettings::FormatValue(4, 0), "Off");
        EXPECT_EQ(SystemSettings::FormatValue(5, 0), "");

        StatesFixture fixture;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();

        auto& system = fixture.states.GetSystemSettingsStates();
        EXPECT_EQ(system.FormatEditValue(), "50%");
        EXPECT_EQ(system.FormatEditLimit(), "(0..50%)");
    }

    TEST(SystemSettingsStatesTest, BuzzerEditClampsAndPlaysPreview)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();
        auto& system = fixture.states.GetSystemSettingsStates();
        ASSERT_EQ(system.GetEditSettingIndex(), 2);

        fixture.states.OnJoystickUp();
        EXPECT_EQ(fixture.commands.buzzerVolume, 50);
        EXPECT_EQ(fixture.commands.playBuzzerPreviewCalls, 0);

        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetEditValue(), 45);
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

    TEST(SystemSettingsStatesTest, BuzzerZeroShowsOffAndStepsUpToFive)
    {
        StatesFixture fixture;
        fixture.commands.buzzerVolume = 5;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();

        fixture.states.OnJoystickDown();
        auto& system = fixture.states.GetSystemSettingsStates();
        EXPECT_EQ(system.GetEditValue(), 0);
        EXPECT_EQ(system.FormatEditValue(), "Off");
        EXPECT_EQ(fixture.commands.buzzerVolume, 0);

        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetEditValue(), 0);
        EXPECT_EQ(fixture.commands.buzzerVolume, 0);

        fixture.states.OnJoystickUp();
        EXPECT_EQ(system.GetEditValue(), 5);
        EXPECT_EQ(fixture.commands.buzzerVolume, 5);
    }

    TEST(SystemSettingsStatesTest, LedBrightnessStepsByFiveAndClamps)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();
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

    TEST(SystemSettingsStatesTest, AcceptKeepsValueAndCancelRestoresIt)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();

        fixture.states.OnJoystickDown();
        EXPECT_EQ(fixture.commands.buzzerVolume, 45);
        EXPECT_EQ(fixture.commands.setBuzzerVolumeCalls, 1);
        fixture.states.OnJoystickButtonPressed();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
        EXPECT_EQ(fixture.commands.buzzerVolume, 45);
        EXPECT_EQ(fixture.commands.stopBuzzerPreviewCalls, 1);

        fixture.states.OnJoystickButtonPressed();
        fixture.states.OnJoystickUp();
        EXPECT_EQ(fixture.commands.buzzerVolume, 50);
        fixture.states.OnSystemButtonPressed();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
        EXPECT_EQ(fixture.commands.buzzerVolume, 45);
        EXPECT_GE(fixture.commands.stopBuzzerPreviewCalls, 2);
    }

    TEST(SystemSettingsStatesTest, SystemButtonOnListLeavesAndSaves)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();

        fixture.states.OnSystemButtonPressed();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 1);
    }

    TEST(SystemSettingsStatesTest, SoundEnabledTogglesAndFormats)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickButtonPressed();
        auto& system = fixture.states.GetSystemSettingsStates();
        ASSERT_EQ(system.GetEditSettingIndex(), 3);
        EXPECT_EQ(system.GetEditValue(), 1);
        EXPECT_EQ(system.FormatEditValue(), "On");
        EXPECT_EQ(system.FormatEditLimit(), "(Off/On)");

        fixture.states.OnJoystickUp();
        EXPECT_EQ(system.GetEditValue(), 1);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetEditValue(), 0);
        EXPECT_EQ(fixture.commands.soundEnabled, false);
        EXPECT_EQ(fixture.commands.setSoundEnabledCalls, 1);
        EXPECT_EQ(fixture.commands.playBuzzerPreviewCalls, 0);

        fixture.states.OnJoystickUp();
        EXPECT_EQ(fixture.commands.soundEnabled, true);
        EXPECT_EQ(fixture.commands.setSoundEnabledCalls, 2);
    }

    TEST(SystemSettingsStatesTest, LcdBacklightTogglesAndFormats)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickButtonPressed();
        auto& system = fixture.states.GetSystemSettingsStates();
        ASSERT_EQ(system.GetEditSettingIndex(), 4);
        EXPECT_EQ(system.GetEditValue(), 1);
        EXPECT_EQ(system.FormatEditValue(), "On");
        EXPECT_EQ(system.FormatEditLimit(), "(Off/On)");

        fixture.states.OnJoystickUp();
        EXPECT_EQ(system.GetEditValue(), 1);
        fixture.states.OnJoystickDown();
        EXPECT_EQ(system.GetEditValue(), 0);
        EXPECT_FALSE(fixture.commands.lcdBacklightEnabled);
        EXPECT_EQ(fixture.commands.setLcdBacklightEnabledCalls, 1);
        EXPECT_EQ(fixture.commands.playBuzzerPreviewCalls, 0);

        fixture.states.OnJoystickUp();
        EXPECT_TRUE(fixture.commands.lcdBacklightEnabled);
        EXPECT_EQ(fixture.commands.setLcdBacklightEnabledCalls, 2);
    }

    TEST(SystemSettingsStatesTest, ResetDefaultsRequiresConfirmationAndApplies)
    {
        StatesFixture fixture;
        fixture.commands.sevenSegmentBrightness = 3;
        fixture.commands.ledStripsBrightness = 40;
        fixture.commands.buzzerVolume = 20;
        fixture.commands.soundEnabled = false;
        fixture.commands.lcdBacklightEnabled = false;
        fixture.GoToSystemSettings();
        auto& system = fixture.states.GetSystemSettingsStates();

        fixture.states.OnJoystickUp();
        ASSERT_EQ(system.GetSelectedSettingIndex(), 5);

        fixture.states.OnJoystickRight();
        EXPECT_TRUE(system.IsConfirmResetSystemSettings());
        EXPECT_EQ(fixture.commands.resetSystemSettingsCalls, 0);
        EXPECT_EQ(fixture.commands.buzzerVolume, 20);

        fixture.states.OnJoystickButtonPressed();
        EXPECT_FALSE(system.IsConfirmResetSystemSettings());
        EXPECT_EQ(fixture.commands.resetSystemSettingsCalls, 1);
        EXPECT_EQ(fixture.commands.sevenSegmentBrightness, 7);
        EXPECT_EQ(fixture.commands.ledStripsBrightness, 100);
        EXPECT_EQ(fixture.commands.buzzerVolume, 50);
        EXPECT_TRUE(fixture.commands.soundEnabled);
        EXPECT_TRUE(fixture.commands.lcdBacklightEnabled);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
    }

    TEST(SystemSettingsStatesTest, ResetConfirmationCancelsOnNavigation)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();
        auto& system = fixture.states.GetSystemSettingsStates();
        fixture.states.OnJoystickUp();
        ASSERT_EQ(system.GetSelectedSettingIndex(), 5);

        fixture.states.OnJoystickButtonPressed();
        ASSERT_TRUE(system.IsConfirmResetSystemSettings());
        fixture.states.OnJoystickUp();
        EXPECT_FALSE(system.IsConfirmResetSystemSettings());
        EXPECT_EQ(system.GetSelectedSettingIndex(), 4);
        EXPECT_EQ(fixture.commands.resetSystemSettingsCalls, 0);

        fixture.states.OnJoystickDown();
        ASSERT_EQ(system.GetSelectedSettingIndex(), 5);
        fixture.states.OnJoystickRight();
        ASSERT_TRUE(system.IsConfirmResetSystemSettings());
        fixture.states.OnSystemButtonPressed();
        EXPECT_FALSE(system.IsConfirmResetSystemSettings());
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 0);

        fixture.states.OnJoystickButtonPressed();
        ASSERT_TRUE(system.IsConfirmResetSystemSettings());
        fixture.states.OnJoystickLeft();
        EXPECT_FALSE(system.IsConfirmResetSystemSettings());
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 0);
        EXPECT_EQ(fixture.commands.resetSystemSettingsCalls, 0);
    }

    TEST(SystemSettingsStatesTest, HoldingUpRepeatsSelectionMove)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();

        fixture.states.OnJoystickUp();
        EXPECT_EQ(
            fixture.states.GetSystemSettingsStates().GetSelectedSettingIndex(),
            5);
        fixture.time.Advance(milliseconds(499));
        EXPECT_FALSE(fixture.states.OnTimePassed());
        fixture.time.Advance(milliseconds(1));
        EXPECT_TRUE(fixture.states.OnTimePassed());
        EXPECT_EQ(
            fixture.states.GetSystemSettingsStates().GetSelectedSettingIndex(),
            4);

        fixture.states.OnJoystickCentered();
        fixture.time.Advance(milliseconds(500));
        EXPECT_FALSE(fixture.states.OnTimePassed());
    }

    TEST(SystemSettingsStatesTest, HoldingDownRepeatsLedStep)
    {
        StatesFixture fixture;
        fixture.GoToSystemSettings();
        fixture.states.OnJoystickDown();
        fixture.states.OnJoystickButtonPressed();

        fixture.states.OnJoystickDown();
        EXPECT_EQ(fixture.commands.ledStripsBrightness, 95);
        fixture.time.Advance(milliseconds(500));
        EXPECT_TRUE(fixture.states.OnTimePassed());
        EXPECT_EQ(fixture.commands.ledStripsBrightness, 90);
    }
} // namespace M27::SystemSettingsStatesTests

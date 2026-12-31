// @file InputProfilesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M20_Applications/Inputs/InputProfiles.hpp"

#include <array>

namespace
{
    using EInputId = M30::Types::EInputId;
    using EInputKind = M20::Inputs::EInputKind;
    using InputProfiles = M20::Inputs::InputProfiles;
    using InputSettings = M20::Inputs::InputSettings;
    using Settings = std::array<
        InputSettings,
        M20::Inputs::NUMBER_OF_INPUTS>;

    void ExpectSinglePressWithDebounce(
        const Settings& settings,
        EInputId id,
        uint16_t debounceMs)
    {
        const auto& value = settings[static_cast<std::size_t>(id)];
        CHECK(value.kind == EInputKind::SinglePress);
        CHECK_EQ(value.debounceMs, debounceMs);
        CHECK(value.IsValid());
    }

    void ExpectDefaultSettings(const Settings& settings)
    {
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player1JoystickUp,
            InputProfiles::DIRECTION_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player1JoystickDown,
            InputProfiles::DIRECTION_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player1JoystickLeft,
            InputProfiles::DIRECTION_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player1JoystickRight,
            InputProfiles::DIRECTION_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player2JoystickUp,
            InputProfiles::DIRECTION_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player2JoystickDown,
            InputProfiles::DIRECTION_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player2JoystickLeft,
            InputProfiles::DIRECTION_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player2JoystickRight,
            InputProfiles::DIRECTION_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player1JoystickButton,
            InputProfiles::BUTTON_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::Player2JoystickButton,
            InputProfiles::BUTTON_DEBOUNCE_MS);
        ExpectSinglePressWithDebounce(
            settings, EInputId::SystemButton,
            InputProfiles::SYSTEM_BUTTON_DEBOUNCE_MS);
    }
}

TEST(InputProfilesTest, DefaultSettingsUseSinglePressAndSuggestedDebounce)
{
    ExpectDefaultSettings(InputProfiles::GetDefaultSettings());
}

TEST(InputProfilesTest, MenuSettingsEqualDefaultSettings)
{
    const Settings defaults = InputProfiles::GetDefaultSettings();
    const Settings menu = InputProfiles::GetMenuSettings();

    ExpectDefaultSettings(menu);
    for (std::size_t index = 0; index < menu.size(); ++index)
    {
        CHECK(menu[index].kind == defaults[index].kind);
        CHECK_EQ(menu[index].debounceMs, defaults[index].debounceMs);
        CHECK_EQ(menu[index].doublePressGapMs,
            defaults[index].doublePressGapMs);
        CHECK_EQ(menu[index].longPressStartMs,
            defaults[index].longPressStartMs);
        CHECK_EQ(menu[index].repeatIntervalMs,
            defaults[index].repeatIntervalMs);
    }
}

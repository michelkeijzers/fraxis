// @file InputProfiles.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "InputTypes.hpp"
#include <array>

namespace M20::Inputs
{
    /// @brief Default input settings for the device and the menu.
    class InputProfiles
    {
    public:
        static constexpr uint16_t DIRECTION_DEBOUNCE_MS = 3;
        static constexpr uint16_t BUTTON_DEBOUNCE_MS = 5;
        static constexpr uint16_t SYSTEM_BUTTON_DEBOUNCE_MS = 20;

        [[nodiscard]] static std::array<InputSettings, NUMBER_OF_INPUTS>
            GetDefaultSettings();

        [[nodiscard]] static std::array<InputSettings, NUMBER_OF_INPUTS>
            GetMenuSettings();
    };
}

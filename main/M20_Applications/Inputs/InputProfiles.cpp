// @file InputProfiles.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "InputProfiles.hpp"

namespace M20::Inputs
{
    namespace
    {
        using EInputId = M30::Types::EInputId;

        uint16_t GetDebounceMs(EInputId id)
        {
            using enum EInputId;
            switch (id)
            {
            case Player1JoystickUp:
            case Player1JoystickDown:
            case Player1JoystickLeft:
            case Player1JoystickRight:
            case Player2JoystickUp:
            case Player2JoystickDown:
            case Player2JoystickLeft:
            case Player2JoystickRight:
                return InputProfiles::DIRECTION_DEBOUNCE_MS;

            case Player1JoystickButton:
            case Player2JoystickButton:
                return InputProfiles::BUTTON_DEBOUNCE_MS;

            case SystemButton:
                return InputProfiles::SYSTEM_BUTTON_DEBOUNCE_MS;

            case Last:
                return InputProfiles::BUTTON_DEBOUNCE_MS;
            }

            return InputProfiles::BUTTON_DEBOUNCE_MS;
        }
    }

    std::array<InputSettings, NUMBER_OF_INPUTS>
    InputProfiles::GetDefaultSettings()
    {
        std::array<InputSettings, NUMBER_OF_INPUTS> settings{};

        for (std::size_t index = 0; index < NUMBER_OF_INPUTS; ++index)
        {
            const auto id = static_cast<EInputId>(index);
            settings[index].kind = EInputKind::SinglePress;
            settings[index].debounceMs = GetDebounceMs(id);
        }

        return settings;
    }

    std::array<InputSettings, NUMBER_OF_INPUTS>
    InputProfiles::GetMenuSettings()
    {
        return GetDefaultSettings();
    }
}

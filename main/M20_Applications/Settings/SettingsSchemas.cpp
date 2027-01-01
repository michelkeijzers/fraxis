// @file SettingsSchemas.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SettingsSchemas.hpp"
#include <array>

namespace M20::Settings::SettingsSchemas
{
    namespace
    {
        // Pong settings.
        constexpr std::array<EnumOption, 4> BALL_SPEED_OPTIONS{ {
            { "Low", 0 },
            { "Medium", 1 },
            { "High", 2 },
            { "Dynamic", 3 }
        } };

        constexpr std::array<EnumOption, 3> PADDLE_SIZE_OPTIONS{ {
            { "Small", 1 },
            { "Medium", 2 },
            { "Large", 3 }
        } };

        // Values are passive buzzer duty cycle percentages.
        constexpr std::array<EnumOption, 3> VOLUME_OPTIONS{ {
            { "Low", 10 },
            { "Medium", 25 },
            { "High", 50 }
        } };

        const std::array<SettingDefinition, 8> PONG_DEFINITIONS{ {
            MakeIntSetting("Target Score", 11, 0, 99, 1, "Unlimited"),
            MakeIntSetting("Max Lives", 0, 0, 10, 1, "Unlimited"),
            MakeIntSetting("Timed", 0, 0, 300, 10, "Off"),
            MakeEnumSetting("Ball Speed", 1, BALL_SPEED_OPTIONS),
            MakeEnumSetting("Paddle Size", 1, PADDLE_SIZE_OPTIONS),
            MakeBoolSetting("Sound", true),
            MakeEnumSetting("Volume", 2, VOLUME_OPTIONS),
            MakeStringSetting("Player Name", "PLAYER", 8)
        } };

        // AutoRun settings.
        constexpr std::array<EnumOption, 3> DEMO_MODE_OPTIONS{ {
            { "Random", 0 },
            { "Sequenced", 1 },
            { "Clock", 2 }
        } };

        const std::array<SettingDefinition, 5> AUTO_RUN_DEFINITIONS{ {
            MakeIntSetting("Brightness", 50, 0, 100, 5),
            MakeFloatSetting("Speed", 1.0F, 0.5F, 10.0F, 0.5F),
            MakeEnumSetting("Demo Mode", 0, DEMO_MODE_OPTIONS),
            MakeBoolSetting("Show Clock", true),
            MakeStringSetting("Label", "AUTORUN", 16)
        } };

        // Fixed Pong presets.
        const std::array<FixedSettingValue, 8> PONG_CLASSIC_VALUES{{
            MakeFixedIntValue("Target Score", 11),
            MakeFixedIntValue("Max Lives", 0),
            MakeFixedIntValue("Timed", 0),
            MakeFixedEnumValue("Ball Speed", 1),
            MakeFixedEnumValue("Paddle Size", 1),
            MakeFixedBoolValue("Sound", true),
            MakeFixedEnumValue("Volume", 2),
            MakeFixedStringValue("Player Name", "PLAYER")
        } };

        const std::array<FixedSettingValue, 8> PONG_TURBO_VALUES{{
            MakeFixedIntValue("Target Score", 10),
            MakeFixedIntValue("Max Lives", 0),
            MakeFixedIntValue("Timed", 0),
            MakeFixedEnumValue("Ball Speed", 2),
            MakeFixedEnumValue("Paddle Size", 0),
            MakeFixedBoolValue("Sound", false),
            MakeFixedEnumValue("Volume", 2),
            MakeFixedStringValue("Player Name", "TURBO")
        } };

        const std::array<FixedPresetDefinition, 2> PONG_FIXED_PRESETS{{
            { "Classic", PONG_CLASSIC_VALUES },
            { "Turbo", PONG_TURBO_VALUES }
        } };

        // Fixed AutoRun presets.
        const std::array<FixedSettingValue, 5> AUTO_RUN_STANDARD_VALUES{{
            MakeFixedIntValue("Brightness", 50),
            MakeFixedFloatValue("Speed", 1.0F),
            MakeFixedEnumValue("Demo Mode", 0),
            MakeFixedBoolValue("Show Clock", true),
            MakeFixedStringValue("Label", "AUTORUN")
        } };

        const std::array<FixedSettingValue, 5> AUTO_RUN_CLOCK_VALUES{{
            MakeFixedIntValue("Brightness", 75),
            MakeFixedFloatValue("Speed", 1.0F),
            MakeFixedEnumValue("Demo Mode", 2),
            MakeFixedBoolValue("Show Clock", true),
            MakeFixedStringValue("Label", "CLOCK")
        } };

        const std::array<FixedPresetDefinition, 2> AUTO_RUN_FIXED_PRESETS{{
            { "Standard", AUTO_RUN_STANDARD_VALUES },
            { "Clock", AUTO_RUN_CLOCK_VALUES }
        } };

        const std::array<SettingDefinition, 0> EMPTY_DEFINITIONS{};
    }

    /* static */ const SettingsSchema& Get(
        M20::Applications::EApplicationId applicationId)
    {
        static const SettingsSchema pongSchema{
            PONG_DEFINITIONS, PONG_FIXED_PRESETS };
        static const SettingsSchema autoRunSchema{
            AUTO_RUN_DEFINITIONS, AUTO_RUN_FIXED_PRESETS };
        static const SettingsSchema emptySchema{ EMPTY_DEFINITIONS };

        switch (applicationId)
        {
        case M20::Applications::EApplicationId::Pong:
            return pongSchema;

        case M20::Applications::EApplicationId::AutoRun:
            return autoRunSchema;

        default:
            return emptySchema;
        }
    }
} // namespace M20::Settings::SettingsSchemas

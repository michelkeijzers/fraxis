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

        const std::array<SettingDefinition, 8> PONG_DEFINITIONS{ {
            MakeIntSetting("Target Score", 11, 0, 99, 1, "Unlimited"),
            MakeIntSetting("Max Lives", 0, 0, 10, 1, "Unlimited"),
            MakeIntSetting("Timed", 0, 0, 300, 10, "Off"),
            MakeEnumSetting("Ball Speed", 1, BALL_SPEED_OPTIONS),
            MakeEnumSetting("Paddle Size", 1, PADDLE_SIZE_OPTIONS),
            MakeBoolSetting("Sound Enabled", true),
            MakeIntSetting("Volume", 100, 0, 200, 10, "Off"),
            MakeIntSetting("Brightness", 100, 0, 200, 10, "Off")
        } };

        // AutoRun settings.
        constexpr std::array<EnumOption, 3> DEMO_MODE_OPTIONS{ {
            { "Random", 0 },
            { "Sequenced", 1 },
            { "Clock", 2 }
        } };

        const std::array<SettingDefinition, 6> AUTO_RUN_DEFINITIONS{ {
            MakeFloatSetting("Speed", 1.0F, 0.5F, 10.0F, 0.5F),
            MakeEnumSetting("Demo Mode", 0, DEMO_MODE_OPTIONS),
            MakeBoolSetting("Show Clock", true),
            MakeBoolSetting("Sound Enabled", true),
            MakeIntSetting("Volume", 100, 0, 200, 10, "Off"),
            MakeIntSetting("Brightness", 100, 0, 200, 10, "Off")
        } };

        // Color Patterns settings.
        constexpr std::array<EnumOption, 11> COLOR_PATTERN_TYPE_OPTIONS{ {
            { "Rainbow", 0 },
            { "Plasma", 1 },
            { "Ripple", 2 },
            { "Fire", 3 },
            { "Matrix Rain", 4 },
            { "Snake Race", 5 },
            { "Galaxy", 6 },
            { "Knight Rider", 7 },
            { "Stroboscope", 8 },
            { "Starfield", 9 },
            { "Bouncing Balls", 10 }
        } };

        constexpr std::array<EnumOption, 7> COLOR_PATTERN_PALETTE_OPTIONS{ {
            { "Spectrum", 0 },
            { "Fire", 1 },
            { "Ocean", 2 },
            { "Neon", 3 },
            { "Pastel", 4 },
            { "Monochrome", 5 },
            { "Cyberpunk", 6 }
        } };

        constexpr std::array<EnumOption, 4> COLOR_PATTERN_DENSITY_OPTIONS{ {
            { "Low", 0 },
            { "Medium", 1 },
            { "High", 2 },
            { "Ultra", 3 }
        } };

        constexpr std::array<EnumOption, 4> COLOR_PATTERN_DIRECTION_OPTIONS{ {
            { "Forward", 0 },
            { "Reverse", 1 },
            { "Bounce", 2 },
            { "Radial", 3 }
        } };

        constexpr std::array<EnumOption, 5> COLOR_PATTERN_AUTO_CYCLE_OPTIONS{ {
            { "Off", 0 },
            { "5s", 5 },
            { "10s", 10 },
            { "30s", 30 },
            { "60s", 60 }
        } };

        const std::array<SettingDefinition, 7> COLOR_PATTERNS_DEFINITIONS{ {
            MakeEnumSetting(
                "Pattern Type", 0, COLOR_PATTERN_TYPE_OPTIONS),
            MakeEnumSetting(
                "Color Palette", 0, COLOR_PATTERN_PALETTE_OPTIONS),
            MakeIntSetting("Animation Speed", 100, 10, 200, 10),
            MakeEnumSetting(
                "Pattern Density", 1, COLOR_PATTERN_DENSITY_OPTIONS),
            MakeEnumSetting(
                "Direction", 0, COLOR_PATTERN_DIRECTION_OPTIONS),
            MakeIntSetting("Brightness", 100, 10, 100, 10),
            MakeEnumSetting(
                "Auto-Cycle", 0, COLOR_PATTERN_AUTO_CYCLE_OPTIONS)
        } };

        // Fixed Pong presets.
        const std::array<FixedSettingValue, 8> PONG_CLASSIC_VALUES{{
            MakeFixedIntValue("Target Score", 11),
            MakeFixedIntValue("Max Lives", 0),
            MakeFixedIntValue("Timed", 0),
            MakeFixedEnumValue("Ball Speed", 1),
            MakeFixedEnumValue("Paddle Size", 1),
            MakeFixedBoolValue("Sound Enabled", true),
            MakeFixedIntValue("Volume", 100),
            MakeFixedIntValue("Brightness", 100)
        } };

        const std::array<FixedSettingValue, 8> PONG_TURBO_VALUES{{
            MakeFixedIntValue("Target Score", 10),
            MakeFixedIntValue("Max Lives", 0),
            MakeFixedIntValue("Timed", 0),
            MakeFixedEnumValue("Ball Speed", 2),
            MakeFixedEnumValue("Paddle Size", 0),
            MakeFixedBoolValue("Sound Enabled", false),
            MakeFixedIntValue("Volume", 100),
            MakeFixedIntValue("Brightness", 100)
        } };

        const std::array<FixedPresetDefinition, 2> PONG_FIXED_PRESETS{{
            { "Classic", PONG_CLASSIC_VALUES },
            { "Turbo", PONG_TURBO_VALUES }
        } };

        // Fixed AutoRun presets.
        const std::array<FixedSettingValue, 6> AUTO_RUN_STANDARD_VALUES{{
            MakeFixedFloatValue("Speed", 1.0F),
            MakeFixedEnumValue("Demo Mode", 0),
            MakeFixedBoolValue("Show Clock", true),
            MakeFixedBoolValue("Sound Enabled", true),
            MakeFixedIntValue("Volume", 100),
            MakeFixedIntValue("Brightness", 100)
        } };

        const std::array<FixedSettingValue, 6> AUTO_RUN_CLOCK_VALUES{{
            MakeFixedFloatValue("Speed", 1.0F),
            MakeFixedEnumValue("Demo Mode", 2),
            MakeFixedBoolValue("Show Clock", true),
            MakeFixedBoolValue("Sound Enabled", true),
            MakeFixedIntValue("Volume", 100),
            MakeFixedIntValue("Brightness", 100)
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
        static const SettingsSchema colorPatternsSchema{
            COLOR_PATTERNS_DEFINITIONS };
        static const SettingsSchema emptySchema{ EMPTY_DEFINITIONS };

        switch (applicationId)
        {
        case M20::Applications::EApplicationId::Pong:
            return pongSchema;

        case M20::Applications::EApplicationId::AutoRun:
            return autoRunSchema;

        case M20::Applications::EApplicationId::ColorPatterns:
            return colorPatternsSchema;

        default:
            return emptySchema;
        }
    }
} // namespace M20::Settings::SettingsSchemas

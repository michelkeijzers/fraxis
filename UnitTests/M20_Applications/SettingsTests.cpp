// @file SettingsTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M20_Applications/Settings/SettingsModel.hpp"
#include "M20_Applications/Settings/Presets.hpp"
#include "M20_Applications/Settings/SettingsSchemas.hpp"
#include "M20_Applications/Settings/ApplicationFileFormat.hpp"
#include "M20_Applications/Settings/ApplicationFileSerializer.hpp"
#include <array>
#include <cmath>
#include <cstring>
#include <string>

namespace
{
    using namespace M20::Settings;

    constexpr std::array<EnumOption, 3> COLOUR_OPTIONS{ {
        { "Red", 10 },
        { "Green", 20 },
        { "Blue", 30 }
    } };

    const std::array<SettingDefinition, 5> ALL_TYPES{ {
        MakeIntSetting("Count", 5, 1, 10, 1),
        MakeFloatSetting("Factor", 1.5F, 0.5F, 5.0F, 0.5F),
        MakeStringSetting("Name", "TEST", 6),
        MakeBoolSetting("Enabled", true),
        MakeEnumSetting("Colour", 2, COLOUR_OPTIONS)
    } };

    const SettingsSchema ALL_TYPES_SCHEMA{ ALL_TYPES };

    const std::array<SettingDefinition, 5> REORDERED_TYPES{ {
        MakeEnumSetting("Colour", 0, COLOUR_OPTIONS),
        MakeBoolSetting("Enabled", false),
        MakeStringSetting("Name", "OTHER", 6),
        MakeFloatSetting("Factor", 2.0F, 0.5F, 5.0F, 0.5F),
        MakeIntSetting("Count", 1, 1, 10, 1)
    } };

    const SettingsSchema REORDERED_SCHEMA{ REORDERED_TYPES };

    TEST(SettingsModelTest, DefaultValuesComeFromSchema)
    {
        Settings settings{ ALL_TYPES_SCHEMA };

        CHECK_EQ(settings.GetCount(), 5);
        CHECK_EQ(settings.GetValue("Count")->GetInt(), 5);
        CHECK(std::fabs(settings.GetValue("Factor")->GetFloat() - 1.5F) < 0.001F);
        CHECK(settings.GetValue("Name")->GetString() == "TEST");
        CHECK(settings.GetValue("Enabled")->GetBool());
        CHECK_EQ(settings.GetValue("Colour")->GetEnumIndex(), 2);
        CHECK(settings.GetValue("Colour")->GetEnumName() == "Blue");
        CHECK_EQ(settings.GetValue("Colour")->GetEnumValue(), 30);
        CHECK(settings.GetValue("Missing") == nullptr);
    }

    TEST(SettingsModelTest, ValuesClampAndTruncate)
    {
        Settings settings{ ALL_TYPES_SCHEMA };

        settings.GetValue("Count")->SetInt(99);
        CHECK_EQ(settings.GetValue("Count")->GetInt(), 10);
        settings.GetValue("Count")->SetInt(-4);
        CHECK_EQ(settings.GetValue("Count")->GetInt(), 1);

        settings.GetValue("Factor")->SetFloat(100.0F);
        CHECK(std::fabs(settings.GetValue("Factor")->GetFloat() - 5.0F) < 0.001F);

        settings.GetValue("Name")->SetString("ABCDEFGH");
        CHECK(settings.GetValue("Name")->GetString() == "ABCDEF");

        settings.GetValue("Enabled")->ToggleBool();
        CHECK(!settings.GetValue("Enabled")->GetBool());

        settings.GetValue("Colour")->SetEnumIndex(9);
        CHECK_EQ(settings.GetValue("Colour")->GetEnumIndex(), 2);
        settings.GetValue("Colour")->SetEnumIndex(0);
        CHECK(settings.GetValue("Colour")->GetEnumName() == "Red");
        CHECK_EQ(settings.GetValue("Colour")->GetEnumValue(), 10);
    }

    TEST(PresetsTest, StartsWithDefaultPreset)
    {
        Presets presets{ ALL_TYPES_SCHEMA };

        CHECK(presets.IsInitialized());
        CHECK_EQ(presets.GetCount(), 1);
        CHECK(presets.GetPreset(0).GetName() == "Default");
        CHECK_EQ(presets.GetLastSelectedIndex(), 0);
        CHECK_EQ(presets.GetSelectedPreset().GetSettings().GetCount(), 5);
    }

    TEST(FixedPresetsTest, ApplicationFixedPresetsAreValid)
    {
        using M20::Applications::EApplicationId;
        for (uint8_t index = 0;
             index < static_cast<uint8_t>(EApplicationId::Count);
             index++)
        {
            const SettingsSchema& schema =
                SettingsSchemas::Get(static_cast<EApplicationId>(index));
            CHECK(Presets::IsValidFixedPresets(schema));
        }
    }

    TEST(FixedPresetsTest, ValidationRejectsInvalidFixedPresets)
    {
        const std::array<SettingDefinition, 2> definitions{{
            MakeIntSetting("Level", 5, 1, 10, 1),
            MakeEnumSetting("Colour", 0, COLOUR_OPTIONS) }};
        const std::array<FixedSettingValue, 1> validValues{{
            MakeFixedIntValue("Level", 9) }};
        const std::array<FixedPresetDefinition, 1> validPresets{{
            { "Fast", validValues } }};
        CHECK(Presets::IsValidFixedPresets(
            SettingsSchema{ definitions, validPresets }));

        const std::array<FixedSettingValue, 1> wrongType{{
            MakeFixedBoolValue("Level", true) }};
        const std::array<FixedPresetDefinition, 1> wrongTypePresets{{
            { "Fast", wrongType } }};
        CHECK(!Presets::IsValidFixedPresets(
            SettingsSchema{ definitions, wrongTypePresets }));

        const std::array<FixedSettingValue, 1> outOfRange{{
            MakeFixedIntValue("Level", 11) }};
        const std::array<FixedPresetDefinition, 1> outOfRangePresets{{
            { "Fast", outOfRange } }};
        CHECK(!Presets::IsValidFixedPresets(
            SettingsSchema{ definitions, outOfRangePresets }));

        const std::array<FixedSettingValue, 1> unknown{{
            MakeFixedIntValue("Missing", 3) }};
        const std::array<FixedPresetDefinition, 1> unknownPresets{{
            { "Fast", unknown } }};
        CHECK(!Presets::IsValidFixedPresets(
            SettingsSchema{ definitions, unknownPresets }));

        const std::array<FixedSettingValue, 1> badEnum{{
            MakeFixedEnumValue("Colour", 3) }};
        const std::array<FixedPresetDefinition, 1> badEnumPresets{{
            { "Fast", badEnum } }};
        CHECK(!Presets::IsValidFixedPresets(
            SettingsSchema{ definitions, badEnumPresets }));

        const std::array<FixedPresetDefinition, 2> duplicatePresets{{
            { "Fast", validValues }, { "Fast", validValues } }};
        CHECK(!Presets::IsValidFixedPresets(
            SettingsSchema{ definitions, duplicatePresets }));

        const std::array<FixedPresetDefinition, 1> badNamePresets{{
            { "BAD!", validValues } }};
        CHECK(!Presets::IsValidFixedPresets(
            SettingsSchema{ definitions, badNamePresets }));
    }

    TEST(PresetsTest, AddCopiesSelectedPresetAndUsesNextName)
    {
        Presets presets{ ALL_TYPES_SCHEMA };
        presets.GetSelectedPreset().GetSettings().GetValue("Count")->SetInt(7);

        CHECK(presets.Add());
        CHECK_EQ(presets.GetCount(), 2);
        CHECK(presets.GetPreset(1).GetName() == "Preset 1");
        CHECK_EQ(presets.GetPreset(1).GetSettings().GetValue("Count")->GetInt(), 7);

        CHECK(presets.Add());
        CHECK(presets.GetPreset(2).GetName() == "Preset 2");

        for (uint8_t index = 3; index < Presets::MAX_NUMBER_OF_PRESETS; index++)
        {
            CHECK(presets.Add());
        }
        CHECK_EQ(presets.GetCount(), Presets::MAX_NUMBER_OF_PRESETS);
        CHECK(!presets.Add());
    }

    TEST(PresetsTest, RenameChecksNameRulesAndUniqueness)
    {
        Presets presets{ ALL_TYPES_SCHEMA };
        CHECK(presets.Add());

        CHECK(Presets::IsValidName("ABC 1-2"));
        CHECK(!Presets::IsValidName(""));
        CHECK(!Presets::IsValidName("ABCDEFGHI"));
        CHECK(!Presets::IsValidName("A_B"));
        CHECK(!Presets::IsValidName("A_B"));

        CHECK(presets.Rename(1, "SPEED 1"));
        CHECK(presets.GetPreset(1).GetName() == "SPEED 1");
        CHECK(!presets.Rename(1, "Default"));
        CHECK(!presets.Rename(1, "A_B"));
        CHECK(!presets.Rename(5, "VALID"));
    }

    TEST(PresetsTest, DeleteKeepsLastSelectedAndAdjustsIndex)
    {
        Presets presets{ ALL_TYPES_SCHEMA };
        CHECK(presets.Add());
        CHECK(presets.Add());
        CHECK(presets.Rename(2, "THIRD"));

        CHECK(presets.SetLastSelectedIndex(2));
        CHECK(!presets.Delete(2));
        CHECK(presets.Delete(0));
        CHECK_EQ(presets.GetCount(), 2);
        CHECK_EQ(presets.GetLastSelectedIndex(), 1);
        CHECK(presets.GetSelectedPreset().GetName() == "THIRD");

        Presets single{ ALL_TYPES_SCHEMA };
        CHECK(!single.Delete(0));
        CHECK(!presets.SetLastSelectedIndex(9));
    }

    TEST(SettingsSchemasTest, ApplicationsHaveTheirOwnSchema)
    {
        using M20::Applications::EApplicationId;

        const SettingsSchema& pong =
            SettingsSchemas::Get(EApplicationId::Pong);
        const SettingsSchema& autoRun =
            SettingsSchemas::Get(EApplicationId::AutoRun);
        const SettingsSchema& colorPatterns =
            SettingsSchemas::Get(EApplicationId::ColorPatterns);
        const SettingsSchema& menu =
            SettingsSchemas::Get(EApplicationId::Menu);

        CHECK(!pong.IsEmpty());
        CHECK(!autoRun.IsEmpty());
        CHECK(!colorPatterns.IsEmpty());
        CHECK(menu.IsEmpty());
        CHECK(pong.Find("Ball Speed") != nullptr);
        CHECK_EQ(pong.Find("Ball Speed")->type, ESettingType::Enum);
        CHECK(autoRun.Find("Speed") != nullptr);
        CHECK_EQ(autoRun.Find("Speed")->type, ESettingType::Float);

        const SettingDefinition* patternType =
            colorPatterns.Find("Pattern Type");
        CHECK(patternType != nullptr);
        CHECK_EQ(patternType->type, ESettingType::Enum);
        CHECK_EQ(patternType->defaultEnumIndex, 0);
        CHECK_EQ(patternType->enumOptions.size(), 11U);
        CHECK(patternType->enumOptions[0].name == "Rainbow");
        CHECK(patternType->enumOptions[4].name == "Matrix Rain");
        CHECK(patternType->enumOptions[10].name == "Bouncing Balls");

        const SettingDefinition* palette =
            colorPatterns.Find("Color Palette");
        CHECK(palette != nullptr);
        CHECK_EQ(palette->type, ESettingType::Enum);
        CHECK_EQ(palette->enumOptions.size(), 7U);
        CHECK(palette->enumOptions[0].name == "Spectrum");
        CHECK(palette->enumOptions[3].name == "Neon");
        CHECK(palette->enumOptions[6].name == "Cyberpunk");

        const SettingDefinition* speed =
            colorPatterns.Find("Animation Speed");
        CHECK(speed != nullptr);
        CHECK_EQ(speed->type, ESettingType::Int);
        CHECK_EQ(speed->defaultInt, 100);
        CHECK_EQ(speed->minInt, 10);
        CHECK_EQ(speed->maxInt, 200);
        CHECK_EQ(speed->stepInt, 10);

        const SettingDefinition* density =
            colorPatterns.Find("Pattern Density");
        CHECK(density != nullptr);
        CHECK_EQ(density->type, ESettingType::Enum);
        CHECK_EQ(density->defaultEnumIndex, 1);
        CHECK_EQ(density->enumOptions.size(), 4U);
        CHECK(density->enumOptions[0].name == "Low");
        CHECK(density->enumOptions[3].name == "Ultra");

        const SettingDefinition* direction =
            colorPatterns.Find("Direction");
        CHECK(direction != nullptr);
        CHECK_EQ(direction->type, ESettingType::Enum);
        CHECK_EQ(direction->enumOptions.size(), 4U);
        CHECK(direction->enumOptions[0].name == "Forward");
        CHECK(direction->enumOptions[1].name == "Reverse");
        CHECK(direction->enumOptions[2].name == "Bounce");
        CHECK(direction->enumOptions[3].name == "Radial");

        const SettingDefinition* brightness =
            colorPatterns.Find("Brightness");
        CHECK(brightness != nullptr);
        CHECK_EQ(brightness->type, ESettingType::Int);
        CHECK_EQ(brightness->defaultInt, 100);
        CHECK_EQ(brightness->minInt, 10);
        CHECK_EQ(brightness->maxInt, 100);

        const SettingDefinition* autoCycle =
            colorPatterns.Find("Auto-Cycle");
        CHECK(autoCycle != nullptr);
        CHECK_EQ(autoCycle->type, ESettingType::Enum);
        CHECK_EQ(autoCycle->enumOptions.size(), 5U);
        CHECK(autoCycle->enumOptions[0].name == "Off");
        CHECK_EQ(autoCycle->enumOptions[1].value, 5);
        CHECK_EQ(autoCycle->enumOptions[4].value, 60);

        const SettingDefinition* pongSpeed = pong.Find("Ball Speed");
        CHECK(pongSpeed->enumOptions.size() == 4U);
        CHECK(pongSpeed->enumOptions[0].name == "Low");
        CHECK(pongSpeed->enumOptions[1].name == "Medium");
        CHECK(pongSpeed->enumOptions[2].name == "High");
        CHECK(pongSpeed->enumOptions[3].name == "Dynamic");
        CHECK_EQ(pongSpeed->enumOptions[2].value, 2);

        const SettingDefinition* pongPaddleSize = pong.Find("Paddle Size");
        CHECK(pongPaddleSize != nullptr);
        CHECK_EQ(pongPaddleSize->type, ESettingType::Enum);
        CHECK(pongPaddleSize->enumOptions.size() == 3U);
        CHECK(pongPaddleSize->enumOptions[0].name == "Small");
        CHECK(pongPaddleSize->enumOptions[1].name == "Medium");
        CHECK(pongPaddleSize->enumOptions[2].name == "Large");

        const SettingDefinition* pongTarget = pong.Find("Target Score");
        CHECK(pongTarget != nullptr);
        CHECK_EQ(pongTarget->type, ESettingType::Int);
        CHECK_EQ(pongTarget->minInt, 0);
        CHECK_EQ(pongTarget->maxInt, 99);
        CHECK(pongTarget->intZeroText == "Unlimited");

        const SettingDefinition* pongLives = pong.Find("Max Lives");
        CHECK(pongLives != nullptr);
        CHECK_EQ(pongLives->minInt, 0);
        CHECK_EQ(pongLives->maxInt, 10);
        CHECK(pongLives->intZeroText == "Unlimited");

        const SettingDefinition* pongTimed = pong.Find("Timed");
        CHECK(pongTimed != nullptr);
        CHECK_EQ(pongTimed->minInt, 0);
        CHECK_EQ(pongTimed->maxInt, 300);
        CHECK_EQ(pongTimed->stepInt, 10);
        CHECK(pongTimed->intZeroText == "Off");
        CHECK(pong.Find("Max Score") == nullptr);

        const SettingDefinition* pongVolume = pong.Find("Volume");
        CHECK(pongVolume != nullptr);
        CHECK_EQ(pongVolume->type, ESettingType::Enum);
        CHECK_EQ(pongVolume->defaultEnumIndex, 2);
        CHECK(pongVolume->enumOptions.size() == 3U);
        CHECK(pongVolume->enumOptions[0].name == "Low");
        CHECK_EQ(pongVolume->enumOptions[0].value, 10);
        CHECK(pongVolume->enumOptions[1].name == "Medium");
        CHECK_EQ(pongVolume->enumOptions[1].value, 25);
        CHECK(pongVolume->enumOptions[2].name == "High");
        CHECK_EQ(pongVolume->enumOptions[2].value, 50);

        CHECK_EQ(pong.GetFixedPresets().size(), 2U);
        CHECK(pong.GetFixedPresets()[0].name == "Classic");
        CHECK(pong.GetFixedPresets()[1].name == "Turbo");
        CHECK_EQ(autoRun.GetFixedPresets().size(), 2U);
        CHECK(autoRun.GetFixedPresets()[0].name == "Standard");
        CHECK(autoRun.GetFixedPresets()[1].name == "Clock");

        const Presets pongPresets{ pong };
        CHECK_EQ(pongPresets.GetCount(), 3U);
        CHECK_EQ(pongPresets.GetFixedCount(), 2U);
        CHECK(pongPresets.GetPreset(0).GetName() == "Classic");
        CHECK(pongPresets.GetPreset(1).GetName() == "Turbo");
        CHECK_EQ(pongPresets.GetPreset(0).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        CHECK_EQ(pongPresets.GetPreset(1).GetSettings()
            .GetValue("Target Score")->GetInt(), 10);
        CHECK_EQ(pongPresets.GetPreset(1).GetSettings()
            .GetValue("Paddle Size")->GetEnumIndex(), 0);
        CHECK_EQ(pongPresets.GetPreset(0).GetSettings()
            .GetValue("Volume")->GetEnumIndex(), 2);
        CHECK_EQ(pongPresets.GetPreset(1).GetSettings()
            .GetValue("Volume")->GetEnumIndex(), 2);
        CHECK_EQ(pongPresets.GetPreset(2).GetSettings()
            .GetValue("Volume")->GetEnumIndex(), 2);
        CHECK_EQ(pongPresets.GetPreset(2).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        CHECK(pongPresets.GetPreset(2).GetName() == "Default");

        const Presets autoRunPresets{ autoRun };
        CHECK_EQ(autoRunPresets.GetCount(), 3U);
        CHECK_EQ(autoRunPresets.GetFixedCount(), 2U);
        CHECK(autoRunPresets.GetPreset(0).GetName() == "Standard");
        CHECK(autoRunPresets.GetPreset(1).GetName() == "Clock");
        CHECK_EQ(autoRunPresets.GetPreset(1).GetSettings()
            .GetValue("Demo Mode")->GetEnumIndex(), 2U);
        CHECK(autoRunPresets.GetPreset(2).GetName() == "Default");
    }

    TEST(ApplicationFileTest, FormatConstantsMatchVersion3)
    {
        using namespace ApplicationFileFormat;

        CHECK_EQ(FORMAT_VERSION, 3);
        CHECK_EQ(LEGACY_FORMAT_VERSION_2, 2);
        CHECK_EQ(HEADER_SIZE, 12);
        CHECK_EQ(PRESET_RECORD_SIZE, 388);
        CHECK_EQ(SINGLE_PRESET_FILE_SIZE, 400);
        CHECK_EQ(MAX_FILE_SIZE, 3116);
        CHECK_EQ(LEGACY_FILE_SIZE, 398);
        CHECK(GetFilePath(M20::Applications::EApplicationId::Pong) ==
            "/apps/app_01.bin");
        CHECK(GetFilePath(M20::Applications::EApplicationId::AutoRun) ==
            "/apps/app_02.bin");
        CHECK(GetFilePath(
            M20::Applications::EApplicationId::ColorPatterns) ==
            "/apps/app_03.bin");
    }

    TEST(ApplicationFileTest, RoundTripAllTypesAndTwoPresets)
    {
        using namespace M20::Settings;
        Presets presets{ ALL_TYPES_SCHEMA };
        presets.GetPreset(0).GetSettings().GetValue("Count")->SetInt(9);
        presets.GetPreset(0).GetSettings().GetValue("Name")->SetString("ABC");
        presets.GetPreset(0).GetHighscores().Insert("ALICE", 500);

        CHECK(presets.Add());
        CHECK(presets.Rename(1, "PRESET 1"));
        presets.GetPreset(1).GetSettings().GetValue("Count")->SetInt(2);
        presets.GetPreset(1).GetSettings().GetValue("Factor")->SetFloat(4.5F);
        presets.GetPreset(1).GetSettings().GetValue("Colour")->SetEnumIndex(0);
        presets.GetPreset(1).GetSettings().GetValue("Enabled")->SetBool(false);
        presets.GetPreset(1).GetHighscores().Insert("BOB", 1500);
        presets.GetPreset(1).GetHighscores().Insert("EVE", 250);
        CHECK(presets.SetLastSelectedIndex(1));

        std::array<uint8_t, ApplicationFileFormat::MAX_FILE_SIZE> buffer{};
        const uint16_t length = ApplicationFileSerializer::Encode(
            presets, M20::Applications::EApplicationId::Pong,
            buffer.data(), buffer.size());

        CHECK_EQ(length, 12 + 2 * 388);
        CHECK_EQ(buffer[ApplicationFileFormat::FORMAT_VERSION_OFFSET], 3);
        CHECK_EQ(buffer[ApplicationFileFormat::NUMBER_OF_PRESETS_OFFSET], 2);
        CHECK_EQ(buffer[ApplicationFileFormat::LAST_SELECTED_PRESET_OFFSET], 1);

        Presets decoded{ ALL_TYPES_SCHEMA };
        CHECK(ApplicationFileSerializer::Decode(
            buffer.data(), length, M20::Applications::EApplicationId::Pong,
            ALL_TYPES_SCHEMA, decoded));
        CHECK_EQ(decoded.GetCount(), 2);
        CHECK_EQ(decoded.GetLastSelectedIndex(), 1);
        CHECK(decoded.GetPreset(0).GetName() == "Default");
        CHECK(decoded.GetPreset(1).GetName() == "PRESET 1");
        CHECK_EQ(decoded.GetPreset(0).GetSettings().GetValue("Count")->GetInt(), 9);
        CHECK(decoded.GetPreset(0).GetSettings().GetValue("Name")->GetString() == "ABC");
        CHECK_EQ(decoded.GetPreset(0).GetHighscores().GetCount(), 1);
        CHECK(decoded.GetPreset(0).GetHighscores().GetEntries()[0].GetName() == "ALICE");
        CHECK_EQ(decoded.GetPreset(1).GetSettings().GetValue("Count")->GetInt(), 2);
        CHECK(std::fabs(decoded.GetPreset(1).GetSettings().GetValue("Factor")->GetFloat() - 4.5F) < 0.001F);
        CHECK(!decoded.GetPreset(1).GetSettings().GetValue("Enabled")->GetBool());
        CHECK_EQ(decoded.GetPreset(1).GetSettings().GetValue("Colour")->GetEnumIndex(), 0);
        CHECK_EQ(decoded.GetPreset(1).GetHighscores().GetCount(), 2);
        CHECK_EQ(decoded.GetPreset(1).GetHighscores().GetEntries()[0].GetScore(), 1500);
        CHECK_EQ(decoded.GetPreset(1).GetHighscores().GetEntries()[1].GetScore(), 250);
    }

    TEST(ApplicationFileTest, EightPresetsFitAndUseMaximumSize)
    {
        Presets presets{ ALL_TYPES_SCHEMA };
        for (uint8_t index = 1; index < Presets::MAX_NUMBER_OF_PRESETS; index++)
        {
            CHECK(presets.Add());
        }
        CHECK(presets.SetLastSelectedIndex(7));

        std::array<uint8_t, ApplicationFileFormat::MAX_FILE_SIZE> buffer{};
        const uint16_t length = ApplicationFileSerializer::Encode(
            presets, M20::Applications::EApplicationId::AutoRun,
            buffer.data(), buffer.size());
        CHECK_EQ(length, ApplicationFileFormat::MAX_FILE_SIZE);
        CHECK_EQ(length, 3116);

        Presets decoded{ ALL_TYPES_SCHEMA };
        CHECK(ApplicationFileSerializer::Decode(
            buffer.data(), length, M20::Applications::EApplicationId::AutoRun,
            ALL_TYPES_SCHEMA, decoded));
        CHECK_EQ(decoded.GetCount(), 8);
        CHECK_EQ(decoded.GetLastSelectedIndex(), 7);
    }

    TEST(ApplicationFileTest, RejectsCorruptWrongIdWrongLengthAndSmallBuffer)
    {
        Presets presets{ ALL_TYPES_SCHEMA };
        std::array<uint8_t, ApplicationFileFormat::MAX_FILE_SIZE> buffer{};
        const uint16_t length = ApplicationFileSerializer::Encode(
            presets, M20::Applications::EApplicationId::Pong,
            buffer.data(), buffer.size());
        CHECK_EQ(length, ApplicationFileFormat::SINGLE_PRESET_FILE_SIZE);

        std::array<uint8_t, 10> small{};
        CHECK_EQ(ApplicationFileSerializer::Encode(
            presets, M20::Applications::EApplicationId::Pong,
            small.data(), small.size()), 0);

        Presets decoded{ ALL_TYPES_SCHEMA };
        CHECK(!ApplicationFileSerializer::Decode(
            buffer.data(), length, M20::Applications::EApplicationId::AutoRun,
            ALL_TYPES_SCHEMA, decoded));
        CHECK(!ApplicationFileSerializer::Decode(
            buffer.data(), length - 1U, M20::Applications::EApplicationId::Pong,
            ALL_TYPES_SCHEMA, decoded));

        buffer[length - 1U] ^= 0xFFU;
        CHECK(!ApplicationFileSerializer::Decode(
            buffer.data(), length, M20::Applications::EApplicationId::Pong,
            ALL_TYPES_SCHEMA, decoded));
    }

    TEST(ApplicationFileTest, DecodesLegacyVersion1AsDefaultPreset)
    {
        using namespace ApplicationFileFormat;
        std::array<uint8_t, LEGACY_FILE_SIZE> legacy{};

        legacy[FORMAT_VERSION_OFFSET] = LEGACY_FORMAT_VERSION;
        legacy[NUMBER_OF_VERSIONS_OFFSET] = 1;
        legacy[APPLICATION_ID_OFFSET] = 1;
        legacy[APPLICATION_ID_OFFSET + 1] = 0;
        legacy[NUMBER_OF_PRESETS_OFFSET] = 1;
        legacy[LEGACY_APPLICATION_VERSION_OFFSET] = 1;
        std::memcpy(legacy.data() + LEGACY_PRESET_NAME_OFFSET, "Default", 7);
        legacy[LEGACY_NUMBER_OF_HIGHSCORES_OFFSET] = 1;
        std::memcpy(legacy.data() + LEGACY_HIGHSCORES_OFFSET, "ALICE", 5);
        legacy[LEGACY_HIGHSCORES_OFFSET + 8] = 0x88;
        legacy[LEGACY_HIGHSCORES_OFFSET + 9] = 0x13; // 5000

        const uint16_t crc = ApplicationFileSerializer::CalculateCrc16(
            legacy.data() + FORMAT_VERSION_OFFSET,
            LEGACY_FILE_SIZE - FORMAT_VERSION_OFFSET);
        legacy[CHECKSUM_OFFSET] = static_cast<uint8_t>(crc & 0xFFU);
        legacy[CHECKSUM_OFFSET + 1] = static_cast<uint8_t>((crc >> 8U) & 0xFFU);

        Presets decoded{ ALL_TYPES_SCHEMA };
        CHECK(ApplicationFileSerializer::Decode(
            legacy.data(), legacy.size(),
            M20::Applications::EApplicationId::Pong,
            ALL_TYPES_SCHEMA, decoded));
        CHECK_EQ(decoded.GetCount(), 1);
        CHECK(decoded.GetPreset(0).GetName() == "Default");
        CHECK_EQ(decoded.GetPreset(0).GetSettings().GetValue("Count")->GetInt(), 5);
        CHECK_EQ(decoded.GetPreset(0).GetHighscores().GetCount(), 1);
        CHECK(decoded.GetPreset(0).GetHighscores().GetEntries()[0].GetName() == "ALICE");
        CHECK_EQ(decoded.GetPreset(0).GetHighscores().GetEntries()[0].GetScore(), 5000);
    }

    TEST(ApplicationFileTest, SettingsAreDecodedByNameAfterSchemaReorder)
    {
        using namespace M20::Settings;
        Presets presets{ ALL_TYPES_SCHEMA };
        presets.GetPreset(0).GetSettings().GetValue("Count")->SetInt(9);
        presets.GetPreset(0).GetSettings().GetValue("Factor")->SetFloat(4.5F);
        presets.GetPreset(0).GetSettings().GetValue("Name")->SetString("ABC");
        presets.GetPreset(0).GetSettings().GetValue("Enabled")->SetBool(false);
        presets.GetPreset(0).GetSettings().GetValue("Colour")->SetEnumIndex(0);

        std::array<uint8_t, ApplicationFileFormat::MAX_FILE_SIZE> buffer{};
        const uint16_t length = ApplicationFileSerializer::Encode(
            presets, M20::Applications::EApplicationId::Pong,
            buffer.data(), buffer.size());
        CHECK(length > 0);

        // The same settings in another order must keep their values.
        Presets decoded{ REORDERED_SCHEMA };
        CHECK(ApplicationFileSerializer::Decode(
            buffer.data(), length, M20::Applications::EApplicationId::Pong,
            REORDERED_SCHEMA, decoded));
        const Settings& loaded = decoded.GetPreset(0).GetSettings();
        CHECK_EQ(loaded.GetValue("Count")->GetInt(), 9);
        CHECK(std::fabs(loaded.GetValue("Factor")->GetFloat() - 4.5F) < 0.001F);
        CHECK(loaded.GetValue("Name")->GetString() == "ABC");
        CHECK(!loaded.GetValue("Enabled")->GetBool());
        CHECK_EQ(loaded.GetValue("Colour")->GetEnumIndex(), 0);
    }

    TEST(ApplicationFileTest, RemovedSettingIsSkippedAndNewSettingUsesDefault)
    {
        using namespace M20::Settings;
        const std::array<SettingDefinition, 2> OLD_DEFINITIONS{{
            MakeIntSetting("Count", 5, 1, 10, 1),
            MakeIntSetting("Removed", 2, 0, 10, 1) }};
        const std::array<SettingDefinition, 2> NEW_DEFINITIONS{{
            MakeIntSetting("Added", 3, 0, 10, 1),
            MakeIntSetting("Count", 1, 1, 10, 1) }};
        const SettingsSchema OLD_SCHEMA{ OLD_DEFINITIONS };
        const SettingsSchema NEW_SCHEMA{ NEW_DEFINITIONS };

        Presets presets{ OLD_SCHEMA };
        presets.GetPreset(0).GetSettings().GetValue("Count")->SetInt(9);
        presets.GetPreset(0).GetSettings().GetValue("Removed")->SetInt(7);

        std::array<uint8_t, ApplicationFileFormat::MAX_FILE_SIZE> buffer{};
        const uint16_t length = ApplicationFileSerializer::Encode(
            presets, M20::Applications::EApplicationId::Pong,
            buffer.data(), buffer.size());
        CHECK(length > 0);

        Presets decoded{ NEW_SCHEMA };
        CHECK(ApplicationFileSerializer::Decode(
            buffer.data(), length, M20::Applications::EApplicationId::Pong,
            NEW_SCHEMA, decoded));
        const Settings& loaded = decoded.GetPreset(0).GetSettings();
        CHECK_EQ(loaded.GetValue("Count")->GetInt(), 9);
        CHECK_EQ(loaded.GetValue("Added")->GetInt(), 3);
    }

    TEST(ApplicationFileTest, DecodesVersion2SettingsByPosition)
    {
        using namespace M20::Settings;
        using namespace M20::Settings::ApplicationFileFormat;
        const std::array<SettingDefinition, 1> ONE_DEFINITION{{
            MakeIntSetting("Count", 5, 1, 10, 1) }};
        const SettingsSchema ONE_SCHEMA{ ONE_DEFINITION };

        std::array<uint8_t, SINGLE_PRESET_FILE_SIZE> file{};
        file[FORMAT_VERSION_OFFSET] = LEGACY_FORMAT_VERSION_2;
        file[NUMBER_OF_VERSIONS_OFFSET] = 1;
        file[APPLICATION_ID_OFFSET] = static_cast<uint8_t>(
            M20::Applications::EApplicationId::Pong);
        file[NUMBER_OF_PRESETS_OFFSET] = 1;
        file[LAST_SELECTED_PRESET_OFFSET] = 0;
        std::memcpy(file.data() + PRESETS_OFFSET + PRESET_NAME_OFFSET,
            "Default", 7);
        file[PRESETS_OFFSET + PRESET_SETTINGS_OFFSET] = 9;

        const uint16_t crc = ApplicationFileSerializer::CalculateCrc16(
            file.data() + FORMAT_VERSION_OFFSET,
            SINGLE_PRESET_FILE_SIZE - FORMAT_VERSION_OFFSET);
        file[CHECKSUM_OFFSET] = static_cast<uint8_t>(crc & 0xFFU);
        file[CHECKSUM_OFFSET + 1] =
            static_cast<uint8_t>((crc >> 8U) & 0xFFU);

        Presets decoded{ ONE_SCHEMA };
        CHECK(ApplicationFileSerializer::Decode(
            file.data(), file.size(),
            M20::Applications::EApplicationId::Pong,
            ONE_SCHEMA, decoded));
        CHECK(decoded.GetPreset(0).GetName() == "Default");
        CHECK_EQ(decoded.GetPreset(0).GetSettings().GetValue("Count")->GetInt(), 9);
    }
} // namespace

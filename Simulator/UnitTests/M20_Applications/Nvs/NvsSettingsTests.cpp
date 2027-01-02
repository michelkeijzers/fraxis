// @file NvsSettingsTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M00_System/DeviceSettings.hpp"
#include "../../../../main/M20_Applications/Nvs/INvsMenu.hpp"
#include "../../../../main/M20_Applications/Nvs/NvsSettings.hpp"
#include "../../../../main/M20_Applications/Queues/I2cOutputQueueWriter.hpp"
#include "../../../../main/M20_Applications/Queues/LedStripsQueueWriter.hpp"
#include "../../../../main/M20_Applications/Queues/SevenSegmentsDisplaysQueueWriter.hpp"
#include "../../../../main/M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../../main/M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../../../main/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../TestSupport.hpp"

namespace M20::NvsTests
{
    class NvsSettingsTest : public ::testing::Test
    {
    protected:
        NvsSettingsTest()
        :
            strings(assertion),
            i2cOutputQueue(i2cOutputMessages),
            ledStripsQueue(ledStripsMessages),
            sevenSegmentsQueue(sevenSegmentsMessages),
            i2cWriter(assertion, log, strings, i2cOutputQueue),
            ledWriter(assertion, log, strings, ledStripsQueue),
            sevenWriter(assertion, log, strings, sevenSegmentsQueue),
            settings(nvs, assertion, log, i2cWriter, ledWriter, sevenWriter)
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M20::UnitTests::MockNvsService nvs;
        M20::UnitTests::RecordingRtosQueue<
            M30::I2c::I2cOutputQueue::Message> i2cOutputMessages;
        M20::UnitTests::RecordingRtosQueue<
            M30::LedStrips::LedStripsQueue::Message> ledStripsMessages;
        M20::UnitTests::RecordingRtosQueue<
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message>
                sevenSegmentsMessages;
        M30::I2c::I2cOutputQueue i2cOutputQueue;
        M30::LedStrips::LedStripsQueue ledStripsQueue;
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue
            sevenSegmentsQueue;
        M20::Queues::I2cOutputQueueWriter i2cWriter;
        M20::Queues::LedStripsQueueWriter ledWriter;
        M20::Queues::SevenSegmentsDisplaysQueueWriter sevenWriter;
        M20::Nvs::NvsSettings settings;
    };

    TEST_F(NvsSettingsTest, KeysAndNamespaceAreStable)
    {
        EXPECT_EQ(M20::Nvs::NvsSettings::NAMESPACE, "settings");
        EXPECT_EQ(M20::Nvs::NvsSettings::NVS_VERSION_KEY, "nvs_version");
        EXPECT_EQ(M20::Nvs::NvsSettings::LOG_LEVELS_KEY, "log_levels");
        EXPECT_EQ(M20::Nvs::NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY,
            "7_segments_bri");
        EXPECT_EQ(M20::Nvs::NvsSettings::LED_STRIPS_BRIGHTNESS_KEY,
            "led_strips_bri");
        EXPECT_EQ(M20::Nvs::NvsSettings::BUZZER_VOLUME_KEY,
            "buzzer_volume");
        EXPECT_EQ(M20::Nvs::NvsSettings::SOUND_ENABLED_KEY,
            "sound_enabled");
        EXPECT_EQ(M20::Nvs::NvsSettings::LCD_BACKLIGHT_KEY,
            "lcd_backlight");
        EXPECT_EQ(M20::Nvs::NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY,
            "last_app_index");
        EXPECT_EQ(M20::Nvs::NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY,
            "last_view_mode");
        EXPECT_EQ(
            M20::Nvs::NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY,
            "last_app_type");
        EXPECT_EQ(M20::Nvs::NvsSettings::LAST_SELECTED_TAG_INDEX_KEY,
            "last_tag_index");
    }

    TEST_F(NvsSettingsTest, ConstructorUsesDeviceDefaults)
    {
        EXPECT_EQ(settings.GetNvsVersion(),
            M00::DeviceSettings::NVS_VERSION);
        EXPECT_EQ(settings.GetLogLevels(), 0U);
        EXPECT_EQ(settings.Get7SegmentsBrightness(),
            M00::DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(settings.GetLedStripsBrightness(),
            M00::DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(settings.GetBuzzerVolume(),
            M00::DeviceSettings::NVS_BUZZER_VOLUME_DEFAULT);
        EXPECT_TRUE(settings.GetSoundEnabled());
        EXPECT_TRUE(settings.GetLcdBacklightEnabled());
        EXPECT_EQ(settings.GetLastSelectedApplicationIndex(), 0);
        EXPECT_EQ(settings.GetLastSelectedViewModeIndex(), 0);
        EXPECT_EQ(settings.GetLastSelectedApplicationTypeIndex(), 0);
        EXPECT_EQ(settings.GetLastSelectedTagIndex(), 0);
    }

    TEST_F(NvsSettingsTest, SettersStoreValues)
    {
        settings.SetLogLevels(0x12345678);
        settings.Set7SegmentsBrightness(3);
        settings.SetLedStripsBrightness(55);
        settings.SetBuzzerVolume(25);
        settings.SetSoundEnabled(false);
        settings.SetLcdBacklightEnabled(false);
        settings.SetLastSelectedApplicationIndex(2);
        settings.SetLastSelectedViewModeIndex(1);
        settings.SetLastSelectedApplicationTypeIndex(3);
        settings.SetLastSelectedTagIndex(4);

        EXPECT_EQ(settings.GetLogLevels(), 0x12345678U);
        EXPECT_EQ(settings.Get7SegmentsBrightness(), 3);
        EXPECT_EQ(settings.GetLedStripsBrightness(), 55);
        EXPECT_EQ(settings.GetBuzzerVolume(), 25);
        EXPECT_FALSE(settings.GetSoundEnabled());
        EXPECT_FALSE(settings.GetLcdBacklightEnabled());
        EXPECT_EQ(settings.GetLastSelectedApplicationIndex(), 2);
        EXPECT_EQ(settings.GetLastSelectedViewModeIndex(), 1);
        EXPECT_EQ(settings.GetLastSelectedApplicationTypeIndex(), 3);
        EXPECT_EQ(settings.GetLastSelectedTagIndex(), 4);
    }

    TEST_F(NvsSettingsTest, ImplementsINvsMenu)
    {
        M20::Nvs::INvsMenu& menu = settings;

        menu.SetLastSelectedApplicationIndex(7);
        menu.SetLastSelectedViewModeIndex(6);
        menu.SetLastSelectedApplicationTypeIndex(5);
        menu.SetLastSelectedTagIndex(4);

        EXPECT_EQ(menu.GetLastSelectedApplicationIndex(), 7);
        EXPECT_EQ(menu.GetLastSelectedViewModeIndex(), 6);
        EXPECT_EQ(menu.GetLastSelectedApplicationTypeIndex(), 5);
        EXPECT_EQ(menu.GetLastSelectedTagIndex(), 4);
    }

    TEST_F(NvsSettingsTest, ReadWithStoredValuesLoadsStoredValues)
    {
        using NvsSettings = M20::Nvs::NvsSettings;
        nvs.uint8Values[NvsSettings::NVS_VERSION_KEY] = 9;
        nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY] = 0xAAAAAAAA;
        nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY] = 5;
        nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY] = 50;
        nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY] = 25;
        nvs.uint8Values[NvsSettings::SOUND_ENABLED_KEY] = 0;
        nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY] = 0;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 2;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] = 2;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] = 2;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 2;

        settings.Read();

        EXPECT_EQ(nvs.currentNamespace, NvsSettings::NAMESPACE);
        EXPECT_EQ(nvs.closeCalls, 1);
        EXPECT_EQ(nvs.commitAndCloseCalls, 0);
        EXPECT_EQ(nvs.writeUint8Calls, 0);
        EXPECT_EQ(nvs.writeUint16Calls, 0);
        EXPECT_EQ(nvs.writeUint32Calls, 0);
        EXPECT_EQ(settings.GetNvsVersion(), 9);
        EXPECT_EQ(settings.GetLogLevels(), 0xAAAAAAAAU);
        EXPECT_EQ(settings.Get7SegmentsBrightness(), 5);
        EXPECT_EQ(settings.GetLedStripsBrightness(), 50);
        EXPECT_EQ(settings.GetBuzzerVolume(), 25);
        EXPECT_FALSE(settings.GetSoundEnabled());
        EXPECT_FALSE(settings.GetLcdBacklightEnabled());
        EXPECT_EQ(settings.GetLastSelectedApplicationIndex(), 2);
        EXPECT_EQ(settings.GetLastSelectedViewModeIndex(), 2);
        EXPECT_EQ(settings.GetLastSelectedApplicationTypeIndex(), 2);
        EXPECT_EQ(settings.GetLastSelectedTagIndex(), 2);
        EXPECT_EQ(log.logLevels, 0xAAAAAAAAU);
        EXPECT_EQ(assertion.equalsCalls, 0);

        // Applying settings to the hardware is done by ApplicationsManager.
        EXPECT_TRUE(sevenSegmentsMessages.sent.empty());
        EXPECT_TRUE(ledStripsMessages.sent.empty());
    }

    TEST_F(NvsSettingsTest, ReadWithMissingKeysWritesDefaults)
    {
        using NvsSettings = M20::Nvs::NvsSettings;
        settings.Read();

        EXPECT_EQ(nvs.currentNamespace, NvsSettings::NAMESPACE);
        EXPECT_EQ(nvs.closeCalls, 0);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(nvs.writeUint8Calls, 9);
        EXPECT_EQ(nvs.writeUint16Calls, 1);
        EXPECT_EQ(nvs.writeUint32Calls, 1);

        EXPECT_EQ(nvs.uint8Values[NvsSettings::NVS_VERSION_KEY],
            M00::DeviceSettings::NVS_VERSION);
        EXPECT_EQ(nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY],
            M00::DeviceSettings::LOG_LEVELS_DEFAULT);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY],
            M00::DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY],
            M00::DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY],
            M00::DeviceSettings::NVS_BUZZER_VOLUME_DEFAULT);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::SOUND_ENABLED_KEY],
            M00::DeviceSettings::NVS_SOUND_ENABLED_DEFAULT);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY],
            M00::DeviceSettings::NVS_LCD_BACKLIGHT_DEFAULT);
        EXPECT_EQ(
            nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY],
            0);
        EXPECT_EQ(
            nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY],
            0);
        EXPECT_EQ(
            nvs.uint8Values[
                NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY],
            0);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY], 0);

        EXPECT_EQ(settings.GetNvsVersion(),
            M00::DeviceSettings::NVS_VERSION);
        EXPECT_EQ(settings.GetLogLevels(),
            M00::DeviceSettings::LOG_LEVELS_DEFAULT);
        EXPECT_EQ(settings.Get7SegmentsBrightness(),
            M00::DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(settings.GetLedStripsBrightness(),
            M00::DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(settings.GetBuzzerVolume(),
            M00::DeviceSettings::NVS_BUZZER_VOLUME_DEFAULT);
        EXPECT_TRUE(settings.GetSoundEnabled());
        EXPECT_TRUE(settings.GetLcdBacklightEnabled());
        EXPECT_EQ(settings.GetLastSelectedApplicationIndex(), 0);
        EXPECT_EQ(settings.GetLastSelectedViewModeIndex(), 0);
        EXPECT_EQ(settings.GetLastSelectedApplicationTypeIndex(), 0);
        EXPECT_EQ(settings.GetLastSelectedTagIndex(), 0);

        EXPECT_TRUE(sevenSegmentsMessages.sent.empty());
        EXPECT_TRUE(ledStripsMessages.sent.empty());
        EXPECT_EQ(log.logLevels, 0U);
        EXPECT_EQ(assertion.equalsCalls, 0);
    }

    TEST_F(NvsSettingsTest, ResetSystemSettingsRestoresDefaultsAndKeepsOtherValues)
    {
        settings.SetLogLevels(0x12345678);
        settings.Set7SegmentsBrightness(3);
        settings.SetLedStripsBrightness(40);
        settings.SetBuzzerVolume(20);
        settings.SetSoundEnabled(false);
        settings.SetLcdBacklightEnabled(false);
        settings.SetLastSelectedApplicationIndex(2);
        settings.SetLastSelectedViewModeIndex(1);
        settings.SetLastSelectedApplicationTypeIndex(3);
        settings.SetLastSelectedTagIndex(4);

        settings.ResetSystemSettings();

        EXPECT_EQ(settings.Get7SegmentsBrightness(),
            M00::DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(settings.GetLedStripsBrightness(),
            M00::DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(settings.GetBuzzerVolume(),
            M00::DeviceSettings::NVS_BUZZER_VOLUME_DEFAULT);
        EXPECT_TRUE(settings.GetSoundEnabled());
        EXPECT_TRUE(settings.GetLcdBacklightEnabled());
        EXPECT_EQ(settings.GetLogLevels(), 0x12345678U);
        EXPECT_EQ(settings.GetLastSelectedApplicationIndex(), 2);
        EXPECT_EQ(settings.GetLastSelectedViewModeIndex(), 1);
        EXPECT_EQ(settings.GetLastSelectedApplicationTypeIndex(), 3);
        EXPECT_EQ(settings.GetLastSelectedTagIndex(), 4);
        EXPECT_EQ(nvs.writeUint8Calls, 0);
        EXPECT_EQ(nvs.commitAndCloseCalls, 0);
    }

    TEST_F(NvsSettingsTest, SyncWritesOnlyDifferencesAndCommits)
    {
        using NvsSettings = M20::Nvs::NvsSettings;
        nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY] = 0xAAAA;
        nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY] = 7;
        nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY] = 100;
        nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY] = 50;
        nvs.uint8Values[NvsSettings::SOUND_ENABLED_KEY] = 1;
        nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY] = 1;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 0;
        log.logLevels = 0xBBBB;

        settings.Sync();

        EXPECT_EQ(nvs.currentNamespace, NvsSettings::NAMESPACE);
        EXPECT_EQ(nvs.writeUint32Calls, 1);
        EXPECT_EQ(nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY], 0xBBBBU);
        EXPECT_EQ(nvs.writeUint8Calls, 0);
        EXPECT_EQ(nvs.writeUint16Calls, 0);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(assertion.equalsCalls, 0);
    }

    TEST_F(NvsSettingsTest, SyncWritesChangedSettings)
    {
        using NvsSettings = M20::Nvs::NvsSettings;
        nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY] = 0;
        nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY] = 7;
        nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY] = 100;
        nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY] = 50;
        nvs.uint8Values[NvsSettings::SOUND_ENABLED_KEY] = 1;
        nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY] = 1;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 0;
        log.logLevels = 0;

        settings.Set7SegmentsBrightness(3);
        settings.SetLedStripsBrightness(50);
        settings.SetBuzzerVolume(25);
        settings.SetSoundEnabled(false);
        settings.SetLcdBacklightEnabled(false);
        settings.SetLastSelectedApplicationIndex(2);
        settings.SetLastSelectedViewModeIndex(1);
        settings.SetLastSelectedApplicationTypeIndex(1);
        settings.SetLastSelectedTagIndex(1);

        settings.Sync();

        EXPECT_EQ(nvs.writeUint32Calls, 0);
        EXPECT_EQ(nvs.writeUint8Calls, 8);
        EXPECT_EQ(nvs.writeUint16Calls, 1);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY], 3);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY], 50);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY], 25);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::SOUND_ENABLED_KEY], 0);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY], 0);
        EXPECT_EQ(
            nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY],
            2);
        EXPECT_EQ(
            nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY],
            1);
        EXPECT_EQ(
            nvs.uint8Values[
                NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY],
            1);
        EXPECT_EQ(
            nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY], 1);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
    }

    TEST_F(NvsSettingsTest, SyncWithoutChangesOnlyCommits)
    {
        using NvsSettings = M20::Nvs::NvsSettings;
        nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY] = 0;
        nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY] = 7;
        nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY] = 100;
        nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY] = 50;
        nvs.uint8Values[NvsSettings::SOUND_ENABLED_KEY] = 1;
        nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY] = 1;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 0;
        log.logLevels = 0;

        settings.Sync();

        EXPECT_EQ(nvs.writeUint8Calls, 0);
        EXPECT_EQ(nvs.writeUint16Calls, 0);
        EXPECT_EQ(nvs.writeUint32Calls, 0);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
    }

    TEST_F(NvsSettingsTest, SyncWithMissingKeysWritesCurrentValues)
    {
        using NvsSettings = M20::Nvs::NvsSettings;

        settings.Sync();

        EXPECT_EQ(nvs.currentNamespace, NvsSettings::NAMESPACE);
        EXPECT_EQ(nvs.writeUint32Calls, 1);
        EXPECT_EQ(nvs.writeUint16Calls, 1);
        EXPECT_EQ(nvs.writeUint8Calls, 8);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);

        EXPECT_EQ(nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY], 0U);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY],
            M00::DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY],
            M00::DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY],
            M00::DeviceSettings::NVS_BUZZER_VOLUME_DEFAULT);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::SOUND_ENABLED_KEY],
            M00::DeviceSettings::NVS_SOUND_ENABLED_DEFAULT);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY],
            M00::DeviceSettings::NVS_LCD_BACKLIGHT_DEFAULT);
        EXPECT_EQ(
            nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY],
            0);
        EXPECT_EQ(
            nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY],
            0);
        EXPECT_EQ(
            nvs.uint8Values[
                NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY],
            0);
        EXPECT_EQ(nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY], 0);
        EXPECT_EQ(assertion.equalsCalls, 0);
    }

    TEST_F(NvsSettingsTest, ReadLogsReadErrorsAndUsesDefaults)
    {
        using NvsSettings = M20::Nvs::NvsSettings;
        nvs.readError = ESP_FAIL;

        settings.Read();

        EXPECT_EQ(nvs.currentNamespace, NvsSettings::NAMESPACE);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(nvs.writeUint8Calls, 9);
        EXPECT_EQ(nvs.writeUint16Calls, 1);
        EXPECT_EQ(nvs.writeUint32Calls, 1);
        EXPECT_EQ(log.lastText, "Failed to read last selected tag index.");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
        EXPECT_EQ(settings.GetLedStripsBrightness(),
                  M00::DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(settings.GetLastSelectedTagIndex(), 0);
    }

    TEST_F(NvsSettingsTest, ReadLogsWriteErrorsWhenDefaultsCannotBeWritten)
    {
        nvs.writeError = ESP_FAIL;

        settings.Read();

        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(log.lastText, "Failed to write last selected tag index.");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
        EXPECT_EQ(settings.GetLastSelectedTagIndex(), 0);
    }

    TEST_F(NvsSettingsTest, ReadLogsCommitErrorWhenDefaultsWritten)
    {
        nvs.commitAndCloseError = ESP_FAIL;

        settings.Read();

        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(log.lastText, "Failed to commit NVS settings defaults.");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }

    TEST_F(NvsSettingsTest, SyncLogsErrorWhenChangedSettingWriteFails)
    {
        using NvsSettings = M20::Nvs::NvsSettings;
        nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY] = 0;
        nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY] = 7;
        nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY] = 100;
        nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY] = 50;
        nvs.uint8Values[NvsSettings::SOUND_ENABLED_KEY] = 1;
        nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY] = 1;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] =
            0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 0;
        log.logLevels = 0;
        settings.SetLedStripsBrightness(50);
        nvs.writeError = ESP_FAIL;

        settings.Sync();

        EXPECT_EQ(nvs.writeUint8Calls, 1);
        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(log.lastText, "Failed to sync led strips brightness.");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }

    TEST_F(NvsSettingsTest, SyncLogsCommitError)
    {
        using NvsSettings = M20::Nvs::NvsSettings;
        nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY] = 0;
        nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY] = 7;
        nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY] = 100;
        nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY] = 50;
        nvs.uint8Values[NvsSettings::SOUND_ENABLED_KEY] = 1;
        nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY] = 1;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] =
            0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 0;
        log.logLevels = 0;
        nvs.commitAndCloseError = ESP_FAIL;

        settings.Sync();

        EXPECT_EQ(log.lastText, "Failed to commit NVS settings.");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }
}

// @file NvsSettings.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "NvsSettings.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M27_Menu/MenuApplication.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.hpp"
#include "../../M80_Services/NvsService/INvsService.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "../Queues/I2cOutputQueueWriter.hpp"
#include "../Queues/LedStripsQueueWriter.hpp"
#include "../Queues/SevenSegmentsDisplaysQueueWriter.hpp"

namespace M20::Nvs
{
    const std::string NvsSettings::NAMESPACE = "settings";

    const std::string NvsSettings::NVS_VERSION_KEY = "nvs_version";
    const std::string NvsSettings::LOG_LEVELS_KEY = "log_levels";
    const std::string NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY =
        "7_segments_bri";
    const std::string NvsSettings::LED_STRIPS_BRIGHTNESS_KEY = "led_strips_bri";
    const std::string NvsSettings::BUZZER_VOLUME_KEY = "buzzer_volume";
    const std::string NvsSettings::SOUND_ENABLED_KEY = "sound_enabled";
    const std::string NvsSettings::LCD_BACKLIGHT_KEY = "lcd_backlight";
    const std::string NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY =
        "last_app_index";
    const std::string NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY =
        "last_view_mode";
    const std::string NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY =
        "last_app_type";
    const std::string NvsSettings::LAST_SELECTED_TAG_INDEX_KEY =
        "last_tag_index";

    NvsSettings::NvsSettings(
        M80::NvsService::INvsService& nvsService, 
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log, 
        M20::Queues::I2cOutputQueueWriter& i2cOutputQueueWriter,
        M20::Queues::LedStripsQueueWriter& ledStripsQueueWriter,
        M20::Queues::SevenSegmentsDisplaysQueueWriter& sevenSegmentsDisplaysQueueWriter)
    :
        _nvsService(nvsService), 
        _assert(assert), 
        _log(log),
        _i2cOutputQueueWriter(i2cOutputQueueWriter),
        _ledStripsQueueWriter(ledStripsQueueWriter),
        _sevenSegmentsDisplaysQueueWriter(sevenSegmentsDisplaysQueueWriter),
        _nvsVersion(DeviceSettings::NVS_VERSION), 
        _logLevels(0),
        _sevenSegmentsBrightness(DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT),
        _ledStripsBrightness(DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT),
        _buzzerVolume(DeviceSettings::NVS_BUZZER_VOLUME_DEFAULT),
        _soundEnabled(DeviceSettings::NVS_SOUND_ENABLED_DEFAULT != 0),
        _lcdBacklightEnabled(DeviceSettings::NVS_LCD_BACKLIGHT_DEFAULT != 0),
        _lastSelectedApplicationIndex(0), _lastSelectedViewModeIndex(0),
        _lastSelectedApplicationTypeIndex(0), 
        _lastSelectedTagIndex(0),
        _defaultsWritten(false)
    {
        // No functionality required
    }

    void NvsSettings::LogError(const char *message)
    {
        _log.Text(M30::Types::ETaskId::System, message,
                  M30::Types::ELogLevel::Error);
    }

    void NvsSettings::Read()
    {
        _nvsService.SetNamespace(NAMESPACE);
        _defaultsWritten = false;

        ReadNvsVersion();
        ReadLogLevels();
        Read7SegmentsBrightness();
        ReadLedStripsBrightness();
        ReadBuzzerVolume();
        ReadSoundEnabled();
        ReadLcdBacklightEnabled();
        ReadApplicationSettings();

        if (_defaultsWritten)
        {
            if (_nvsService.CommitAndClose() != ESP_OK)
            {
                LogError("Failed to commit NVS settings defaults.");
            }
        }
        else if (_nvsService.Close() != ESP_OK)
        {
            LogError("Failed to close NVS settings.");
        }
    }

    void NvsSettings::ReadNvsVersion()
    {
        const esp_err_t result =
            _nvsService.ReadUint8(NVS_VERSION_KEY, _nvsVersion);
        if (result == ESP_OK)
        {
            // For future use, we can check the NVS version and perform
            // migrations if needed.
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read NVS version.");
        }
        _nvsVersion = DeviceSettings::NVS_VERSION;
        if (_nvsService.WriteUint8(NVS_VERSION_KEY, _nvsVersion) != ESP_OK)
        {
            LogError("Failed to write NVS version.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::ReadLogLevels()
    {
        const esp_err_t result =
            _nvsService.ReadUint32(LOG_LEVELS_KEY, _logLevels);
        if (result == ESP_OK)
        {
            _log.SetLogLevels(_logLevels);
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read log levels.");
        }
        _logLevels = DeviceSettings::LOG_LEVELS_DEFAULT;
        if (_nvsService.WriteUint32(LOG_LEVELS_KEY, _logLevels) != ESP_OK)
        {
            LogError("Failed to write log levels.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::Read7SegmentsBrightness()
    {
        const esp_err_t result = _nvsService.ReadUint8(
            SEVEN_SEGMENT_BRIGHTNESS_KEY, _sevenSegmentsBrightness);
        if (result == ESP_OK)
        {
            if (_sevenSegmentsBrightness > 7U)
            {
                _sevenSegmentsBrightness = 7U;
            }
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read 7 segments brightness.");
        }
        _sevenSegmentsBrightness =
            DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT;
        if (_nvsService.WriteUint8(SEVEN_SEGMENT_BRIGHTNESS_KEY,
                                   _sevenSegmentsBrightness) != ESP_OK)
        {
            LogError("Failed to write 7 segments brightness.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::ReadLedStripsBrightness()
    {
        const esp_err_t result = _nvsService.ReadUint8(
            LED_STRIPS_BRIGHTNESS_KEY, _ledStripsBrightness);
        if (result == ESP_OK)
        {
            if (_ledStripsBrightness > 100U)
            {
                _ledStripsBrightness = 100U;
            }
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read led strips brightness.");
        }
        _ledStripsBrightness =
            DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT;
        if (_nvsService.WriteUint8(LED_STRIPS_BRIGHTNESS_KEY,
                                   _ledStripsBrightness) != ESP_OK)
        {
            LogError("Failed to write led strips brightness.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::ReadBuzzerVolume()
    {
        const esp_err_t result =
            _nvsService.ReadUint8(BUZZER_VOLUME_KEY, _buzzerVolume);
        if (result == ESP_OK)
        {
            if (_buzzerVolume >
                M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE)
            {
                _buzzerVolume =
                    M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE;
            }
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read buzzer volume.");
        }
        _buzzerVolume = DeviceSettings::NVS_BUZZER_VOLUME_DEFAULT;
        if (_nvsService.WriteUint8(BUZZER_VOLUME_KEY, _buzzerVolume) != ESP_OK)
        {
            LogError("Failed to write buzzer volume.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::ReadSoundEnabled()
    {
        uint8_t soundEnabled = 0;
        const esp_err_t result =
            _nvsService.ReadUint8(SOUND_ENABLED_KEY, soundEnabled);
        if (result == ESP_OK)
        {
            _soundEnabled = (soundEnabled != 0);
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read sound enabled.");
        }
        _soundEnabled = (DeviceSettings::NVS_SOUND_ENABLED_DEFAULT != 0);
        if (_nvsService.WriteUint8(SOUND_ENABLED_KEY,
                                   _soundEnabled ? 1U : 0U) != ESP_OK)
        {
            LogError("Failed to write sound enabled.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::ReadLcdBacklightEnabled()
    {
        uint8_t lcdBacklight = 0;
        const esp_err_t result =
            _nvsService.ReadUint8(LCD_BACKLIGHT_KEY, lcdBacklight);
        if (result == ESP_OK)
        {
            _lcdBacklightEnabled = (lcdBacklight != 0);
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read LCD backlight enabled.");
        }
        _lcdBacklightEnabled = (DeviceSettings::NVS_LCD_BACKLIGHT_DEFAULT != 0);
        if (_nvsService.WriteUint8(LCD_BACKLIGHT_KEY,
                                   _lcdBacklightEnabled ? 1U : 0U) != ESP_OK)
        {
            LogError("Failed to write LCD backlight enabled.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::ReadApplicationSettings()
    {
        ReadLastSelectedApplicationIndex();
        ReadLastSelectedViewModeIndex();
        ReadLastSelectedApplicationTypeIndex();
        ReadLastSelectedTagIndex();
    }

    void NvsSettings::ReadLastSelectedApplicationIndex()
    {
        const esp_err_t result = _nvsService.ReadUint16(
            LAST_SELECTED_APPLICATION_INDEX_KEY, _lastSelectedApplicationIndex);
        if (result == ESP_OK)
        {
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read last selected application index.");
        }
        _lastSelectedApplicationIndex = 0;
        if (_nvsService.WriteUint16(LAST_SELECTED_APPLICATION_INDEX_KEY,
                                    _lastSelectedApplicationIndex) != ESP_OK)
        {
            LogError("Failed to write last selected application index.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::ReadLastSelectedViewModeIndex()
    {
        const esp_err_t result = _nvsService.ReadUint8(
            LAST_SELECTED_VIEW_MODE_INDEX_KEY, _lastSelectedViewModeIndex);
        if (result == ESP_OK)
        {
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read last selected view mode index.");
        }
        _lastSelectedViewModeIndex = 0;
        if (_nvsService.WriteUint8(LAST_SELECTED_VIEW_MODE_INDEX_KEY,
                                   _lastSelectedViewModeIndex) != ESP_OK)
        {
            LogError("Failed to write last selected view mode index.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::ReadLastSelectedApplicationTypeIndex()
    {
        const esp_err_t result =
            _nvsService.ReadUint8(LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY,
                                  _lastSelectedApplicationTypeIndex);
        if (result == ESP_OK)
        {
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read last selected application type index.");
        }
        _lastSelectedApplicationTypeIndex = 0;
        if (_nvsService.WriteUint8(LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY,
                                   _lastSelectedApplicationTypeIndex) != ESP_OK)
        {
            LogError("Failed to write last selected application type index.");
        }
        _defaultsWritten = true;
    }

    void NvsSettings::ReadLastSelectedTagIndex()
    {
        const esp_err_t result = _nvsService.ReadUint8(
            LAST_SELECTED_TAG_INDEX_KEY, _lastSelectedTagIndex);
        if (result == ESP_OK)
        {
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read last selected tag index.");
        }
        _lastSelectedTagIndex = 0;
        if (_nvsService.WriteUint8(LAST_SELECTED_TAG_INDEX_KEY,
                                   _lastSelectedTagIndex) != ESP_OK)
        {
            LogError("Failed to write last selected tag index.");
        }
        _defaultsWritten = true;
    }

    uint8_t NvsSettings::GetNvsVersion() const 
    {
        return _nvsVersion; 
    }

    uint32_t NvsSettings::GetLogLevels() const 
    {
        return _logLevels; 
    }

    void NvsSettings::SetLogLevels(uint32_t logLevels)
    {
        _logLevels = logLevels;
    }

    uint8_t NvsSettings::Get7SegmentsBrightness() const
    {
        return _sevenSegmentsBrightness;
    }

    void NvsSettings::Set7SegmentsBrightness(
        uint8_t brightness)
    {
        _sevenSegmentsBrightness = (brightness > 7U) ? 7U : brightness;
    }

    uint8_t NvsSettings::GetLedStripsBrightness() const
    {
        return _ledStripsBrightness;
    }

    void NvsSettings::SetLedStripsBrightness(
        uint8_t brightness)
    {
        _ledStripsBrightness = (brightness > 100U) ? 100U : brightness;
    }

    uint8_t NvsSettings::GetBuzzerVolume() const
    {
        return _buzzerVolume;
    }

    void NvsSettings::SetBuzzerVolume(uint8_t volume)
    {
        _buzzerVolume = (volume >
            M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE)
            ? M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE
            : volume;
    }

    bool NvsSettings::GetSoundEnabled() const
    {
        return _soundEnabled;
    }

    void NvsSettings::SetSoundEnabled(bool enabled)
    {
        _soundEnabled = enabled;
    }

    bool NvsSettings::GetLcdBacklightEnabled() const
    {
        return _lcdBacklightEnabled;
    }

    void NvsSettings::SetLcdBacklightEnabled(bool enabled)
    {
        _lcdBacklightEnabled = enabled;
    }

    void NvsSettings::ResetSystemSettings()
    {
        _sevenSegmentsBrightness =
            DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT;
        _ledStripsBrightness =
            DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT;
        _buzzerVolume = DeviceSettings::NVS_BUZZER_VOLUME_DEFAULT;
        _soundEnabled = (DeviceSettings::NVS_SOUND_ENABLED_DEFAULT != 0);
        _lcdBacklightEnabled =
            (DeviceSettings::NVS_LCD_BACKLIGHT_DEFAULT != 0);
    }

    uint16_t NvsSettings::GetLastSelectedApplicationIndex() const
    {
        return _lastSelectedApplicationIndex;
    }

    void NvsSettings::SetLastSelectedApplicationIndex(
        uint16_t lastSelectedApplicationIndex)
    {
        _lastSelectedApplicationIndex = lastSelectedApplicationIndex;
    }

    uint8_t NvsSettings::GetLastSelectedViewModeIndex() const
    {
        return _lastSelectedViewModeIndex;
    }

    void NvsSettings::SetLastSelectedViewModeIndex(
        uint8_t lastSelectedViewModeIndex)
    {
        _lastSelectedViewModeIndex = lastSelectedViewModeIndex;
    }

    uint8_t NvsSettings::GetLastSelectedApplicationTypeIndex() const
    {
        return _lastSelectedApplicationTypeIndex;
    }

    void NvsSettings::SetLastSelectedApplicationTypeIndex(
        uint8_t lastSelectedApplicationTypeIndex)
    {
        _lastSelectedApplicationTypeIndex = lastSelectedApplicationTypeIndex;
    }

    uint8_t NvsSettings::GetLastSelectedTagIndex() const
    {
        return _lastSelectedTagIndex;
    }

    void NvsSettings::SetLastSelectedTagIndex(
        uint8_t lastSelectedTagIndex)
    {
        _lastSelectedTagIndex = lastSelectedTagIndex;
    }

    void NvsSettings::Sync()
    {
        _nvsService.SetNamespace(NAMESPACE);

        SyncLogLevelsToNvs();
        Sync7SegmentsBrightnessToNvs();
        SyncLedStripsBrightnessToNvs();
        SyncBuzzerVolumeToNvs();
        SyncSoundEnabledToNvs();
        SyncLcdBacklightEnabledToNvs();
        SyncApplicationSettingsToNvs();

        if (_nvsService.CommitAndClose() != ESP_OK)
        {
            LogError("Failed to commit NVS settings.");
        }
    }

    void NvsSettings::SyncLogLevelsToNvs()
    {
        uint32_t nvsLogLevels = 0;
        const uint32_t logLevels = _log.GetLogLevels();

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint32(LOG_LEVELS_KEY, nvsLogLevels) != ESP_OK) ||
            (nvsLogLevels != logLevels))
        {
            if (_nvsService.WriteUint32(LOG_LEVELS_KEY, logLevels) != ESP_OK)
            {
                LogError("Failed to sync log levels.");
            }
        }
    }

    void NvsSettings::Sync7SegmentsBrightnessToNvs()
    {
        uint8_t nvsBrightness = 0;

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint8(SEVEN_SEGMENT_BRIGHTNESS_KEY, nvsBrightness) != ESP_OK) ||
            (nvsBrightness != _sevenSegmentsBrightness))
        {
            if (_nvsService.WriteUint8(SEVEN_SEGMENT_BRIGHTNESS_KEY,
                                       _sevenSegmentsBrightness) != ESP_OK)
            {
                LogError("Failed to sync 7 segments brightness.");
            }
        }
    }

    void NvsSettings::SyncLedStripsBrightnessToNvs()
    {
        uint8_t nvsBrightness = 0;

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint8(LED_STRIPS_BRIGHTNESS_KEY, nvsBrightness) != ESP_OK) ||
            (nvsBrightness != _ledStripsBrightness))
        {
            if (_nvsService.WriteUint8(LED_STRIPS_BRIGHTNESS_KEY,
                                       _ledStripsBrightness) != ESP_OK)
            {
                LogError("Failed to sync led strips brightness.");
            }
        }
    }

    void NvsSettings::SyncBuzzerVolumeToNvs()
    {
        uint8_t nvsBuzzerVolume = 0;

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint8(BUZZER_VOLUME_KEY, nvsBuzzerVolume) != ESP_OK) ||
            (nvsBuzzerVolume != _buzzerVolume))
        {
            if (_nvsService.WriteUint8(BUZZER_VOLUME_KEY, _buzzerVolume) !=
                ESP_OK)
            {
                LogError("Failed to sync buzzer volume.");
            }
        }
    }

    void NvsSettings::SyncSoundEnabledToNvs()
    {
        uint8_t nvsSoundEnabled = 0;
        const uint8_t soundEnabled = _soundEnabled ? 1U : 0U;

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint8(SOUND_ENABLED_KEY, nvsSoundEnabled) != ESP_OK) ||
            (nvsSoundEnabled != soundEnabled))
        {
            if (_nvsService.WriteUint8(SOUND_ENABLED_KEY, soundEnabled) !=
                ESP_OK)
            {
                LogError("Failed to sync sound enabled.");
            }
        }
    }

    void NvsSettings::SyncLcdBacklightEnabledToNvs()
    {
        uint8_t nvsLcdBacklight = 0;
        const uint8_t lcdBacklight = _lcdBacklightEnabled ? 1U : 0U;

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint8(LCD_BACKLIGHT_KEY, nvsLcdBacklight) != ESP_OK) ||
            (nvsLcdBacklight != lcdBacklight))
        {
            if (_nvsService.WriteUint8(LCD_BACKLIGHT_KEY, lcdBacklight) !=
                ESP_OK)
            {
                LogError("Failed to sync LCD backlight enabled.");
            }
        }
    }

    void NvsSettings::SyncApplicationSettingsToNvs()
    {
        SyncLastSelectedApplicationIndexToNvs();
        SyncLastSelectedViewModeIndexToNvs();
        SyncLastSelectedApplicationTypeIndexToNvs();
        SyncLastSelectedTagIndexToNvs();
    }

    void NvsSettings::SyncLastSelectedApplicationIndexToNvs()
    {
        uint16_t nvsLastSelectedApplicationIndex = 0;

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint16(
                LAST_SELECTED_APPLICATION_INDEX_KEY,
                nvsLastSelectedApplicationIndex) != ESP_OK) ||
            (nvsLastSelectedApplicationIndex != _lastSelectedApplicationIndex))
        {
            if (_nvsService.WriteUint16(LAST_SELECTED_APPLICATION_INDEX_KEY,
                                        _lastSelectedApplicationIndex) !=
                ESP_OK)
            {
                LogError("Failed to sync last selected application index.");
            }
        }
    }

    void NvsSettings::SyncLastSelectedViewModeIndexToNvs()
    {
        uint8_t nvsLastSelectedViewModeIndex = 0;

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint8(
                LAST_SELECTED_VIEW_MODE_INDEX_KEY,
                nvsLastSelectedViewModeIndex) != ESP_OK) ||
            (nvsLastSelectedViewModeIndex != _lastSelectedViewModeIndex))
        {
            if (_nvsService.WriteUint8(LAST_SELECTED_VIEW_MODE_INDEX_KEY,
                                       _lastSelectedViewModeIndex) != ESP_OK)
            {
                LogError("Failed to sync last selected view mode index.");
            }
        }
    }

    void NvsSettings::SyncLastSelectedApplicationTypeIndexToNvs()
    {
        uint8_t nvsLastSelectedApplicationTypeIndex = 0;

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint8(
                LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY,
                nvsLastSelectedApplicationTypeIndex) != ESP_OK) ||
            (nvsLastSelectedApplicationTypeIndex !=
                _lastSelectedApplicationTypeIndex))
        {
            if (_nvsService.WriteUint8(LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY,
                                       _lastSelectedApplicationTypeIndex) !=
                ESP_OK)
            {
                LogError(
                    "Failed to sync last selected application type index.");
            }
        }
    }

    void NvsSettings::SyncLastSelectedTagIndexToNvs()
    {
        uint8_t nvsLastSelectedTag = 0;

        // Write the current value when the key does not exist (first boot).
        if ((_nvsService.ReadUint8(
                LAST_SELECTED_TAG_INDEX_KEY,
                nvsLastSelectedTag) != ESP_OK) ||
            (nvsLastSelectedTag != _lastSelectedTagIndex))
        {
            if (_nvsService.WriteUint8(LAST_SELECTED_TAG_INDEX_KEY,
                                       _lastSelectedTagIndex) != ESP_OK)
            {
                LogError("Failed to sync last selected tag index.");
            }
        }
    }
    } // namespace M20::Nvs

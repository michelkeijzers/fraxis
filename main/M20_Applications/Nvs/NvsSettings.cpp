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
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "../ApplicationsManager.hpp"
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
    const std::string NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY =
        "last_app_index";
    const std::string NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY =
        "last_view_mode";
    const std::string NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY =
        "last_app_type";
    const std::string NvsSettings::LAST_SELECTED_TAG_INDEX_KEY =
        "last_tag_index";

    NvsSettings::NvsSettings(
        M80::NvsService::INvsService& nvsService, M90::Assert::IAssert& assert,
        M90::Log::ILog& log, M20::ApplicationsManager& applicationsManager,
        M20::Queues::I2cOutputQueueWriter& i2cOutputQueueWriter,
        M20::Queues::LedStripsQueueWriter& ledStripsQueueWriter,
        M20::Queues::SevenSegmentsDisplaysQueueWriter
           & sevenSegmentsDisplaysQueueWriter)
        : _nvsService(nvsService), _assert(assert), _log(log),
          _applicationsManager(applicationsManager),
          _i2cOutputQueueWriter(i2cOutputQueueWriter),
          _ledStripsQueueWriter(ledStripsQueueWriter),
          _sevenSegmentsDisplaysQueueWriter(sevenSegmentsDisplaysQueueWriter),
          _nvsVersion(DeviceSettings::NVS_VERSION), _logLevels(0),
          _sevenSegmentsBrightness(
              DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT),
          _ledStripsBrightness(
              DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT),
          _lastSelectedApplicationIndex(0), _lastSelectedViewModeIndex(0),
          _lastSelectedApplicationTypeIndex(0), _lastSelectedTagIndex(0)
    {
    }

    void NvsSettings::Read()
    {
        _nvsService.SetNamespace(NAMESPACE);

        ReadNvsVersion();
        ReadLogLevels();
        Read7SegmentsBrightness();
        ReadLedStripsBrightness();
        ReadApplicationSettings();

        _nvsService.Close();
    }

    void NvsSettings::ReadNvsVersion()
    {
        if (_nvsService.ReadUint8(NVS_VERSION_KEY, _nvsVersion))
        {
            // For future use, we can check the NVS version and perform
            // migrations if needed.
        }
        else
        {
            _nvsVersion = DeviceSettings::NVS_VERSION;
            _assert.Equals(M30::Types::ETaskId::System,
                           _nvsService.WriteUint8(NVS_VERSION_KEY, _nvsVersion),
                           ESP_OK, "Failed to write NVS version.");
        }
    }

    void NvsSettings::ReadLogLevels()
    {
        if (_nvsService.ReadUint32(LOG_LEVELS_KEY, _logLevels))
        {
            _log.SetLogLevels(_logLevels);
        }
        else
        {
            _logLevels = DeviceSettings::LOG_LEVELS_DEFAULT;
            _assert.Equals(M30::Types::ETaskId::System,
                           _nvsService.WriteUint32(LOG_LEVELS_KEY, _logLevels),
                           ESP_OK, "Failed to write log levels.");
        }
    }

    void NvsSettings::Read7SegmentsBrightness()
    {
        if (_nvsService.ReadUint8(SEVEN_SEGMENT_BRIGHTNESS_KEY,
                                  _sevenSegmentsBrightness))
        {
            _sevenSegmentsDisplaysQueueWriter.SendTm1637Brightness(
                M30::Types::ETm1637Id::CentralPanel, _sevenSegmentsBrightness);
        }
        else
        {
            _sevenSegmentsBrightness =
                DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT;
            _assert.Equals(M30::Types::ETaskId::System,
                           _nvsService.WriteUint8(SEVEN_SEGMENT_BRIGHTNESS_KEY,
                                                  _sevenSegmentsBrightness),
                           ESP_OK, "Failed to write 7 segments brightness.");
        }
    }

    void NvsSettings::ReadLedStripsBrightness()
    {
        if (_nvsService.ReadUint8(LED_STRIPS_BRIGHTNESS_KEY,
                                  _ledStripsBrightness))
        {
            _ledStripsQueueWriter.SendLedStripsBrightness(_ledStripsBrightness);
        }
        else
        {
            _ledStripsBrightness =
                DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT;
            _assert.Equals(M30::Types::ETaskId::System,
                           _nvsService.WriteUint8(LED_STRIPS_BRIGHTNESS_KEY,
                                                  _ledStripsBrightness),
                           ESP_OK, "Failed to write led strips brightness.");
        }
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
        if (_nvsService.ReadUint16(LAST_SELECTED_APPLICATION_INDEX_KEY,
                                   _lastSelectedApplicationIndex))
        {
            GetMenuApplication()
                ->GetStates()
                .GetApplicationSelectionStates()
                .SetSelectedApplicationIndex(_lastSelectedApplicationIndex);
        }
        else
        {
            _lastSelectedApplicationIndex = 0;
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteUint16(LAST_SELECTED_APPLICATION_INDEX_KEY,
                                        _lastSelectedApplicationIndex),
                ESP_OK, "Failed to write last selected application index.");
        }
    }

    void NvsSettings::ReadLastSelectedViewModeIndex()
    {
        if (_nvsService.ReadUint8(LAST_SELECTED_VIEW_MODE_INDEX_KEY,
                                  _lastSelectedViewModeIndex))
        {
            GetMenuApplication()
                ->GetStates()
                .GetApplicationSelectionStates()
                .SetSelectedViewMode(
                    static_cast<
                        M27::States::ApplicationSelectionStates::EViewMode>(
                        _lastSelectedViewModeIndex));
        }
        else
        {
            _lastSelectedViewModeIndex = 0;
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteUint8(LAST_SELECTED_VIEW_MODE_INDEX_KEY,
                                       _lastSelectedViewModeIndex),
                ESP_OK, "Failed to write last selected view mode index.");
        }
    }

    void NvsSettings::ReadLastSelectedApplicationTypeIndex()
    {
        if (_nvsService.ReadUint8(LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY,
                                  _lastSelectedApplicationTypeIndex))
        {
            GetMenuApplication()
                ->GetStates()
                .GetApplicationSelectionStates()
                .SetSelectedApplicationType(
                    static_cast<M20::Applications::Application::EType>(
                        _lastSelectedApplicationTypeIndex));
        }
        else
        {
            _lastSelectedApplicationTypeIndex = 0;
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteUint8(LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY,
                                       _lastSelectedApplicationTypeIndex),
                ESP_OK,
                "Failed to write last selected application type index.");
        }
    }

    void NvsSettings::ReadLastSelectedTagIndex()
    {
        if (_nvsService.ReadUint8(LAST_SELECTED_TAG_INDEX_KEY,
                                  _lastSelectedTagIndex))
        {
            GetMenuApplication()
                ->GetStates()
                .GetApplicationSelectionStates()
                .SetSelectedTagIndex(_lastSelectedTagIndex);
        }
        else
        {
            _lastSelectedTagIndex = 0;
            _assert.Equals(M30::Types::ETaskId::System,
                           _nvsService.WriteUint8(LAST_SELECTED_TAG_INDEX_KEY,
                                                  _lastSelectedTagIndex),
                           ESP_OK, "Failed to write last selected tag index.");
        }
    }

    uint8_t NvsSettings::GetNvsVersion() const { return _nvsVersion; }

    uint32_t NvsSettings::GetLogLevels() const { return _logLevels; }

    void NvsSettings::SetLogLevels(uint32_t logLevels)
    {
        _logLevels = logLevels;
    }

    uint8_t NvsSettings::Get7SegmentsBrightness() const
    {
        return _sevenSegmentsBrightness;
    }

    void NvsSettings::Set7SegmentsBrightness(uint8_t brightness)
    {
        _sevenSegmentsBrightness = brightness;
    }

    uint8_t NvsSettings::GetLedStripsBrightness() const
    {
        return _ledStripsBrightness;
    }

    void NvsSettings::SetLedStripsBrightness(uint8_t brightness)
    {
        _ledStripsBrightness = brightness;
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

    void
    NvsSettings::SetLastSelectedViewModeIndex(uint8_t lastSelectedViewModeIndex)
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

    void NvsSettings::SetLastSelectedTagIndex(uint8_t lastSelectedTagIndex)
    {
        _lastSelectedTagIndex = lastSelectedTagIndex;
    }

    void NvsSettings::Sync()
    {
        _nvsService.SetNamespace(NAMESPACE);

        SyncLogLevelsToNvs();
        Sync7SegmentsBrightnessToNvs();
        SyncLedStripsBrightnessToNvs();
        SyncApplicationSettingsToNvs();

        _assert.Equals(M30::Types::ETaskId::System,
                       _nvsService.CommitAndClose(), ESP_OK,
                       "Failed to commit NVS settings.");
    }

    void NvsSettings::SyncLogLevelsToNvs()
    {
        uint32_t nvsLogLevels;
        // Do not check read, the key can not exist (during first boot).
        _nvsService.ReadUint32(LOG_LEVELS_KEY, nvsLogLevels);
        uint32_t logLevels = _log.GetLogLevels();
        if (nvsLogLevels != logLevels)
        {
            _assert.Equals(M30::Types::ETaskId::System,
                           _nvsService.WriteUint32(LOG_LEVELS_KEY, logLevels),
                           ESP_OK, "Failed to sync log levels.");
        }
    }

    void NvsSettings::Sync7SegmentsBrightnessToNvs()
    {
        // Do not check read, the key can not exist (during first boot).
        uint8_t nvsBrightness;
        _nvsService.ReadUint8(SEVEN_SEGMENT_BRIGHTNESS_KEY, nvsBrightness);
        if (nvsBrightness != _sevenSegmentsBrightness)
        {
            _assert.Equals(M30::Types::ETaskId::System,
                           _nvsService.WriteUint8(SEVEN_SEGMENT_BRIGHTNESS_KEY,
                                                  _sevenSegmentsBrightness),
                           ESP_OK, "Failed to sync 7 segments brightness.");
        }
    }

    void NvsSettings::SyncLedStripsBrightnessToNvs()
    {
        uint8_t nvsBrightness;
        // Do not check read, the key can not exist (during first boot).
        _nvsService.ReadUint8(LED_STRIPS_BRIGHTNESS_KEY, nvsBrightness);
        if (nvsBrightness != _ledStripsBrightness)
        {
            _assert.Equals(M30::Types::ETaskId::System,
                           _nvsService.WriteUint8(LED_STRIPS_BRIGHTNESS_KEY,
                                                  _ledStripsBrightness),
                           ESP_OK, "Failed to sync led strips brightness.");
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
        // Do not check read, the key can not exist (during first boot).
        uint16_t nvsLastSelectedApplicationIndex;
        _nvsService.ReadUint16(LAST_SELECTED_APPLICATION_INDEX_KEY,
                               nvsLastSelectedApplicationIndex);
        if (nvsLastSelectedApplicationIndex != _lastSelectedApplicationIndex)
        {
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteUint16(LAST_SELECTED_APPLICATION_INDEX_KEY,
                                        _lastSelectedApplicationIndex),
                ESP_OK, "Failed to sync last selected application index.");
        }
    }

    void NvsSettings::SyncLastSelectedViewModeIndexToNvs()
    {
        uint8_t nvsLastSelectedViewModeIndex;
        // Do not check read, the key can not exist (during first boot).
        _nvsService.ReadUint8(LAST_SELECTED_VIEW_MODE_INDEX_KEY,
                              nvsLastSelectedViewModeIndex);
        if (nvsLastSelectedViewModeIndex != _lastSelectedViewModeIndex)
        {
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteUint8(LAST_SELECTED_VIEW_MODE_INDEX_KEY,
                                       _lastSelectedViewModeIndex),
                ESP_OK, "Failed to sync last selected view mode index.");
        }
    }

    void NvsSettings::SyncLastSelectedApplicationTypeIndexToNvs()
    {
        uint8_t nvsLastSelectedApplicationTypeIndex;
        // Do not check read, the key can not exist (during first boot).
        _nvsService.ReadUint8(LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY,
                              nvsLastSelectedApplicationTypeIndex);

        if (nvsLastSelectedApplicationTypeIndex !=
            _lastSelectedApplicationTypeIndex)
        {
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteUint8(LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY,
                                       _lastSelectedApplicationTypeIndex),
                ESP_OK, "Failed to sync last selected application type index.");
        }
    }

    void NvsSettings::SyncLastSelectedTagIndexToNvs()
    {
        uint8_t nvsLastSelectedTag;
        // Do not check read, the key can not exist (during first boot).
        _nvsService.ReadUint8(LAST_SELECTED_TAG_INDEX_KEY, nvsLastSelectedTag);
        if (nvsLastSelectedTag != _lastSelectedTagIndex)
        {
            _assert.Equals(M30::Types::ETaskId::System,
                           _nvsService.WriteUint8(LAST_SELECTED_TAG_INDEX_KEY,
                                                  _lastSelectedTagIndex),
                           ESP_OK, "Failed to sync last selected tag index.");
        }
    }

    M27::MenuApplication *NvsSettings::GetMenuApplication()
    {
        return _applicationsManager.GetMenuApplication();
    }
} // namespace M20::Nvs
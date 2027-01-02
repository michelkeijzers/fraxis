// @file NvsSettings.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "INvsMenu.hpp"
#include <string>

namespace M80::NvsService
{
    class INvsService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M20::Queues
{
    class I2cOutputQueueWriter;
    class LedStripsQueueWriter;
    class SevenSegmentsDisplaysQueueWriter;
} // namespace M20::Queues

namespace M27
{
    class MenuApplication;
}

namespace M20::Nvs
{
    class NvsSettings : public INvsMenu
    {
    public:
        static const std::string NAMESPACE;

        static const std::string NVS_VERSION_KEY;

        static const std::string LOG_LEVELS_KEY;

        static const std::string SEVEN_SEGMENT_BRIGHTNESS_KEY;

        static const std::string LED_STRIPS_BRIGHTNESS_KEY;

        static const std::string BUZZER_VOLUME_KEY;

        static const std::string SOUND_ENABLED_KEY;

        static const std::string LCD_BACKLIGHT_KEY;

        static const std::string LAST_SELECTED_APPLICATION_INDEX_KEY;

        static const std::string LAST_SELECTED_VIEW_MODE_INDEX_KEY;

        static const std::string LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY;

        static const std::string LAST_SELECTED_TAG_INDEX_KEY;

        NvsSettings(
            M80::NvsService::INvsService& nvsService,
            M90::Assert::IAssert& assert, M90::Log::ILog& log,
            M20::Queues::I2cOutputQueueWriter& i2cOutputQueueWriter,
            M20::Queues::LedStripsQueueWriter& ledStripsQueueWriter,
            M20::Queues::SevenSegmentsDisplaysQueueWriter& sevenSegmentsDisplaysQueueWriter);

        NvsSettings(
            const NvsSettings& ) = delete;

        NvsSettings& operator=(
            const NvsSettings& ) = delete;

        NvsSettings(
            NvsSettings &&) = delete;

        NvsSettings& operator=(
            NvsSettings &&) = delete;

        ~NvsSettings() = default;

        void Read();

        [[nodiscard]] uint8_t GetNvsVersion() const;

        [[nodiscard]] uint32_t GetLogLevels() const;

        void SetLogLevels(
            uint32_t logLevels);

        [[nodiscard]] uint8_t Get7SegmentsBrightness() const;

        void Set7SegmentsBrightness(
            uint8_t brightness);

        [[nodiscard]] uint8_t GetLedStripsBrightness() const;

        void SetLedStripsBrightness(
            uint8_t brightness);

        [[nodiscard]] uint8_t GetBuzzerVolume() const;

        void SetBuzzerVolume(uint8_t volume);

        [[nodiscard]] bool GetSoundEnabled() const;

        void SetSoundEnabled(bool enabled);

        [[nodiscard]] bool GetLcdBacklightEnabled() const;

        void SetLcdBacklightEnabled(bool enabled);

        /// @brief Resets the five system settings to their defaults.
        void ResetSystemSettings();

        [[nodiscard]] uint16_t GetLastSelectedApplicationIndex() const override;

        void SetLastSelectedApplicationIndex(
            uint16_t lastSelectedApplicationIndex);

        [[nodiscard]] uint8_t GetLastSelectedViewModeIndex() const override;

        void SetLastSelectedViewModeIndex(
            uint8_t lastSelectedViewModeIndex);

        [[nodiscard]] uint8_t GetLastSelectedApplicationTypeIndex() const override;

        void SetLastSelectedApplicationTypeIndex(
            uint8_t lastSelectedApplicationTypeIndex);

        [[nodiscard]] uint8_t GetLastSelectedTagIndex() const override;

        void SetLastSelectedTagIndex(
            uint8_t lastSelectedTagIndex);

        /// @brief Sync settings.
        void Sync();

    private:
        void LogError(
            const char* message);

        void ReadNvsVersion();

        void ReadLogLevels();

        void Read7SegmentsBrightness();

        void ReadLedStripsBrightness();

        void ReadBuzzerVolume();

        void ReadSoundEnabled();

        void ReadLcdBacklightEnabled();

        void ReadApplicationSettings();

        void ReadLastSelectedApplicationIndex();

        void ReadLastSelectedViewModeIndex();

        void ReadLastSelectedApplicationTypeIndex();

        void ReadLastSelectedTagIndex();

        void SyncLogLevelsToNvs();

        void Sync7SegmentsBrightnessToNvs();

        void SyncLedStripsBrightnessToNvs();

        void SyncBuzzerVolumeToNvs();

        void SyncSoundEnabledToNvs();

        void SyncLcdBacklightEnabledToNvs();

        void SyncApplicationSettingsToNvs();

        void SyncLastSelectedApplicationIndexToNvs();

        void SyncLastSelectedViewModeIndexToNvs();

        void SyncLastSelectedApplicationTypeIndexToNvs();

        void SyncLastSelectedTagIndexToNvs();

        M80::NvsService::INvsService& _nvsService;

        M90::Assert::IAssert& _assert;

        M90::Log::ILog& _log;

        M20::Queues::I2cOutputQueueWriter& _i2cOutputQueueWriter;

        M20::Queues::LedStripsQueueWriter& _ledStripsQueueWriter;

        M20::Queues::SevenSegmentsDisplaysQueueWriter& _sevenSegmentsDisplaysQueueWriter;

        M27::MenuApplication *GetMenuApplication();

        uint8_t _nvsVersion;

        uint32_t _logLevels;

        uint8_t _sevenSegmentsBrightness;

        uint8_t _ledStripsBrightness;

        uint8_t _buzzerVolume;

        bool _soundEnabled;

        bool _lcdBacklightEnabled;

        uint16_t _lastSelectedApplicationIndex;

        uint8_t _lastSelectedViewModeIndex;

        uint8_t _lastSelectedApplicationTypeIndex;

        uint8_t _lastSelectedTagIndex;

        bool _defaultsWritten;
    };
} // namespace M20::Nvs

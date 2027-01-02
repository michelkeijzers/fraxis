// @file IApplicationCommands.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Applications/Application.hpp"
#include "Games/Highscores.hpp"
#include "Settings/Presets.hpp"
#include <cstdint>
#include <optional>
#include <string_view>

namespace M20
{
    /// @brief Class for application start, pause, resume, stop. 
    /// Inherited by ApplicationsManager, used in menu.
    class IApplicationCommands
    {
    public:
        virtual M20::Applications::Application* GetActiveApplication() = 0;

        [[nodiscard]] virtual bool IsPaused() const = 0;

        virtual void StartApplication(
            M20::Applications::EApplicationId applicationId) = 0;

        virtual void PauseApplication() = 0;

        virtual void ResumeApplication() = 0;

        virtual void StopApplication(
            M20::Applications::EApplicationId applicationId) = 0;

        virtual void SyncNvsSettings() = 0;

        /// @brief Resets all system settings to defaults, applies them and
        /// stores them in NVS.
        virtual void ResetSystemSettings() = 0;

        virtual void SyncNvsApplicationsInfo() = 0;

        /// @brief Starts loading the highscores of an application.
        virtual void RequestHighscores(
            M20::Applications::EApplicationId applicationId) = 0;

        [[nodiscard]] virtual M20::Games::EHighscoresStatus GetHighscoresStatus(
            M20::Applications::EApplicationId applicationId) const = 0;

        [[nodiscard]] virtual const M20::Games::Highscores& GetHighscores(
            M20::Applications::EApplicationId applicationId) const = 0;

        /// @brief Clears the stored highscores of all presets of an
        /// application and stores the file. Presets and settings stay.
        virtual void ResetHighscores(
            M20::Applications::EApplicationId applicationId) = 0;

        /// @brief Resets the settings of all presets of an application to
        /// their defaults and stores the file. Presets and highscores stay.
        virtual void ResetSettings(
            M20::Applications::EApplicationId applicationId) = 0;

        /// @brief Score handed over by the active game, if any.
        [[nodiscard]] virtual std::optional<uint32_t> GetPendingHighscore() const = 0;

        /// @brief Adds a score for an application and stores it on the SD card.
        virtual void SubmitHighscore(
            M20::Applications::EApplicationId applicationId,
            std::string_view name,
            uint32_t score) = 0;

        /// @brief The presets of an application as loaded in memory.
        [[nodiscard]] virtual const M20::Settings::Presets& GetPresets(
            M20::Applications::EApplicationId applicationId) const = 0;

        /// @brief The presets of an application, for editing in the menu.
        [[nodiscard]] virtual M20::Settings::Presets& EditPresets(
            M20::Applications::EApplicationId applicationId) = 0;

        /// @brief Writes all presets, settings and highscores to the SD card.
        virtual void StorePresets(
            M20::Applications::EApplicationId applicationId) = 0;

        /// @brief General (device) settings from NVS, not per application.
        [[nodiscard]] virtual uint8_t Get7SegmentsBrightness() const = 0;

        virtual void Set7SegmentsBrightness(uint8_t brightness) = 0;

        [[nodiscard]] virtual uint8_t GetLedStripsBrightness() const = 0;

        virtual void SetLedStripsBrightness(uint8_t brightness) = 0;

        [[nodiscard]] virtual uint8_t GetBuzzerVolume() const = 0;

        virtual void SetBuzzerVolume(uint8_t volume) = 0;

        [[nodiscard]] virtual bool GetSoundEnabled() const = 0;

        virtual void SetSoundEnabled(bool enabled) = 0;

        [[nodiscard]] virtual bool GetLcdBacklightEnabled() const = 0;

        virtual void SetLcdBacklightEnabled(bool enabled) = 0;

        virtual void PlayBuzzerPreview(uint8_t volume) = 0;

        virtual void StopBuzzerPreview() = 0;
    };
} // namespace M20

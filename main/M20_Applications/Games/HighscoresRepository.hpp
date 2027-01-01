// @file HighscoresRepository.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Highscores.hpp"
#include "../Applications/ApplicationIds.hpp"
#include "../Settings/ApplicationFileFormat.hpp"
#include "../Settings/Presets.hpp"
#include "../Settings/SettingsModel.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace M20::Queues
{
    class SpiOutputQueueWriter;
}

namespace M20::Games
{
    /// @brief In-memory presets, settings and highscores per application,
    /// loaded and stored on the micro SD card through the SPI queues.
    /// The file has format version 2, see ApplicationFileFormat.hpp.
    class HighscoresRepository
    {
    public:
        explicit HighscoresRepository(
            M20::Queues::SpiOutputQueueWriter& spiOutputQueueWriter);

        HighscoresRepository(
            const HighscoresRepository&) = delete;

        HighscoresRepository& operator=(
            const HighscoresRepository&) = delete;

        HighscoresRepository(
            HighscoresRepository&&) = delete;

        HighscoresRepository& operator=(
            HighscoresRepository&&) = delete;

        ~HighscoresRepository() = default;

        /// @brief Requests the presets and highscores of an application from
        /// the SD card. The file is read in chunks.
        void RequestLoad(
            M20::Applications::EApplicationId applicationId);

        [[nodiscard]] EHighscoresStatus GetStatus(
            M20::Applications::EApplicationId applicationId) const;

        /// @brief Highscores of the selected preset.
        [[nodiscard]] const Highscores& Get(
            M20::Applications::EApplicationId applicationId) const;

        /// @brief All presets of an application.
        [[nodiscard]] const M20::Settings::Presets& GetPresets(
            M20::Applications::EApplicationId applicationId) const;

        /// @brief All presets of an application, for editing in the menu.
        [[nodiscard]] M20::Settings::Presets& EditPresets(
            M20::Applications::EApplicationId applicationId);

        /// @brief One setting of the selected preset, as a copy.
        /// @return std::nullopt when the application or setting does not exist.
        [[nodiscard]] std::optional<M20::Settings::SettingValue> GetSetting(
            M20::Applications::EApplicationId applicationId,
            std::string_view name) const;

        /// @brief Adds a score to the highscores of the selected preset and
        /// writes the application file.
        void Submit(
            M20::Applications::EApplicationId applicationId,
            std::string_view name,
            uint32_t score);

        /// @brief Clears the highscores of all presets and stores the file.
        /// The presets and their settings stay.
        void Reset(
            M20::Applications::EApplicationId applicationId);

        /// @brief Resets the settings of all presets to their defaults and
        /// stores the file. Presets, names and highscores stay.
        void ResetSettings(
            M20::Applications::EApplicationId applicationId);

        /// @brief Writes all presets, settings and highscores of an
        /// application to the SD card.
        void Store(
            M20::Applications::EApplicationId applicationId);

        /// @brief True while a chunked write of an application file is active.
        [[nodiscard]] bool IsWriteActive() const;

        void OnFileStatus(
            const M30::Spi::SpiInputQueue::Message& message);

        void OnFileDataChunk(
            const M30::Spi::SpiInputQueue::Message& message);

    private:
        static constexpr size_t NUMBER_OF_APPLICATIONS =
            static_cast<size_t>(M20::Applications::EApplicationId::Count);

        static constexpr uint8_t NO_REQUEST = 0;

        static bool IsValidApplication(
            M20::Applications::EApplicationId applicationId);

        M20::Queues::SpiOutputQueueWriter& _spiOutputQueueWriter;

        std::array<M20::Settings::Presets, NUMBER_OF_APPLICATIONS> _presets;

        std::array<EHighscoresStatus, NUMBER_OF_APPLICATIONS> _statuses;

        uint8_t _pendingRequestId;

        M20::Applications::EApplicationId _pendingApplicationId;

        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            _readBuffer;

        size_t _readLength;

        /// @brief Clears the highscores of all presets of an application.
        void ClearHighscores(size_t index);

        /// @brief Clears the highscores and stores the file.
        void CompleteReset(M20::Applications::EApplicationId applicationId);

        /// @brief Resets the settings and stores the file.
        void CompleteResetSettings(
            M20::Applications::EApplicationId applicationId);

        void StartWrite(M20::Applications::EApplicationId applicationId);

        void SendNextWriteChunk();

        /// @brief Starts a write for the first dirty application that is not
        /// skipApplication (when valid).
        /// @return True when a write was started.
        bool StartNextDirtyWrite(
            M20::Applications::EApplicationId skipApplication =
                M20::Applications::EApplicationId::Count);

        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            _writeBuffer;

        std::array<bool, NUMBER_OF_APPLICATIONS> _dirty;

        std::array<bool, NUMBER_OF_APPLICATIONS> _resetPending;

        std::array<bool, NUMBER_OF_APPLICATIONS> _resetSettingsPending;

        M20::Applications::EApplicationId _writeApplicationId;

        uint16_t _writeLength;

        uint16_t _writeOffset;

        uint8_t _writeRequestId;

        uint8_t _writeAttempts;

        bool _writeActive;
    };
} // namespace M20::Games

// @file HighscoresRepository.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Highscores.hpp"
#include "HighscoresFormat.hpp"
#include "../Applications/ApplicationIds.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace M20::Queues
{
    class SpiOutputQueueWriter;
}

namespace M20::Games
{
    /// @brief In-memory highscores per application, loaded and stored on the
    /// micro SD card through the SPI queues.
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

        /// @brief Requests the highscores of an application from the SD card.
        void RequestLoad(
            M20::Applications::EApplicationId applicationId);

        [[nodiscard]] EHighscoresStatus GetStatus(
            M20::Applications::EApplicationId applicationId) const;

        [[nodiscard]] const Highscores& Get(
            M20::Applications::EApplicationId applicationId) const;

        /// @brief Adds a score to the list and writes the file.
        void Submit(
            M20::Applications::EApplicationId applicationId,
            std::string_view name,
            uint32_t score);

        /// @brief Clears the list and deletes the file.
        void Reset(
            M20::Applications::EApplicationId applicationId);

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

        std::array<Highscores, NUMBER_OF_APPLICATIONS> _highscores;

        std::array<EHighscoresStatus, NUMBER_OF_APPLICATIONS> _statuses;

        uint8_t _pendingRequestId;

        M20::Applications::EApplicationId _pendingApplicationId;

        std::array<uint8_t, HighscoresFormat::MAX_FILE_SIZE> _readBuffer;

        size_t _readLength;
    };
} // namespace M20::Games

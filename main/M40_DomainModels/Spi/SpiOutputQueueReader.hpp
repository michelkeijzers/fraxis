// @file SpiOutputQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"
#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include <array>
#include <cstdint>
#include <string>

namespace M90::Assert
{
    class IAssert;
}

namespace M40::SpiService
{
    class MicroSdCardDomainModel;

    class SpiOutputQueueReader : public M30::QueueProcessor
    {
    public:
        static constexpr uint8_t MAX_PENDING_RESPONSES = 2;

        SpiOutputQueueReader(
            M30::Spi::SpiOutputQueue& spiOutputQueue,
            MicroSdCardDomainModel& microSdCard,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        SpiOutputQueueReader(
            const SpiOutputQueueReader&) = delete;
    
        SpiOutputQueueReader& operator=(
            const SpiOutputQueueReader&) = delete;
    
        SpiOutputQueueReader(
            SpiOutputQueueReader&&) = delete;
    
        SpiOutputQueueReader& operator=(
            SpiOutputQueueReader&&) = delete;

        ~SpiOutputQueueReader() override = default;
    
        /// @brief Handles one request. Returns false when no request can be
        /// handled now (queue empty, or responses are still pending).
        bool HandleMessage();

        [[nodiscard]] bool HasPendingResponse() const;

        /// @brief Returns the oldest pending response without removing it.
        [[nodiscard]] const M30::Spi::SpiInputQueue::Message&
            GetPendingResponse() const;

        /// @brief Removes and returns the oldest pending response message.
        M30::Spi::SpiInputQueue::Message PopPendingResponse();

    private:
        M30::Spi::SpiOutputQueue& GetSpiOutputQueue();

        void AddResponse(
            const M30::Spi::SpiInputQueue::Message& message);

        void ProcessMessage(
            const M30::Spi::SpiOutputQueue::Message& message);

        void HandleRead(
            const M30::Spi::SpiOutputQueue::Message& message,
            const std::string& filePath);

        void HandleWrite(
            const M30::Spi::SpiOutputQueue::Message& message,
            const std::string& filePath);

        void HandleDelete(
            const M30::Spi::SpiOutputQueue::Message& message,
            const std::string& filePath);

        MicroSdCardDomainModel& _microSdCard;

        std::array<M30::Spi::SpiInputQueue::Message, MAX_PENDING_RESPONSES>
            _pendingResponses;

        uint8_t _pendingCount;
    };
}

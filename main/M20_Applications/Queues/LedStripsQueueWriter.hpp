// @file LedStripsQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>

namespace M30::LedStrips
{
    class LedStripsQueue;
}

namespace M20::Queues
{
    class LedStripsQueueWriter : public M30::QueueProcessor
    {
    public:
        LedStripsQueueWriter(
            M90::Assert::IAssert& assert, 
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M30::LedStrips::LedStripsQueue& ledStripsQueue);

        LedStripsQueueWriter(
            const LedStripsQueueWriter& ) = delete;

        LedStripsQueueWriter& operator=(
            const LedStripsQueueWriter& ) = delete;

        LedStripsQueueWriter(
            LedStripsQueueWriter &&) = delete;

        LedStripsQueueWriter& operator=(
            LedStripsQueueWriter &&) = delete;

        ~LedStripsQueueWriter() override = default;

        /// @brief Sets the brightness for all LED panels.
        void SendLedStripsBrightness(
            uint8_t brightness);

        void SendPixel(
            M30::Types::ELedPanelId panelId,
            uint8_t xPosition, 
            uint8_t yPosition, 
            uint8_t red,
            uint8_t green, 
            uint8_t blue);

        void SendFrameReady(
            M30::Types::ELedPanelId panelId);

    private:
        M30::LedStrips::LedStripsQueue& GetLedStripsQueue();
    };
} // namespace M20::Queues

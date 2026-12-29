// @file LedStripsQueue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Color.hpp"
#include "Position.hpp"
#include "../Queue.hpp"
#include "../Types.hpp"

namespace M81::RtosQueue
{
    class RtosQueue;
}

namespace M30::LedStrips
{
    class LedStripsQueue : public Queue
    {
    public:
        LedStripsQueue(
            M81::RtosQueue::IRtosQueue& rtosQueue);

        LedStripsQueue(
            const LedStripsQueue&) = delete;

        LedStripsQueue& operator=(
            const LedStripsQueue&) = delete;

        LedStripsQueue(
            LedStripsQueue&&) = delete;

        LedStripsQueue& operator=(
            LedStripsQueue&&) = delete;

        ~LedStripsQueue() override = default;

        struct Message
        {
            enum class EType : uint8_t
            {
                Brightness,
                Pixel,
                FrameReady
            };

            EType type;

            union 
            {
                /// @brief Position and color
                /// @details Position and Color are not allowed in a union because it deletes the
                /// constructor. 
                /// Other options are unwanted, such as std::variant or not using unions.
                struct
                {
                    uint8_t percentage;
                } brightness;
                struct
                {
                    M30::Types::ELedPanelId panelId;
                    uint8_t xPosition;
                    uint8_t yPosition;
                    uint8_t red;
                    uint8_t green;
                    uint8_t blue;
                } pixel;

                struct
                {
                    M30::Types::ELedPanelId panelId;
                } frameReady;
            };
        };

        /// @brief One frame has 872 pixel messages and 3 FrameReady messages.
        constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 1000;
        constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);    
    };
}

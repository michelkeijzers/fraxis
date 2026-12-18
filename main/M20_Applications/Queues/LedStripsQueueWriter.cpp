// @file LedStripsQueueWriter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "LedStripsQueueWriter.hpp"
#include "../../M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../ApplicationsManager.hpp"

namespace M20::Queues
{
    LedStripsQueueWriter::LedStripsQueueWriter(
        M90::Assert::IAssert& assert, M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::LedStrips::LedStripsQueue& ledStripsQueue,
        ApplicationsManager& applicationsManager)
        : M30::QueueProcessor(assert, log, stringUtilities),
          _applicationsManager(applicationsManager)
    {
        SetQueue(ledStripsQueue);
    }

    M30::LedStrips::LedStripsQueue& LedStripsQueueWriter::GetLedStripsQueue()
    {
        return static_cast<M30::LedStrips::LedStripsQueue& >(GetQueue());
    }

    void LedStripsQueueWriter::SendLedStripsBrightness(uint8_t brightness)
    {
        M30::LedStrips::LedStripsQueue::Message message{};
        message.type =
            M30::LedStrips::LedStripsQueue::Message::EType::Brightness;
        message.brightness.percentage = brightness;
        GetLedStripsQueue().GetRtosQueue().Send(&message, 0);
    }

    void LedStripsQueueWriter::SendPixel(uint8_t xPosition, uint8_t yPosition,
                                         uint8_t red, uint8_t green,
                                         uint8_t blue)
    {
        M30::LedStrips::LedStripsQueue::Message message{};
        message.type = M30::LedStrips::LedStripsQueue::Message::EType::Pixel;
        message.pixel.xPosition = xPosition;
        message.pixel.yPosition = yPosition;
        message.pixel.red = red;
        message.pixel.green = green;
        message.pixel.blue = blue;
        GetLedStripsQueue().GetRtosQueue().Send(&message, 0);
    }

    void LedStripsQueueWriter::SendFrameReady()
    {
        M30::LedStrips::LedStripsQueue::Message message{};
        message.type =
            M30::LedStrips::LedStripsQueue::Message::EType::FrameReady;
        GetLedStripsQueue().GetRtosQueue().Send(&message, 0);
    }
} // namespace M20::Queues

// @file SevenSegmentsDisplaysQueueWriter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SevenSegmentsDisplaysQueueWriter.hpp"
#include "../../M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "../../M90_Utilities/String/StringUtilities.hpp"
#include "../ApplicationsManager.hpp"

namespace M20::Queues
{
    SevenSegmentsDisplaysQueueWriter::SevenSegmentsDisplaysQueueWriter(
        M90::Assert::IAssert& assert, M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue
           & sevenSegmentsDisplaysQueue,
        ApplicationsManager& applicationsManager)
        : M30::QueueProcessor(assert, log, stringUtilities),
          _applicationsManager(applicationsManager)
    {
        SetQueue(sevenSegmentsDisplaysQueue);
    }

    M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& 
    SevenSegmentsDisplaysQueueWriter::GetSevenSegmentsDisplaysQueue()
    {
        return static_cast<
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& >(
            GetQueue());
    }

    void SevenSegmentsDisplaysQueueWriter::SendTm1637Enable(
        M30::Types::ETm1637Id tm1637Id, bool on)
    {
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message
            message = {};
        message.type = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::
            Message::EType::Tm1637Enable;
        message.tm1637Enable.id = tm1637Id;
        message.tm1637Enable.on = on;
        GetSevenSegmentsDisplaysQueue().GetRtosQueue().Send(&message, 0);
    }

    void SevenSegmentsDisplaysQueueWriter::SendTm1637Brightness(
        M30::Types::ETm1637Id tm1637Id, uint8_t brightness)
    {
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message
            message = {};
        message.type = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::
            Message::EType::Tm1637Brightness;
        message.tm1637Brightness.id = tm1637Id;
        message.tm1637Brightness.brightness = brightness;
        GetSevenSegmentsDisplaysQueue().GetRtosQueue().Send(&message, 0);
    }

    void SevenSegmentsDisplaysQueueWriter::SendTm1637Value(
        M30::Types::ETm1637Id tm1637Id, uint32_t value)
    {
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message
            message = {};
        message.type = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::
            Message::EType::Tm1637Value;
        message.tm1637Value.id = tm1637Id;
        message.tm1637Value.value = value;

        GetSevenSegmentsDisplaysQueue().GetRtosQueue().Send(&message, 0);
    }

    void SevenSegmentsDisplaysQueueWriter::SendTm1637Time(
        M30::Types::ETm1637Id tm1637Id, uint8_t first, uint8_t second)
    {
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message
            message = {};
        message.type = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::
            Message::EType::Tm1637Time;
        message.tm1637Time.id = tm1637Id;
        message.tm1637Time.first = first;
        message.tm1637Time.second = second;
        GetSevenSegmentsDisplaysQueue().GetRtosQueue().Send(&message, 0);
    }
} // namespace M20::Queues

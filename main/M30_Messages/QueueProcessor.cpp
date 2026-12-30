// @file QueueProcessor.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "QueueProcessor.hpp"
#include "../M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp" 

namespace M30
{
    QueueProcessor::QueueProcessor(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :
        _assert(assert),
        _log(log),
        _stringUtilities(stringUtilities),
        _queue(nullptr),
        _droppedMessageCount(0)
    {}

    void QueueProcessor::SetQueue(
        Queue& queue)
    {
        _queue = &queue;
    }

    Queue& QueueProcessor::GetQueue()
    {
        return *_queue;
    }

    M90::Assert::IAssert& QueueProcessor::GetAssert() const
    {
        return _assert;
    }

    M90::Log::ILog& QueueProcessor::GetLog() const
    {
        return _log;
    }

    M90::String::IStringUtilities& QueueProcessor::GetStringUtilities() const
    {
        return _stringUtilities;
    }

    bool QueueProcessor::SendMessage(const void* message)
    {
        return GetQueue().GetRtosQueue().Send(message, 0);
    }

    void QueueProcessor::SendMessageOrCountDrop(const void* message)
    {
        if (!SendMessage(message))
        {
            _droppedMessageCount.fetch_add(1, std::memory_order_relaxed);
        }
    }

    uint32_t QueueProcessor::GetDroppedMessageCount() const
    {
        return _droppedMessageCount.load(std::memory_order_relaxed);
    }
}

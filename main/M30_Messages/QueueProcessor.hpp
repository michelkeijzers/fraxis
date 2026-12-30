// @file QueueProcessor.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Queue.hpp"
#include <atomic>
#include <cstdint>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M30
{
    class QueueProcessor
    {
    public:
        QueueProcessor(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        QueueProcessor(
            const QueueProcessor&) = delete;
    
        QueueProcessor& operator=(
            const QueueProcessor&) = delete;
    
        QueueProcessor(
            QueueProcessor&&) = delete;
    
        QueueProcessor& operator=(
            QueueProcessor&&) = delete;

        virtual ~QueueProcessor() = default;

        void SetQueue(
            Queue& queue);

        Queue& GetQueue();

        M90::Assert::IAssert& GetAssert() const;

        M90::Log::ILog& GetLog() const;

        M90::String::IStringUtilities& GetStringUtilities() const;

        [[nodiscard]] bool SendMessage(const void* message);

        void SendMessageOrCountDrop(const void* message);

        [[nodiscard]] uint32_t GetDroppedMessageCount() const;

    private:
        M90::Assert::IAssert& _assert;

        M90::Log::ILog& _log;

        M90::String::IStringUtilities& _stringUtilities;

        Queue* _queue;

        std::atomic<uint32_t> _droppedMessageCount;
    };
}

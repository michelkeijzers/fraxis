// @file DiagnosticsQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../M90_Utilities/String/IStringUtilities.hpp"
#include <cstdint>
#include <string_view>
#include <chrono>

namespace M30::Diagnostics { class DiagnosticsQueue; }

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M00::Queues
{
    class DiagnosticsQueueWriter : public M30::QueueProcessor
    {
    public:
        explicit DiagnosticsQueueWriter(
            M30::Diagnostics::DiagnosticsQueue& diagnosticsQueue,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        DiagnosticsQueueWriter(
            const DiagnosticsQueueWriter&) = delete;
    
        DiagnosticsQueueWriter& operator=(
            const DiagnosticsQueueWriter&) = delete;
    
        DiagnosticsQueueWriter(
            DiagnosticsQueueWriter&&) = delete;
    
        DiagnosticsQueueWriter& operator=(
            DiagnosticsQueueWriter&&) = delete;

        ~DiagnosticsQueueWriter() override = default;
    
        void SendHeartBeat(
            M30::Types::ETaskId taskId, 
            std::chrono::microseconds timeStamp);

        void SendStackData(
            M30::Types::ETaskId taskId, 
            std::chrono::microseconds timeStamp,
            uint32_t freeBytes);
    
        void SendLogEntry(
            M30::Types::ETaskId taskId, 
            std::chrono::microseconds timeStamp,
            M30::Types::ELogLevel logLevel,
            std::string_view text);

        void SendMemoryData(
            M30::Types::ETaskId taskId,
            std::chrono::microseconds timeStamp,
            uint32_t heapFree,
            uint32_t heapMinFree,
            uint32_t largestFreeBlock);

        void SendQueueData(
            M30::Types::ETaskId taskId,
            std::chrono::microseconds timeStamp,
            std::string_view queueName,
            uint16_t filled,
            uint16_t capacity,
            uint32_t dropped);

        void SendApplicationData(
            M30::Types::ETaskId taskId,
            std::chrono::microseconds timeStamp,
            std::string_view appName,
            M30::Types::EApplicationState state,
            uint32_t timeInStateMs);

        void SendInfo(
            M30::Types::ETaskId taskId,
            std::chrono::microseconds timeStamp,
            std::string_view key,
            std::string_view value);

    private:
        M30::Diagnostics::DiagnosticsQueue& GetDiagnosticsQueue();

        M90::String::IStringUtilities& _stringUtilities;
    };
}

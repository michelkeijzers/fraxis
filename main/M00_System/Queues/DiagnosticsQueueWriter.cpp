// @file DiagnosticsQueueWriter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsQueueWriter.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"  
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/String/StringUtilities.hpp"
#include <cstring>

namespace
{
    void CopyBounded(
        M90::String::IStringUtilities& stringUtilities,
        std::string_view text,
        char* buffer,
        size_t bufferSize)
    {
        const size_t maxLength = bufferSize - 1u;
        stringUtilities.CopyToBuffer(
            text.substr(0, maxLength), buffer, bufferSize);
    }
}

namespace M00::Queues
{
    DiagnosticsQueueWriter::DiagnosticsQueueWriter(
        M30::Diagnostics::DiagnosticsQueue& diagnosticsQueue,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :
        M30::QueueProcessor(assert, log, stringUtilities),
        _stringUtilities(stringUtilities)
    {
        SetQueue(diagnosticsQueue);
    }

    M30::Diagnostics::DiagnosticsQueue& DiagnosticsQueueWriter::GetDiagnosticsQueue() 
    {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-static-cast-downcast)
        return static_cast<M30::Diagnostics::DiagnosticsQueue&>(GetQueue());  
    }

    void DiagnosticsQueueWriter::SendHeartBeat(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        Message message = {};
        message.type = Message::EType::HeartBeat;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.heartBeat.header.taskId = taskId;
        message.heartBeat.header.timeStamp = timeStamp;
        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        SendMessageOrCountDrop(&message);
    }

    void DiagnosticsQueueWriter::SendStackData(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp,
        uint32_t freeBytes)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        Message message = {};
        message.type = Message::EType::StackData;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.stackData.header.taskId = taskId;
        message.stackData.header.timeStamp = timeStamp;
        message.stackData.freeBytes = freeBytes;
        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        SendMessageOrCountDrop(&message);
    }

    void DiagnosticsQueueWriter::SendLogEntry(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp,
        M30::Types::ELogLevel logLevel,
        std::string_view text)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        Message message = {};
        message.type = Message::EType::LogEntry;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.logEntry.header.taskId = taskId;
        message.logEntry.header.timeStamp = timeStamp;
        message.logEntry.logLevel = logLevel;

        constexpr size_t MAX_TEXT_LENGTH =
            static_cast<size_t>(
                M30::Diagnostics::DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH) - 1;

        const std::string_view textToCopy = text.substr(0, MAX_TEXT_LENGTH);

        _stringUtilities.CopyToBuffer(
            textToCopy,
            message.logEntry.text.data(),
            M30::Diagnostics::DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH);

        message.logEntry.text[MAX_TEXT_LENGTH] = '\0';

        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        SendMessageOrCountDrop(&message);
    }

    void DiagnosticsQueueWriter::SendMemoryData(
        M30::Types::ETaskId taskId,
        std::chrono::microseconds timeStamp,
        uint32_t heapFree,
        uint32_t heapMinFree,
        uint32_t largestFreeBlock)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        Message message = {};
        message.type = Message::EType::MemoryData;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.memoryData.header.taskId = taskId;
        message.memoryData.header.timeStamp = timeStamp;
        message.memoryData.heapFree = heapFree;
        message.memoryData.heapMinFree = heapMinFree;
        message.memoryData.largestFreeBlock = largestFreeBlock;
        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        SendMessageOrCountDrop(&message);
    }

    void DiagnosticsQueueWriter::SendQueueData(
        M30::Types::ETaskId taskId,
        std::chrono::microseconds timeStamp,
        std::string_view queueName,
        uint16_t filled,
        uint16_t capacity,
        uint32_t dropped)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        Message message = {};
        message.type = Message::EType::QueueData;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.queueData.header.taskId = taskId;
        message.queueData.header.timeStamp = timeStamp;
        message.queueData.filled = filled;
        message.queueData.capacity = capacity;
        message.queueData.dropped = dropped;
        CopyBounded(
            _stringUtilities,
            queueName,
            message.queueData.queueName.data(),
            message.queueData.queueName.size());
        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        SendMessageOrCountDrop(&message);
    }

    void DiagnosticsQueueWriter::SendApplicationData(
        M30::Types::ETaskId taskId,
        std::chrono::microseconds timeStamp,
        std::string_view appName,
        M30::Types::EApplicationState state,
        uint32_t timeInStateMs)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        Message message = {};
        message.type = Message::EType::ApplicationData;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.applicationData.header.taskId = taskId;
        message.applicationData.header.timeStamp = timeStamp;
        CopyBounded(
            _stringUtilities,
            appName,
            message.applicationData.appName.data(),
            message.applicationData.appName.size());
        message.applicationData.timeInStateMs = timeInStateMs;
        message.applicationData.state = state;
        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        SendMessageOrCountDrop(&message);
    }

    void DiagnosticsQueueWriter::SendInfo(
        M30::Types::ETaskId taskId,
        std::chrono::microseconds timeStamp,
        std::string_view key,
        std::string_view value)
    {
        constexpr size_t MAX_KEY_CHARACTERS =
            static_cast<size_t>(
                M30::Diagnostics::DiagnosticsQueue::MAX_INFO_KEY_LENGTH) - 1u;
        constexpr size_t MAX_VALUE_CHARACTERS =
            static_cast<size_t>(
                M30::Diagnostics::DiagnosticsQueue::MAX_INFO_VALUE_LENGTH) - 1u;
        if (key.size() > MAX_KEY_CHARACTERS)
        {
            GetAssert().Fail(
                taskId, "Info key too long (max 15)");
            return;
        }
        if (value.size() > MAX_VALUE_CHARACTERS)
        {
            GetAssert().Fail(
                taskId, "Info value too long (max 64)");
            return;
        }

        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        Message message = {};
        message.type = Message::EType::Info;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.info.header.taskId = taskId;
        message.info.header.timeStamp = timeStamp;
        CopyBounded(
            _stringUtilities,
            key,
            message.info.key.data(),
            message.info.key.size());
        CopyBounded(
            _stringUtilities,
            value,
            message.info.value.data(),
            message.info.value.size());
        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        SendMessageOrCountDrop(&message);
    }
}

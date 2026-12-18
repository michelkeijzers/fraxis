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
        M30::Diagnostics::DiagnosticsQueue::Message message = {};
        message.type = M30::Diagnostics::DiagnosticsQueue::Message::EType::HeartBeat;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.heartBeat.header.taskId = taskId;
        message.heartBeat.header.timeStamp = timeStamp;
        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        GetDiagnosticsQueue().GetRtosQueue().Send(&message, 0);
    }

    void DiagnosticsQueueWriter::SendTaskData(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp,
        uint32_t stackSize)
    {
        M30::Diagnostics::DiagnosticsQueue::Message message = {};
        message.type = M30::Diagnostics::DiagnosticsQueue::Message::EType::TaskData;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.taskData.header.taskId = taskId;
        message.taskData.header.timeStamp = timeStamp;
        message.taskData.stackSize = stackSize;
        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        GetDiagnosticsQueue().GetRtosQueue().Send(&message, 0);
    }

    void DiagnosticsQueueWriter::SendLogEntry(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp,
        M30::Types::ELogLevel logLevel,
        std::string_view text)
    {
        M30::Diagnostics::DiagnosticsQueue::Message message = {};
        message.type = M30::Diagnostics::DiagnosticsQueue::Message::EType::LogEntry;
        // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
        message.logEntry.header.taskId = taskId;
        message.logEntry.header.timeStamp = timeStamp;
        message.logEntry.logLevel = logLevel;

        GetAssert().IsTrue(
            M30::Types::ETaskId::System,
            text.length() < M30::Diagnostics::DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH, 
            "Log text too long");

        _stringUtilities.CopyToBuffer(
            std::string_view { text },
            message.logEntry.text.data(),
            static_cast<size_t>(M30::Diagnostics::DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH));

        message.logEntry.text[M30::Diagnostics::DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH - 1] = 
            '\0';

        // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        GetDiagnosticsQueue().GetRtosQueue().Send(&message, 0);
    }
}

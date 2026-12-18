// @file DiagnosticsQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsQueueReader.hpp"
#include "../DiagnosticsManager.hpp"
#include "../WatchDog.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"

namespace M00::Queues
{
    DiagnosticsQueueReader::DiagnosticsQueueReader(
        M30::Diagnostics::DiagnosticsQueue& diagnosticsQueue, 
        WatchDog& watchDog, 
        DiagnosticsManager& diagnosticsManager,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    : 
        M30::QueueProcessor(assert, log, stringUtilities),
        _watchDog(watchDog), 
        _diagnosticsManager(diagnosticsManager)
    {
        SetQueue(diagnosticsQueue);
    }

    M30::Diagnostics::DiagnosticsQueue& DiagnosticsQueueReader::GetDiagnosticsQueue()
    {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-static-cast-downcast)
        return static_cast<M30::Diagnostics::DiagnosticsQueue&>(GetQueue());
    }

    bool DiagnosticsQueueReader::HandleMessage() 
    {
        bool handled = false;

        if (M30::Diagnostics::DiagnosticsQueue::Message message{}; 
            GetDiagnosticsQueue().GetRtosQueue().Receive(&message, 0))
        {
            switch (message.type)
            {
                // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
                case M30::Diagnostics::DiagnosticsQueue::Message::EType::HeartBeat:
                    _watchDog.OnHeartBeat(
                        message.heartBeat.header.taskId,
                        message.heartBeat.header.timeStamp);
                    break;

                case M30::Diagnostics::DiagnosticsQueue::Message::EType::TaskData:
                    _diagnosticsManager.OnTaskData(
                        message.taskData.header.taskId, 
                        message.taskData.header.timeStamp, 
                        message.taskData.stackSize);
                    break;

                case M30::Diagnostics::DiagnosticsQueue::Message::EType::LogEntry:
                    _diagnosticsManager.OnLogEntry(
                        message.logEntry.header.taskId, 
                        message.logEntry.header.timeStamp,
                        message.logEntry.logLevel, 
                        message.logEntry.text.data());
                    break;

                default:
                    GetAssert().Fail(M30::Types::ETaskId::DiagnosticsTask, "Unknown message type");
                    break;
                // NOLINTEND(cppcoreguidelines-pro-type-union-access)
            }
            handled = true;
        }
        return handled;
    }
}

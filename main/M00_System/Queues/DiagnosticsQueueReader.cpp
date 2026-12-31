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
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        bool handled = false;

        if (Message message{};
            GetDiagnosticsQueue().GetRtosQueue().Receive(&message, 0))
        {
            switch (message.type)
            {
                // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
                case Message::EType::HeartBeat:
                    _watchDog.OnHeartBeat(
                        message.heartBeat.header.taskId,
                        message.heartBeat.header.timeStamp);
                    break;

                case Message::EType::StackData:
                    _diagnosticsManager.OnStackData(
                        message.stackData.header.taskId,
                        message.stackData.header.timeStamp,
                        message.stackData.freeBytes);
                    break;

                case Message::EType::LogEntry:
                    _diagnosticsManager.OnLogEntry(
                        message.logEntry.header.taskId, 
                        message.logEntry.header.timeStamp,
                        message.logEntry.logLevel, 
                        message.logEntry.text.data());
                    break;

                case Message::EType::MemoryData:
                    _diagnosticsManager.OnMemoryData(
                        message.memoryData.header.taskId,
                        message.memoryData.header.timeStamp,
                        message.memoryData.heapFree,
                        message.memoryData.heapMinFree,
                        message.memoryData.largestFreeBlock);
                    break;

                case Message::EType::QueueData:
                    _diagnosticsManager.OnQueueData(
                        message.queueData.header.taskId,
                        message.queueData.header.timeStamp,
                        message.queueData.queueName.data(),
                        message.queueData.filled,
                        message.queueData.capacity,
                        message.queueData.dropped);
                    break;

                case Message::EType::ApplicationData:
                    _diagnosticsManager.OnApplicationData(
                        message.applicationData.header.taskId,
                        message.applicationData.header.timeStamp,
                        message.applicationData.appName.data(),
                        message.applicationData.state,
                        message.applicationData.timeInStateMs);
                    break;

                case Message::EType::Info:
                    _diagnosticsManager.OnInfo(
                        message.info.header.taskId,
                        message.info.header.timeStamp,
                        message.info.key.data(),
                        message.info.value.data());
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

// @file DiagnosticsContext.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsContext.hpp"
#include "../../M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "../../M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../M00_System/Tasks/DiagnosticsTask.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

namespace M10::Diagnostics
{
    DiagnosticsContext::DiagnosticsContext()
    :
        _task(nullptr), 
        _queue(nullptr), 
        _rtosQueue(nullptr),
        _queueReader(nullptr), 
        _queueWriter(nullptr),
        _diagnosticsManager(nullptr), 
        _watchDog(nullptr)
    {
        // No functionality required.
    }

    DiagnosticsContext::~DiagnosticsContext() = default;

    void DiagnosticsContext::Initialize()
    {
        // No functionality required.
    }

    DiagnosticsTask& DiagnosticsContext::GetTask()
    {
        return *_task; 
    }

    void DiagnosticsContext::SetTask(std::unique_ptr<DiagnosticsTask> task)
    {
        _task = std::move(task);
    }

    M30::Diagnostics::DiagnosticsQueue& DiagnosticsContext::GetQueue()
    {
        return *_queue;
    }

    void DiagnosticsContext::SetQueue(
        std::unique_ptr<M30::Diagnostics::DiagnosticsQueue> queue)
    {
        _queue = std::move(queue);
    }

    void DiagnosticsContext::SetRtosQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue)
    {
        _rtosQueue = std::move(queue);
    }

    DiagnosticsQueueReader& DiagnosticsContext::GetQueueReader()
    {
        return *_queueReader;
    }

    void DiagnosticsContext::SetQueueReader(
        std::unique_ptr<DiagnosticsQueueReader> queueReader)
    {
        _queueReader = std::move(queueReader);
    }

    DiagnosticsQueueWriter& DiagnosticsContext::GetQueueWriter()
    {
        return *_queueWriter;
    }

    void DiagnosticsContext::SetQueueWriter(
        std::unique_ptr<DiagnosticsQueueWriter> queueWriter)
    {
        _queueWriter = std::move(queueWriter);
    }

    DiagnosticsManager& DiagnosticsContext::GetDiagnosticsManager()
    {
        return *_diagnosticsManager;
    }

    void DiagnosticsContext::SetDiagnosticsManager(
        std::unique_ptr<DiagnosticsManager> diagnosticsManager)
    {
        _diagnosticsManager = std::move(diagnosticsManager);
    }

    WatchDog& DiagnosticsContext::GetWatchDog() 
    {
        return *_watchDog; 
    }

    void DiagnosticsContext::SetWatchDog(std::unique_ptr<WatchDog> watchDog)
    {
        _watchDog = std::move(watchDog);
    }
} // namespace M10::Diagnostics

// @file DiagnosticsContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

namespace M81::RtosQueue
{
    class RtosQueue;
}
#include <memory>

namespace M00
{
class DiagnosticsManager;
class WatchDog;
}
namespace M00::Queues
{
class DiagnosticsQueueReader;
class DiagnosticsQueueWriter;
}
namespace M00::Tasks
{
class DiagnosticsTask;
}
namespace M30::Diagnostics
{
class DiagnosticsQueue;
}

namespace M10::Diagnostics
{
using M00::DiagnosticsManager;
using M00::WatchDog;
using M00::Queues::DiagnosticsQueueReader;
using M00::Queues::DiagnosticsQueueWriter;
using M00::Tasks::DiagnosticsTask;

    class DiagnosticsContext
    {
    public:
        DiagnosticsContext();

        ~DiagnosticsContext();

        void Initialize();

        DiagnosticsTask& GetTask();

        void SetTask(std::unique_ptr<DiagnosticsTask> task);

        // Messages

        M30::Diagnostics::DiagnosticsQueue& GetQueue();

        void
        SetQueue(std::unique_ptr<M30::Diagnostics::DiagnosticsQueue> queue);

        void SetRtosQueue(std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

        DiagnosticsQueueReader& GetQueueReader();

        void SetQueueReader(std::unique_ptr<DiagnosticsQueueReader> queueReader);

        DiagnosticsQueueWriter& GetQueueWriter();

        void SetQueueWriter(std::unique_ptr<DiagnosticsQueueWriter> queueWriter);

        // Diagnostics Specific

        DiagnosticsManager& GetDiagnosticsManager();

        void SetDiagnosticsManager(
            std::unique_ptr<DiagnosticsManager> diagnosticsManager);
                
        WatchDog& GetWatchDog();

        void SetWatchDog(std::unique_ptr<WatchDog> watchDog);

    private:
        // Task

        std::unique_ptr<DiagnosticsTask> _task;

        // Messages

        std::unique_ptr<M30::Diagnostics::DiagnosticsQueue> _queue;

        std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosQueue;

        std::unique_ptr<DiagnosticsQueueReader> _queueReader;

        std::unique_ptr<DiagnosticsQueueWriter> _queueWriter;

        // Diagnostics Specific

        std::unique_ptr<DiagnosticsManager> _diagnosticsManager;

        std::unique_ptr<WatchDog> _watchDog;
    };
} // namespace M10::Diagnostics

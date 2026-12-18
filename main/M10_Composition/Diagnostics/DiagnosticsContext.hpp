#pragma once

namespace M81::RtosQueue
{
    class RtosQueue;
}
#include <memory>

class DiagnosticsTask;
namespace M30::Diagnostics
{
    class DiagnosticsQueue;
}
class DiagnosticsQueueReader;
class DiagnosticsQueueWriter;
class DiagnosticsManager;
class WatchDog;

namespace M10::Diagnostics
{
    class DiagnosticsContext
    {
      public:
        DiagnosticsContext();

        ~DiagnosticsContext();

        void Initialize();

        DiagnosticsTask &GetTask();

        void SetTask(std::unique_ptr<DiagnosticsTask> task);

        M30::Diagnostics::DiagnosticsQueue &GetQueue();

        void
        SetQueue(std::unique_ptr<M30::Diagnostics::DiagnosticsQueue> queue);

        void SetRtosQueue(std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

        DiagnosticsQueueReader &GetQueueReader();

        void SetQueueReader(std::unique_ptr<DiagnosticsQueueReader> queueReader);

        DiagnosticsQueueWriter &GetQueueWriter();

        void SetQueueWriter(std::unique_ptr<DiagnosticsQueueWriter> queueWriter);

        DiagnosticsManager &GetDiagnosticsManager();

        void SetDiagnosticsManager(
            std::unique_ptr<DiagnosticsManager> diagnosticsManager);

        WatchDog &GetWatchDog();

        void SetWatchDog(std::unique_ptr<WatchDog> watchDog);

      private:
        std::unique_ptr<DiagnosticsTask> _task;

        std::unique_ptr<M30::Diagnostics::DiagnosticsQueue> _queue;

        std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosQueue;

        std::unique_ptr<DiagnosticsQueueReader> _queueReader;

        std::unique_ptr<DiagnosticsQueueWriter> _queueWriter;

        std::unique_ptr<DiagnosticsManager> _diagnosticsManager;

        std::unique_ptr<WatchDog> _watchDog;
    };
} // namespace M10::Diagnostics

#pragma once

namespace M10::Diagnostics
{
    class DiagnosticsContext;
}
class WatchDog;
namespace M30::Diagnostics
{
    class DiagnosticsQueue;
}

namespace M81::RtosService
{
    class IRtosService;
}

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

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M10::Diagnostics
{
    class DiagnosticsTaskBuilder
    {
      public:
        DiagnosticsTaskBuilder() = default;

        void Build(
            M81::RtosService::IRtosService &rtosService,
            DiagnosticsContext &context, WatchDog &watchDog,
            M90::Assert::IAssert &assert, M90::Log::ILog &log,
            M90::String::IStringUtilities &stringUtilities,
            M90::Time::ITimeUtilities &timeUtilities);

      private:
        void CreateTask(
            DiagnosticsContext &context,
            M81::RtosService::IRtosService &rtosService,
            M90::Assert::IAssert &assert, M90::Log::ILog &log);
    };
} // namespace M10::Diagnostics

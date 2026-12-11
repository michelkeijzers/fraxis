#pragma once

class PassiveBuzzerContext;
class WatchDog;
class DiagnosticsManager;
class PassiveBuzzerQueue;

namespace M81::Rtos
{
    class IRtos;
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

class PassiveBuzzerTaskBuilder
{
public:
    PassiveBuzzerTaskBuilder() = default;

    void Build(
        M81::Rtos::IRtos& rtos,
        PassiveBuzzerContext& context,
        WatchDog& watchDog,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities);

private:
    void CreateTask(
        PassiveBuzzerContext& context,
        M81::Rtos::IRtos& rtos,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);
};

#pragma once

class LedStripsContext;
class WatchDog;
class DiagnosticsManager;
class LedStripsQueue;

namespace M40::LedStrips
{
    class LedStripsQueueReader;
}

namespace M60::Ws28xx
{
    class Ws28xxTaskDeviceDriversDelegate;
}

namespace M80::Rmt
{
    class IRmt;
}

namespace M81::Rtos
{
    class IRtos;
}

namespace M90::Algorithm
{
    class IAlgorithm;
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

class LedStripsTaskBuilder
{
public:
    LedStripsTaskBuilder() = default;

    void Build(
        M81::Rtos::IRtos& rtos,
        M80::Rmt::IRmt& rmt,
        LedStripsContext& context,
        WatchDog& watchDog,
        M90::Algorithm::IAlgorithm& algorithm,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities);

private:
    void CreateTask(
        LedStripsContext& context,
        M81::Rtos::IRtos& rtos,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);
};

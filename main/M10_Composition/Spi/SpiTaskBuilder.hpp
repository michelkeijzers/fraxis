#pragma once

class SpiContext;
class WatchDog;
class SpiInputQueue;
class SpiOutputQueue;

namespace M80::SpiService
{
    class ISpiService;
}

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

class SpiTaskBuilder
{
public:
    SpiTaskBuilder() = default;

    void Build(
        M81::Rtos::IRtos& rtos,
        SpiContext& context,
        WatchDog& watchDog,
        M80::SpiService::ISpiService& spiService,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities);

private:
    void CreateTask(
        SpiContext& context,
        M81::Rtos::IRtos& rtos,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);
};

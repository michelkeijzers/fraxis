#pragma once

class ApplicationsContext;
class WatchDog;

class I2cInputQueue;
class I2cOutputQueue;
class LedStripsQueue;
class PassiveBuzzerQueue;
class SevenSegmentsDisplaysQueue;
class SpiInputQueue;
class SpiOutputQueue;

namespace M80::NvsService
{
    class INvsService;
}

namespace M81::RtosService
{
    class IRtosService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Container
{
    class IContainerUtilities;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::Math
{
    class IMathUtilities;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

class ApplicationsTaskBuilder
{
public:
    ApplicationsTaskBuilder() = default;

    void Build(
        ApplicationsContext& applicationsContext,
        I2cInputQueue& i2cInputQueue,
        I2cOutputQueue& i2cOutputQueue,
        LedStripsQueue& ledStripsQueue,
        PassiveBuzzerQueue& passiveBuzzerQueue,
        SevenSegmentsDisplaysQueue& sevenSegmentsDisplaysQueue,
        SpiInputQueue& spiInputQueue,
        SpiOutputQueue& spiOutputQueue,
        M81::RtosService::IRtosService& rtosService,
        M80::NvsService::INvsService& nvsService,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Log::ILog& log,
        M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities);
};

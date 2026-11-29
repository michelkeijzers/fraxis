    #pragma once

    #include <memory>

    class WatchDog;
    class Context;

    class DiagnosticsQueue;
    class PassiveBuzzerQueue;
    class I2cOutputQueue;
    class I2sOutputQueue;
    class SpiOutputQueue;

    class DiagnosticsQueueReader;

    class ApplicationsTask;
    class DiagnosticsTask;
    class I2cTask;
    class I2sTask;
    class LedStripsTask;
    class PassiveBuzzerTask;
    class SevenSegmentsDisplaysTask;
    class SpiTask;

    namespace M40::I2c
    {
        class I2cOutputQueueReader;
        class IoPins;
        class Lcd2004;
    } 

    namespace M40::I2s
    {
        class I2sOutputQueueReader;
    }

    namespace M40::LedStrips
    {
        class LedStripsQueueReader;
    }

    namespace M40::PassiveBuzzer
    {
        class PassiveBuzzerQueueReader;
        class PassiveBuzzer;
    }

    namespace M40::SevenSegmentsDisplays
    {
        class SevenSegmentsDisplaysQueueReader;
    }

    namespace M40::Spi
    {
        class SpiInputQueueWriter;
        class SpiOutputQueueReader;
    }

    namespace M50::I2c
    {
        class Mcp23017DeviceModel;
    }

    namespace M60::I2c
    {
        class Lcd2004DeviceDriver;
        class Mcp23017DeviceDriver;
        class I2cTaskDeviceDriversDelegate;
    }

    namespace M60::I2s
    {
        class I2sTaskDeviceDriversDelegate;
    }

    namespace M60::PassiveBuzzer
    {
        class PassiveBuzzerTaskDeviceDriversDelegate;
    }

    namespace M60::Spi
    {
        class SpiTaskDeviceDriversDelegate;
    }

    namespace M60::SevenSegmentsDisplays
    {
        class ITm1637DeviceDriver;
        class SevenSegmentsDisplaysTaskDeviceDriversDelegate;
    }

    namespace M60::Ws28xx
    {
        class IWs28xxDeviceDriver;
        class Ws28xxTaskDeviceDriversDelegate;
    }

    namespace M80::Random
    {
        class IRandom;
    }

    namespace M80::Uart
    {
        class IUart;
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

    namespace M90::String
    {
        class IStringUtilities;
    }

    namespace M90::Time
    {
        class ITimeUtilities;
    }

    namespace M50::I2c
    {
        class Mcp23017DeviceModel;
    }

    class TasksBuilder
    {
    public:
        explicit TasksBuilder(
            Context& context);

        TasksBuilder(
            const TasksBuilder&) = delete;

        TasksBuilder& operator=(
            const TasksBuilder&) = delete;

        TasksBuilder(
            TasksBuilder&&) = delete;

        TasksBuilder& operator=(
            TasksBuilder&&) = delete;

        virtual ~TasksBuilder() = default;

    void BuildTasksContext(
        WatchDog& watchDog,
        DiagnosticsQueueReader& diagnosticsQueueReader,
        M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
        M40::I2s::I2sOutputQueueReader& i2sOutputQueueReader,
        M40::LedStrips::LedStripsQueueReader& ledStripsQueueReader,
        M40::PassiveBuzzer::PassiveBuzzerQueueReader& passiveBuzzerQueueReader,
        M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& 
            sevenSegmentsDisplaysQueueReader,
        M40::Spi::SpiOutputQueueReader& spiOutputQueueReader,
        M60::I2c::I2cTaskDeviceDriversDelegate& i2cTaskDeviceDriversDelegate,
        M60::I2s::I2sTaskDeviceDriversDelegate& i2sTaskDeviceDriversDelegate,
        M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate&
            passiveBuzzerTaskDeviceDriversDelegate,
        M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate&
            sevenSegmentsDisplaysTaskDeviceDriversDelegate,
        M60::Spi::SpiTaskDeviceDriversDelegate& spiTaskDeviceDriversDelegate,
        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate& ws28xxTaskDeviceDriversDelegate,
        M80::Random::IRandom& random,
        M80::Uart::IUart& uart,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Log::ILog& log,
        M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities);

private:
    Context& _context;

    std::unique_ptr<ApplicationsTask> CreateApplicationsTask(
        M80::Random::IRandom& random,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Log::ILog& log,
        M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities);

    std::unique_ptr<DiagnosticsTask> CreateDiagnosticsTask(
        WatchDog& watchDog,
        DiagnosticsQueueReader& diagnosticsQueueReader,
        M80::Uart::IUart& uart,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);

    std::unique_ptr<I2cTask> CreateI2cTask(
        M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
        M60::I2c::I2cTaskDeviceDriversDelegate& i2cTaskDeviceDriversDelegate,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);

    std::unique_ptr<I2sTask> CreateI2sTask(
        M40::I2s::I2sOutputQueueReader& i2sOutputQueueReader,
        M60::I2s::I2sTaskDeviceDriversDelegate& i2sTaskDeviceDriversDelegate,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);

    std::unique_ptr<LedStripsTask> CreateLedStripsTask(
        M40::LedStrips::LedStripsQueueReader& ledStripsQueueReader,
        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate& ws28xxTaskDeviceDriversDelegate,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);

    std::unique_ptr<PassiveBuzzerTask> CreatePassiveBuzzerTask(
        M40::PassiveBuzzer::PassiveBuzzerQueueReader& passiveBuzzerQueueReader,
        M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate&
        passiveBuzzerTaskDeviceDriversDelegate,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);

    std::unique_ptr<SevenSegmentsDisplaysTask> CreateSevenSegmentsDisplaysTask(
        M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& 
            sevenSegmentsDisplaysQueueReader,
        M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate&
            sevenSegmentsDisplaysTaskDeviceDriversDelegate,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);

    std::unique_ptr<SpiTask> CreateSpiTask(
        M40::Spi::SpiOutputQueueReader& spiOutputQueueReader,
        M60::Spi::SpiTaskDeviceDriversDelegate& spiTaskDeviceDriversDelegate,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);
};

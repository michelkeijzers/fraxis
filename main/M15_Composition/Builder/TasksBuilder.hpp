    #pragma once

    #include <memory>

    class WatchDog;
    class Context;

    class DiagnosticsQueue;
    class SpiOutputQueue;

    class DiagnosticsQueueReader;

    class ApplicationsTask;
    class DiagnosticsTask;
    class I2sTask;
    class SevenSegmentsDisplaysTask;
    class SpiTask;

    namespace M40::I2s
    {
        class I2sOutputQueueReader;
    }

    namespace M40::Spi
    {
        class SpiInputQueueWriter;
        class SpiOutputQueueReader;
    }

    namespace M60::I2s
    {
        class I2sTaskDeviceDriversDelegate;
    }

    namespace M60::Spi
    {
        class SpiTaskDeviceDriversDelegate;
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
        M40::I2s::I2sOutputQueueReader& i2sOutputQueueReader,
        M40::Spi::SpiOutputQueueReader& spiOutputQueueReader,
        M60::I2s::I2sTaskDeviceDriversDelegate& i2sTaskDeviceDriversDelegate,
        M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate&
            sevenSegmentsDisplaysTaskDeviceDriversDelegate,
        M60::Spi::SpiTaskDeviceDriversDelegate& spiTaskDeviceDriversDelegate,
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

    std::unique_ptr<I2sTask> CreateI2sTask(
        M40::I2s::I2sOutputQueueReader& i2sOutputQueueReader,
        M60::I2s::I2sTaskDeviceDriversDelegate& i2sTaskDeviceDriversDelegate,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);

    std::unique_ptr<SpiTask> CreateSpiTask(
        M40::Spi::SpiOutputQueueReader& spiOutputQueueReader,
        M60::Spi::SpiTaskDeviceDriversDelegate& spiTaskDeviceDriversDelegate,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);
};

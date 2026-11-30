#pragma once

#include <memory>

// Forward declarations of domain models
class I2cInputQueue;
class I2cOutputQueue;
class I2sInputQueue;
class I2sOutputQueue;
class SpiInputQueue;
class SpiOutputQueue;
class LedStripsQueue;
class DiagnosticsQueue;
class DiagnosticsQueueWriter;
class PassiveBuzzerQueue;
class SevenSegmentsDisplaysQueue;
namespace M30::DateTime
{
    class DateTimeInputQueue;
    class DateTimeOutputQueue;
}

class QueuesContext
{
public:
    QueuesContext();

    QueuesContext(
        const QueuesContext&) = delete;

    QueuesContext& operator=(
        const QueuesContext&) = delete;

    QueuesContext(
        QueuesContext&&) = delete;

    QueuesContext& operator=(
        QueuesContext&&) = delete;

    ~QueuesContext();

    void Set(
        std::unique_ptr<I2cInputQueue> i2cInputQueue,
        std::unique_ptr<I2cOutputQueue> i2cOutputQueue,
        std::unique_ptr<I2sInputQueue> i2sInputQueue,
        std::unique_ptr<I2sOutputQueue> i2sOutputQueue,
        std::unique_ptr<SpiInputQueue> spiInputQueue,
        std::unique_ptr<SpiOutputQueue> spiOutputQueue,
        std::unique_ptr<LedStripsQueue> ledStripsQueue,
        std::unique_ptr<DiagnosticsQueue> diagnosticsQueue,
        std::unique_ptr<DiagnosticsQueueWriter> diagnosticsQueueWriter,
        std::unique_ptr<PassiveBuzzerQueue> passiveBuzzerQueue,
        std::unique_ptr<SevenSegmentsDisplaysQueue> sevenSegmentsDisplaysQueue,
        std::unique_ptr<M30::DateTime::DateTimeInputQueue> dateTimeInputQueue,
        std::unique_ptr<M30::DateTime::DateTimeOutputQueue> dateTimeOutputQueue);

    DiagnosticsQueue& GetDiagnosticsQueue();

    DiagnosticsQueueWriter& GetDiagnosticsQueueWriter();

    I2cInputQueue& GetI2cInputQueue();
    
    I2cOutputQueue& GetI2cOutputQueue();
    
    I2sInputQueue& GetI2sInputQueue();

    I2sOutputQueue& GetI2sOutputQueue();

    LedStripsQueue& GetLedStripsQueue();
    
    PassiveBuzzerQueue& GetPassiveBuzzerQueue();

    SevenSegmentsDisplaysQueue& GetSevenSegmentsDisplaysQueue();

    SpiInputQueue& GetSpiInputQueue();

    SpiOutputQueue& GetSpiOutputQueue();

    M30::DateTime::DateTimeInputQueue& GetDateTimeInputQueue();

    M30::DateTime::DateTimeOutputQueue& GetDateTimeOutputQueue();

private:
    std::unique_ptr<DiagnosticsQueue> _diagnosticsQueue;

    std::unique_ptr<DiagnosticsQueueWriter> _diagnosticsQueueWriter;

    std::unique_ptr<I2cInputQueue> _i2cInputQueue;
    
    std::unique_ptr<I2cOutputQueue> _i2cOutputQueue;

    std::unique_ptr<I2sInputQueue> _i2sInputQueue;
    
    std::unique_ptr<I2sOutputQueue> _i2sOutputQueue;

    std::unique_ptr<LedStripsQueue> _ledStripsQueue;

    std::unique_ptr<PassiveBuzzerQueue> _passiveBuzzerQueue;

    std::unique_ptr<SevenSegmentsDisplaysQueue> _sevenSegmentsDisplaysQueue;

    std::unique_ptr<SpiInputQueue> _spiInputQueue;

    std::unique_ptr<SpiOutputQueue> _spiOutputQueue;

    std::unique_ptr<M30::DateTime::DateTimeInputQueue> _dateTimeInputQueue;

    std::unique_ptr<M30::DateTime::DateTimeOutputQueue> _dateTimeOutputQueue;
};

#pragma once

#include <memory>

// Forward declarations of domain models
class I2cInputQueue;
class I2sInputQueue;
class I2sOutputQueue;
class SpiInputQueue;
class SpiOutputQueue;
class DiagnosticsQueue;
class DiagnosticsQueueWriter;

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
        std::unique_ptr<I2sInputQueue> i2sInputQueue,
        std::unique_ptr<I2sOutputQueue> i2sOutputQueue,
        std::unique_ptr<SpiInputQueue> spiInputQueue,
        std::unique_ptr<SpiOutputQueue> spiOutputQueue,
        std::unique_ptr<DiagnosticsQueue> diagnosticsQueue,
        std::unique_ptr<DiagnosticsQueueWriter> diagnosticsQueueWriter,

    DiagnosticsQueue& GetDiagnosticsQueue();

    DiagnosticsQueueWriter& GetDiagnosticsQueueWriter();

    I2sInputQueue& GetI2sInputQueue();

    I2sOutputQueue& GetI2sOutputQueue();

    SpiInputQueue& GetSpiInputQueue();

    SpiOutputQueue& GetSpiOutputQueue();

private:
    std::unique_ptr<DiagnosticsQueue> _diagnosticsQueue;

    std::unique_ptr<DiagnosticsQueueWriter> _diagnosticsQueueWriter;

    std::unique_ptr<I2sInputQueue> _i2sInputQueue;
    
    std::unique_ptr<I2sOutputQueue> _i2sOutputQueue;

    std::unique_ptr<SpiInputQueue> _spiInputQueue;

    std::unique_ptr<SpiOutputQueue> _spiOutputQueue;
};

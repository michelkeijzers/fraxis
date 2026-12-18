#pragma once

#include <memory>

// Forward declarations of domain models
namespace M30::I2c { class I2cInputQueue; }
class I2sInputQueue;
class I2sOutputQueue;
namespace M30::Spi { class SpiInputQueue; }
namespace M30::Spi { class SpiOutputQueue; }
namespace M30::Diagnostics { class DiagnosticsQueue; }
namespace M00::Queues { class DiagnosticsQueueWriter; }
using M00::Queues::DiagnosticsQueueWriter;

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
        std::unique_ptr<M30::Spi::SpiInputQueue> spiInputQueue,
        std::unique_ptr<M30::Spi::SpiOutputQueue> spiOutputQueue,
        std::unique_ptr<M30::Diagnostics::DiagnosticsQueue> diagnosticsQueue,
        std::unique_ptr<DiagnosticsQueueWriter> diagnosticsQueueWriter,

    M30::Diagnostics::DiagnosticsQueue& GetDiagnosticsQueue();

    DiagnosticsQueueWriter& GetDiagnosticsQueueWriter();

    I2sInputQueue& GetI2sInputQueue();

    I2sOutputQueue& GetI2sOutputQueue();

    M30::Spi::SpiInputQueue& GetSpiInputQueue();

    M30::Spi::SpiOutputQueue& GetSpiOutputQueue();

private:
    std::unique_ptr<M30::Diagnostics::DiagnosticsQueue> _diagnosticsQueue;

    std::unique_ptr<DiagnosticsQueueWriter> _diagnosticsQueueWriter;

    std::unique_ptr<I2sInputQueue> _i2sInputQueue;
    
    std::unique_ptr<I2sOutputQueue> _i2sOutputQueue;

    std::unique_ptr<M30::Spi::SpiInputQueue> _spiInputQueue;

    std::unique_ptr<M30::Spi::SpiOutputQueue> _spiOutputQueue;
};

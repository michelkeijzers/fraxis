#include "QueuesContext.hpp"
#include "../../M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../M30_Messages/I2s/I2sInputQueue.hpp"
#include "../../M30_Messages/I2s/I2sOutputQueue.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../M81_RtosServices/RtosTask/RtosTask.hpp"

QueuesContext::QueuesContext()
:
    _diagnosticsQueue(nullptr),
    _diagnosticsQueueWriter(nullptr),
    _i2sInputQueue(nullptr),
    _i2sOutputQueue(nullptr),
    _spiInputQueue(nullptr),
    _spiOutputQueue(nullptr)
{
    // No functionality required.
}

QueuesContext::~QueuesContext() = default;

void QueuesContext::Set( // NOSONAR S107: >= 7 parameters
    std::unique_ptr<I2sInputQueue> i2sInputQueue,
    std::unique_ptr<I2sOutputQueue> i2sOutputQueue,
    std::unique_ptr<M30::Spi::SpiInputQueue> spiInputQueue,
    std::unique_ptr<M30::Spi::SpiOutputQueue> spiOutputQueue,
    std::unique_ptr<M30::Diagnostics::DiagnosticsQueue> diagnosticsQueue,
    std::unique_ptr<DiagnosticsQueueWriter> diagnosticsQueueWriter)
{
    _i2sInputQueue = std::move(i2sInputQueue);
    _i2sOutputQueue = std::move(i2sOutputQueue);
    _spiInputQueue = std::move(spiInputQueue);
    _spiOutputQueue = std::move(spiOutputQueue);
    _diagnosticsQueue = std::move(diagnosticsQueue);
    _diagnosticsQueueWriter = std::move(diagnosticsQueueWriter);
}

I2sInputQueue& QueuesContext::GetI2sInputQueue()
{
    return *_i2sInputQueue;
}

I2sOutputQueue& QueuesContext::GetI2sOutputQueue()
{
    return *_i2sOutputQueue;
}

M30::Spi::SpiInputQueue& QueuesContext::GetSpiInputQueue()
{
    return *_spiInputQueue; 
}

M30::Spi::SpiOutputQueue& QueuesContext::GetSpiOutputQueue() 
{
    return *_spiOutputQueue; 
}

M30::Diagnostics::DiagnosticsQueue& QueuesContext::GetDiagnosticsQueue() 
{
    return *_diagnosticsQueue; 
}

DiagnosticsQueueWriter& QueuesContext::GetDiagnosticsQueueWriter() 
{
    return *_diagnosticsQueueWriter; 
}

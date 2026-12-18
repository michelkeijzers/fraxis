#include "DomainModelsQueueProcessorsContext.hpp"

void DomainModelsQueueProcessorsContext::Set(
    std::unique_ptr< DiagnosticsQueueReader> diagnosticsQueueReader,
    std::unique_ptr<M40::I2s::I2sInputQueueWriter> i2sInputQueueWriter,
    std::unique_ptr<M40::I2s::I2sOutputQueueReader> i2sOutputQueueReader,
    std::unique_ptr<M40::SpiService::SpiInputQueueWriter> spiInputQueueWriter,
    std::unique_ptr<M40::SpiService::SpiOutputQueueReader> spiOutputQueueReader)
{
    _diagnosticsQueueReader = std::move(diagnosticsQueueReader);
    _i2sInputQueueWriter = std::move(i2sInputQueueWriter);
    _i2sOutputQueueReader = std::move(i2sOutputQueueReader);
    _spiInputQueueWriter = std::move(spiInputQueueWriter);
    _spiOutputQueueReader = std::move(spiOutputQueueReader);
}

DiagnosticsQueueReader& DomainModelsQueueProcessorsContext::GetDiagnosticsQueueReader()
{
    return *_diagnosticsQueueReader;
}

M40::I2s::I2sInputQueueWriter& DomainModelsQueueProcessorsContext::GetI2sInputQueueWriter()
{
    return *_i2sInputQueueWriter;
}

M40::I2s::I2sOutputQueueReader& DomainModelsQueueProcessorsContext::GetI2sOutputQueueReader()
{
    return *_i2sOutputQueueReader;
}

M40::SpiService::SpiInputQueueWriter& DomainModelsQueueProcessorsContext::GetSpiInputQueueWriter()
{
    return *_spiInputQueueWriter;
}

M40::SpiService::SpiOutputQueueReader& DomainModelsQueueProcessorsContext::GetSpiOutputQueueReader()
{
    return *_spiOutputQueueReader;
}

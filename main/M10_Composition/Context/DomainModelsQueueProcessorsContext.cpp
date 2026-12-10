#include "DomainModelsQueueProcessorsContext.hpp"

void DomainModelsQueueProcessorsContext::Set(
    std::unique_ptr< DiagnosticsQueueReader> diagnosticsQueueReader,
    std::unique_ptr<M40::I2c::I2cInputQueueWriter> i2cInputQueueWriter,
    std::unique_ptr<M40::I2c::I2cOutputQueueReader> i2cOutputQueueReader,
    std::unique_ptr<M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader>
        sevenSegmentsDisplaysQueueReader,
    std::unique_ptr<M40::Spi::SpiInputQueueWriter> spiInputQueueWriter,
    std::unique_ptr<M40::Spi::SpiOutputQueueReader> spiOutputQueueReader)
{
    _diagnosticsQueueReader = std::move(diagnosticsQueueReader);
    _i2cInputQueueWriter = std::move(i2cInputQueueWriter);
    _i2cOutputQueueReader = std::move(i2cOutputQueueReader);
    _sevenSegmentsDisplaysQueueReader = std::move(sevenSegmentsDisplaysQueueReader);
    _spiInputQueueWriter = std::move(spiInputQueueWriter);
    _spiOutputQueueReader = std::move(spiOutputQueueReader);
}

DiagnosticsQueueReader& DomainModelsQueueProcessorsContext::GetDiagnosticsQueueReader()
{
    return *_diagnosticsQueueReader;
}

M40::I2c::I2cInputQueueWriter& DomainModelsQueueProcessorsContext::GetI2cInputQueueWriter()
{
    return *_i2cInputQueueWriter;
}

M40::I2c::I2cOutputQueueReader& DomainModelsQueueProcessorsContext::GetI2cOutputQueueReader()
{
    return *_i2cOutputQueueReader;
}

M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& 
    DomainModelsQueueProcessorsContext::GetSevenSegmentsDisplaysQueueReader()
{
    return *_sevenSegmentsDisplaysQueueReader;
}

M40::Spi::SpiInputQueueWriter& DomainModelsQueueProcessorsContext::GetSpiInputQueueWriter()
{
    return *_spiInputQueueWriter;
}

M40::Spi::SpiOutputQueueReader& DomainModelsQueueProcessorsContext::GetSpiOutputQueueReader()
{
    return *_spiOutputQueueReader;
}

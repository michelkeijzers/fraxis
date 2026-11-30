#include "DomainModelsQueueProcessorsContext.hpp"

void DomainModelsQueueProcessorsContext::Set(
    std::unique_ptr< DiagnosticsQueueReader> diagnosticsQueueReader,
    std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzerQueueReader> passiveBuzzerQueueReader,
    std::unique_ptr<M40::I2c::I2cInputQueueWriter> i2cInputQueueWriter,
    std::unique_ptr<M40::I2c::I2cOutputQueueReader> i2cOutputQueueReader,
    std::unique_ptr<M40::I2s::I2sInputQueueWriter> i2sInputQueueWriter,
    std::unique_ptr<M40::I2s::I2sOutputQueueReader> i2sOutputQueueReader,
    std::unique_ptr<M40::LedStrips::LedStripsQueueReader> ledStripsQueueReader,
    std::unique_ptr<M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader>
        sevenSegmentsDisplaysQueueReader,
    std::unique_ptr<M40::Spi::SpiInputQueueWriter> spiInputQueueWriter,
    std::unique_ptr<M40::Spi::SpiOutputQueueReader> spiOutputQueueReader,
    std::unique_ptr<M40::I2c::DateTime::DateTimeInputQueueWriter> dateTimeInputQueueWriter,
    std::unique_ptr<M40::I2c::DateTime::DateTimeOutputQueueReader> dateTimeOutputQueueReader)
{
    _diagnosticsQueueReader = std::move(diagnosticsQueueReader);
    _passiveBuzzerQueueReader = std::move(passiveBuzzerQueueReader);
    _i2cInputQueueWriter = std::move(i2cInputQueueWriter);
    _i2cOutputQueueReader = std::move(i2cOutputQueueReader);
    _i2sInputQueueWriter = std::move(i2sInputQueueWriter);
    _i2sOutputQueueReader = std::move(i2sOutputQueueReader);
    _ledStripsQueueReader = std::move(ledStripsQueueReader);
    _sevenSegmentsDisplaysQueueReader = std::move(sevenSegmentsDisplaysQueueReader);
    _spiInputQueueWriter = std::move(spiInputQueueWriter);
    _spiOutputQueueReader = std::move(spiOutputQueueReader);
    _dateTimeInputQueueWriter = std::move(dateTimeInputQueueWriter);
    _dateTimeOutputQueueReader = std::move(dateTimeOutputQueueReader);
}

DiagnosticsQueueReader& DomainModelsQueueProcessorsContext::GetDiagnosticsQueueReader()
{
    return *_diagnosticsQueueReader;
}

M40::PassiveBuzzer::PassiveBuzzerQueueReader& 
    DomainModelsQueueProcessorsContext::GetPassiveBuzzerQueueReader()
{
    return *_passiveBuzzerQueueReader;
}

M40::I2c::I2cInputQueueWriter& DomainModelsQueueProcessorsContext::GetI2cInputQueueWriter()
{
    return *_i2cInputQueueWriter;
}

M40::I2c::I2cOutputQueueReader& DomainModelsQueueProcessorsContext::GetI2cOutputQueueReader()
{
    return *_i2cOutputQueueReader;
}

M40::I2s::I2sInputQueueWriter& DomainModelsQueueProcessorsContext::GetI2sInputQueueWriter()
{
    return *_i2sInputQueueWriter;
}

M40::I2s::I2sOutputQueueReader& DomainModelsQueueProcessorsContext::GetI2sOutputQueueReader()
{
    return *_i2sOutputQueueReader;
}

M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& 
    DomainModelsQueueProcessorsContext::GetSevenSegmentsDisplaysQueueReader()
{
    return *_sevenSegmentsDisplaysQueueReader;
}

M40::LedStrips::LedStripsQueueReader& DomainModelsQueueProcessorsContext::GetLedStripsQueueReader()
{
    return *_ledStripsQueueReader;
}

M40::Spi::SpiInputQueueWriter& DomainModelsQueueProcessorsContext::GetSpiInputQueueWriter()
{
    return *_spiInputQueueWriter;
}

M40::Spi::SpiOutputQueueReader& DomainModelsQueueProcessorsContext::GetSpiOutputQueueReader()
{
    return *_spiOutputQueueReader;
}

M40::I2c::DateTime::DateTimeInputQueueWriter& 
    DomainModelsQueueProcessorsContext::GetDateTimeInputQueueWriter()
{
    return *_dateTimeInputQueueWriter;
}

M40::I2c::DateTime::DateTimeOutputQueueReader& 
    DomainModelsQueueProcessorsContext::GetDateTimeOutputQueueReader()
{
    return *_dateTimeOutputQueueReader;
}

#pragma once

#include "../../M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReader.hpp"
#include "../../M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../../M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../../M40_DomainModels/I2s/I2sInputQueueWriter.hpp"
#include "../../M40_DomainModels/I2s/I2sOutputQueueReader.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsQueueReader.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.hpp"
#include "../../M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../M40_DomainModels/I2c/DateTime/DateTimeInputQueueWriter.hpp"
#include "../../M40_DomainModels/I2c/DateTime/DateTimeOutputQueueReader.hpp"
#include <memory>

class DomainModelsQueueProcessorsContext
{
public:
    DomainModelsQueueProcessorsContext() = default;

    DomainModelsQueueProcessorsContext(
        const DomainModelsQueueProcessorsContext&) = delete;
    
    DomainModelsQueueProcessorsContext& operator=(
        const DomainModelsQueueProcessorsContext&) = delete;
    
    DomainModelsQueueProcessorsContext(
        DomainModelsQueueProcessorsContext&&) = default;

    DomainModelsQueueProcessorsContext& operator=(
        DomainModelsQueueProcessorsContext&&) = default;

    ~DomainModelsQueueProcessorsContext() = default;

    void Set(
        std::unique_ptr<DiagnosticsQueueReader> diagnosticsQueueReader,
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
        std::unique_ptr<M40::I2c::DateTime::DateTimeOutputQueueReader> dateTimeOutputQueueReader);

    DiagnosticsQueueReader& GetDiagnosticsQueueReader();

    M40::PassiveBuzzer::PassiveBuzzerQueueReader& GetPassiveBuzzerQueueReader();

    M40::I2c::I2cInputQueueWriter& GetI2cInputQueueWriter();

    M40::I2c::I2cOutputQueueReader& GetI2cOutputQueueReader();

    M40::I2s::I2sInputQueueWriter& GetI2sInputQueueWriter();

    M40::I2s::I2sOutputQueueReader& GetI2sOutputQueueReader();

    M40::LedStrips::LedStripsQueueReader& GetLedStripsQueueReader();

    M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& 
        GetSevenSegmentsDisplaysQueueReader();

    M40::Spi::SpiInputQueueWriter& GetSpiInputQueueWriter();

    M40::Spi::SpiOutputQueueReader& GetSpiOutputQueueReader();

    M40::I2c::DateTime::DateTimeInputQueueWriter& GetDateTimeInputQueueWriter();

    M40::I2c::DateTime::DateTimeOutputQueueReader& GetDateTimeOutputQueueReader();

private:
    std::unique_ptr< DiagnosticsQueueReader> _diagnosticsQueueReader = nullptr;

    std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzerQueueReader> 
        _passiveBuzzerQueueReader = nullptr;

    std::unique_ptr<M40::I2c::I2cOutputQueueReader> _i2cOutputQueueReader = nullptr;

    std::unique_ptr<M40::I2c::I2cInputQueueWriter> _i2cInputQueueWriter = nullptr;

    std::unique_ptr<M40::I2s::I2sOutputQueueReader> _i2sOutputQueueReader = nullptr;

    std::unique_ptr<M40::I2s::I2sInputQueueWriter> _i2sInputQueueWriter = nullptr;

    std::unique_ptr<M40::LedStrips::LedStripsQueueReader> _ledStripsQueueReader = nullptr;

    std::unique_ptr<M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader> 
        _sevenSegmentsDisplaysQueueReader = nullptr;

    std::unique_ptr<M40::Spi::SpiInputQueueWriter> _spiInputQueueWriter = nullptr;

    std::unique_ptr<M40::Spi::SpiOutputQueueReader> _spiOutputQueueReader = nullptr;

    std::unique_ptr<M40::I2c::DateTime::DateTimeInputQueueWriter> 
        _dateTimeInputQueueWriter = nullptr;

    std::unique_ptr<M40::I2c::DateTime::DateTimeOutputQueueReader> 
        _dateTimeOutputQueueReader = nullptr;
};

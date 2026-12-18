#pragma once

#include "../../M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "../../M40_DomainModels/I2s/I2sInputQueueWriter.hpp"
#include "../../M40_DomainModels/I2s/I2sOutputQueueReader.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsQueueReader.hpp"
#include "../../M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include <memory>

namespace M00::Queues { class DiagnosticsQueueReader; }

using M00::Queues::DiagnosticsQueueReader;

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
        std::unique_ptr<M40::I2s::I2sInputQueueWriter> i2sInputQueueWriter,
        std::unique_ptr<M40::I2s::I2sOutputQueueReader> i2sOutputQueueReader,
        std::unique_ptr<M40::SpiService::SpiInputQueueWriter> spiInputQueueWriter,
        std::unique_ptr<M40::SpiService::SpiOutputQueueReader> spiOutputQueueReader);

    DiagnosticsQueueReader& GetDiagnosticsQueueReader();

    M40::I2s::I2sInputQueueWriter& GetI2sInputQueueWriter();

    M40::I2s::I2sOutputQueueReader& GetI2sOutputQueueReader();

    M40::LedStrips::LedStripsQueueReader& GetLedStripsQueueReader();

    M40::SpiService::SpiInputQueueWriter& GetSpiInputQueueWriter();

    M40::SpiService::SpiOutputQueueReader& GetSpiOutputQueueReader();

private:
    std::unique_ptr< DiagnosticsQueueReader> _diagnosticsQueueReader = nullptr;

    std::unique_ptr<M40::I2s::I2sOutputQueueReader> _i2sOutputQueueReader = nullptr;

    std::unique_ptr<M40::I2s::I2sInputQueueWriter> _i2sInputQueueWriter = nullptr;

    std::unique_ptr<M40::LedStrips::LedStripsQueueReader> _ledStripsQueueReader = nullptr;

    std::unique_ptr<M40::SpiService::SpiInputQueueWriter> _spiInputQueueWriter = nullptr;

    std::unique_ptr<M40::SpiService::SpiOutputQueueReader> _spiOutputQueueReader = nullptr;
};

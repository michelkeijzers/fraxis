#pragma once

#include "../../M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "../../M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../../M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsQueueReader.hpp"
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
        std::unique_ptr<M40::I2c::I2cInputQueueWriter> i2cInputQueueWriter,
        std::unique_ptr<M40::I2c::I2cOutputQueueReader> i2cOutputQueueReader);

    DiagnosticsQueueReader& GetDiagnosticsQueueReader();

    M40::I2c::I2cInputQueueWriter& GetI2cInputQueueWriter();

    M40::I2c::I2cOutputQueueReader& GetI2cOutputQueueReader();

    M40::LedStrips::LedStripsQueueReader& GetLedStripsQueueReader();

private:
    std::unique_ptr< DiagnosticsQueueReader> _diagnosticsQueueReader = nullptr;

    std::unique_ptr<M40::I2c::I2cOutputQueueReader> _i2cOutputQueueReader = nullptr;

    std::unique_ptr<M40::I2c::I2cInputQueueWriter> _i2cInputQueueWriter = nullptr;

    std::unique_ptr<M40::LedStrips::LedStripsQueueReader> _ledStripsQueueReader = nullptr;
};

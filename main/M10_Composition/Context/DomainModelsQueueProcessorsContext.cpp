#include "DomainModelsQueueProcessorsContext.hpp"

void DomainModelsQueueProcessorsContext::Set(
    std::unique_ptr<M40::I2c::I2cInputQueueWriter> i2cInputQueueWriter,
    std::unique_ptr<M40::I2c::I2cOutputQueueReader> i2cOutputQueueReader)
{
    _i2cInputQueueWriter = std::move(i2cInputQueueWriter);
    _i2cOutputQueueReader = std::move(i2cOutputQueueReader);
}

M40::I2c::I2cInputQueueWriter& DomainModelsQueueProcessorsContext::GetI2cInputQueueWriter()
{
    return *_i2cInputQueueWriter;
}

M40::I2c::I2cOutputQueueReader& DomainModelsQueueProcessorsContext::GetI2cOutputQueueReader()
{
    return *_i2cOutputQueueReader;
}

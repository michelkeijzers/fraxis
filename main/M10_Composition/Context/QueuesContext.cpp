#include "QueuesContext.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M30_Messages/DateTime/DateTimeInputQueue.hpp"
#include "../../M30_Messages/DateTime/DateTimeOutputQueue.hpp"
#include "../../M81_RtosServices/RtosTask/RtosTask.hpp"

QueuesContext::QueuesContext()
:
    _i2cInputQueue(nullptr),
    _i2cOutputQueue(nullptr),
    _spiInputQueue(nullptr),
    _spiOutputQueue(nullptr),
    _dateTimeInputQueue(nullptr),
    _dateTimeOutputQueue(nullptr)
{
    // No functionality required.
}

QueuesContext::~QueuesContext() = default;

void QueuesContext::Set( // NOSONAR S107: >= 7 parameters
    std::unique_ptr<I2cInputQueue> i2cInputQueue,
    std::unique_ptr<I2cOutputQueue> i2cOutputQueue,
    std::unique_ptr<SpiInputQueue> spiInputQueue,
    std::unique_ptr<SpiOutputQueue> spiOutputQueue,
    std::unique_ptr<M30::DateTime::DateTimeInputQueue> dateTimeInputQueue,
    std::unique_ptr<M30::DateTime::DateTimeOutputQueue> dateTimeOutputQueue)
{
    _i2cInputQueue = std::move(i2cInputQueue);
    _i2cOutputQueue = std::move(i2cOutputQueue);
    _spiInputQueue = std::move(spiInputQueue);
    _spiOutputQueue = std::move(spiOutputQueue);
    _dateTimeInputQueue = std::move(dateTimeInputQueue);
    _dateTimeOutputQueue = std::move(dateTimeOutputQueue);
}

I2cInputQueue& QueuesContext::GetI2cInputQueue()
{
    return *_i2cInputQueue; 
}

I2cOutputQueue& QueuesContext::GetI2cOutputQueue() 
{
    return *_i2cOutputQueue; 
}

SpiInputQueue& QueuesContext::GetSpiInputQueue()
{
    return *_spiInputQueue; 
}

SpiOutputQueue& QueuesContext::GetSpiOutputQueue() 
{
    return *_spiOutputQueue; 
}

M30::DateTime::DateTimeInputQueue& QueuesContext::GetDateTimeInputQueue()
{
    return *_dateTimeInputQueue;
}

M30::DateTime::DateTimeOutputQueue& QueuesContext::GetDateTimeOutputQueue()
{
    return *_dateTimeOutputQueue;
}
